"""Static checks for shared code and the default NMAKE configuration."""
import re
from pathlib import Path
import xml.etree.ElementTree as ET

for root in ('Inc', 'Src'):
    for layer in ('hps', 'app', 'hal', 'service', 'pal', 'diagnostics'):
        for p in (Path(root)/layer).rglob('*.[ch]'):
            text = p.read_text(errors='replace')
            includes = re.findall(r'^\s*#\s*include\s*[<"]([^">]+)', text, re.M)
            for name in includes:
                if layer == 'service':
                    assert not name.lower().startswith('pal/'), (p,name)
                if layer in ('pal', 'hal', 'diagnostics'):
                    assert not name.lower().startswith(('app/', 'service/')), (p,name)
                if layer == 'pal' and root == 'Src':
                    continue
                assert not name.lower().startswith(('pal/monitor/', 'pal/sdk/', 'posapi.h')), (p,name)
                if layer == 'hps':
                    assert not name.startswith(('app/', 'hal/', 'pal/', 'service/', 'diagnostics/', 'build/')), (p,name)
                if 'ecd' not in p.parts and not p.stem.startswith('monitor_ecd_bridge'):
                    assert not name.startswith(('app/ecd/', 'app/protocol/monitor_ecd_bridge')), (p,name)
            if layer in ('hal', 'service') or 'tx' in p.parts:
                assert 'DEVICE_MODEL_' not in text, p
            if layer == 'hps':
                assert not re.search(r'(?<![.>])\b(malloc|calloc|realloc|free)\s*\(', text), p

paths = ['makefile','targets/pax_monitor/target.mk','switches/ecd/target.mk',
         'targets/pax_monitor/rules.mk','switches/ecd/rules.mk']
data = '\n'.join(Path(p).read_text() for p in paths).replace('\\\n',' ')
objects = []
for k in ('COMMON', 'DEVICE', 'SWITCH'):
    objects.extend(re.search('^'+k+r'_OBJ = (.+)',data,re.M)[1].split())
assert len(objects) == len(set(objects))
for obj in objects:
    rules = re.findall('^'+re.escape(obj)+r': (.*)\n\t(.*)',data,re.M)
    assert len(rules) == 1, (obj, rules)
    dep, cmd = rules[0]
    assert obj in cmd, (obj,cmd)
    if 'Src\\hps' in obj:
        assert cmd.startswith('$(GCC_HPS)'), cmd
    source = dep.split('"')[1].replace('\\','/')
    if source.startswith('./'):
        assert Path(source).is_file(),source
for p in ['PosApp.vcxproj','PosApp.vcxproj.filters']:
    ET.parse(p)
print('PASS dependency boundaries and',len(objects),'NMAKE object rules')

# Keep switch dispatch in the shared flow. The ISO wrapper is only for local
# message construction (e.g. diagnostic previews), never network delivery.
for file in Path("Src/app").rglob("*.c"):
    if file.name != "transaction.c":
        assert not re.search(r"\bnet_send(?:_in_background)?\s*\(", file.read_text()), file
for file in ["Src/app/terminal/followup_queue.c", "Src/service/payment_exchange.c"]:
    src = Path(file).read_text()
    assert "transaction_flow_encode(" in src and "transaction_flow_decode(" in src
    assert "payment_switch.pack(" not in src and "payment_switch.unpack(" not in src
print("PASS shared transaction routing")

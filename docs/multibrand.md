# Shared POS builds

Keep one checkout. Run workspaces/pax_monitor/build.cmd from the Visual Studio
developer shell. An external workspace can set POS_ROOT to this checkout and
invoke the same launcher. It cleans obj_Sxx before switching configurations.
Do not run two builds against the same object directory concurrently.

    set POS_ROOT=F:\repo\pax-monitor
    set POS_SWITCH=ecd
    set POS_CONFIGURATION=Debug
    call "%POS_ROOT%\workspaces\pax_monitor\build.cmd"

The existing Visual Studio project still launches NMAKE with pax_monitor and
ecd defaults. The default SDK location is C:\PaxPayPro2014. The ARM target
uses the existing GCC 4.1 flags. The launcher passes POS_CONFIGURATION as
before. A non-Debug configuration disables the follow-up test flag. Check
RELEASE separately before packaging firmware.

## Add a device

Supply targets/<device>/target.mk, rules.mk and link.mk. Select POS_DEVICE
and assign a distinct LOCOBJ. Supply startup, SDK flags, linker, packaging
and DEVICE_OBJ. Create any extra directories in that target's rules.
Keep SDK headers private to PAL implementations. Inc/pal/device is the
portable contract. Inc/pal/monitor contains forwarding headers for old clients.
A platform with threads must implement pal_exchange_lock with a persistent
synchronized lock and define HPS_THREADED and a supported HPS_THREAD_LOCAL
storage class in all relevant compilation units. Do not use a volatile flag
as a mutex. Monitor's single-owner binding requires all payment work to run
on one event loop.

## Add an acquirer

Supply switches/<id>/target.mk and rules.mk with SWITCH_OBJ and its recipes.
Export exactly one const payment_switch_t payment_switch from that target.
Implement every callback. Provide valid management codes and the legacy
32-character bootstrap MAC value through approved device provisioning.
Do not add production keys to the checkout. The bridge owns ECD field
mapping, DTO, bitmap encoding and profile. Keep the HPS wire engine generic.
Store request correlation only in the current payment_exchange_t.
No persistent record layout change is required for a different bitmap encoding.

The current contract assumes the existing transaction model, 8-byte TID,
management/key lifecycle and 2-byte network frame length (unframed HDLC).
A switch with a different envelope, key lifecycle or transaction semantics
requires a contract extension. A second production provider is not included.
ECD still lives under app/ecd and app/protocol for source compatibility.

## Ownership and verification

The exchange lock covers pack, write, pending record, receive, unpack and
matching. Connection setup, reconnect, follow-up scheduling, shared settings,
UI, legacy hash map pools, log sink configuration and device state still
need owner discipline. Avoid re-entry from callbacks while holding the lock.
Initialize logging before starting workers. Thread-local C89 metadata does
not serialize the sinks or protect nested logging on the same thread.
## Dependency checks and remaining work

HAL and PAL may not import application or service headers. Service units
use HAL instead of importing PAL headers. The architecture suite compiles
the HAL with application and service include directories removed and checks
the public HAL and PAL headers individually. A clean NMAKE build is still
needed whenever a target or include contract changes.

The application supplies live settings through hal_settings and localized
Wi-Fi prompts through wifi_ui. Keep the bindings immutable. A Wi-Fi list
belongs to the port and must never outlive the selection callback.
The service owns the cellular state machine. Its status accessor is passive.
Use hal_network_io for modem, time, DHCP, routing and socket operations.
The Monitor model adapter maps deployed model IDs to display and reconnect
features. Other device targets must implement pal_model_features_make and
the network primitives selected by the HAL table.

Some PAL implementation files still consume HAL callbacks, display functions
and model declarations. Legacy menus, reporting and startup still contain
model-specific decisions. Service code still consumes application models,
configuration and some UI functions. No claim of complete layering or
thread safety follows from the static include tests.

    sh tests/architecture/check.sh
    sh tests/architecture/check_core.sh
    sh tests/hps/check_freestanding.sh

Host tests require GCC, GNU binutils, Python 3 and POSIX threads.
The integration harness uses -fcommon for legacy tentative definitions.
The synthetic switch checks serialization, ordering and failures without a
live payment or a vendor SDK. It uses no real card data. The core-only check
uses compiler stdarg.h and fallback types, then checks the linked object.
It permits bounded pools. These checks do not certify MISRA compliance.

Before deployment build Debug and Release in the vendor shell and compare
known-good 0800 bootstrap, purchase, confirmation and reversal traces on
a test terminal. Exercise an interrupted response and restart recovery.
Check storage compatibility and ensure sensitive fields are absent from logs.

$(NAME).elf: $(OBJ) .\makefile
	$(LINK) -o $(LOCOBJ)\$(NAME).elf $(OBJ) --start-group "$(SDKDIRECTORY)\lib\libpaxarfa.a" "$(SDKDIRECTORY)\lib\libssls80_Release.a" "$(SDKDIRECTORY)\lib\libBarcodePrint(V03)_20160425.a"  -l$(POSLIB) -lc -lgcc --end-group
	arm-elf-readelf -a $(LOCOBJ)\$(NAME).elf > $(LOCOBJ)\$(NAME).sys
	arm-elf-objdump -D -S $(LOCOBJ)\$(NAME).elf > $(LOCOBJ)\$(NAME).dasm
	elftobin $(LOCOBJ)\$(NAME).elf $(LOCOBJ)\$(NAME)($(VERSION)).bin PAX-S80-MAPP


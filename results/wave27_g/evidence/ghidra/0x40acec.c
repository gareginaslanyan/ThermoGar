// rea decompile_all
// name: calculateBs
// address: 0x40acec
// body: available
// range: 0x40acec-0x40b22e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* calculateBs(std::vector<std::string, std::allocator<std::string > >, std::vector<double,
   std::allocator<double> >) */

float10 __thiscall calculateBs(void *this,undefined4 *param_2,int *param_3)

{
  bool bVar1;
  int iVar2;
  double *pdVar3;
  undefined4 *puVar4;
  vector<std::string,std::allocator<std::string>> *extraout_ECX;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_00;
  undefined4 extraout_ECX_01;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_02;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_03;
  undefined4 extraout_ECX_04;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_05;
  undefined4 extraout_ECX_06;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_07;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_08;
  undefined4 extraout_ECX_09;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_10;
  undefined4 extraout_ECX_11;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_12;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_13;
  undefined4 extraout_ECX_14;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_15;
  undefined4 extraout_ECX_16;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_17;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_18;
  undefined4 extraout_ECX_19;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_20;
  undefined4 extraout_ECX_21;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_22;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_23;
  undefined4 extraout_ECX_24;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_25;
  undefined4 extraout_ECX_26;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_27;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_28;
  undefined4 extraout_ECX_29;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_30;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_31;
  undefined4 extraout_ECX_32;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_33;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_34;
  undefined4 extraout_ECX_35;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_36;
  undefined4 extraout_ECX_37;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_38;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_39;
  undefined4 extraout_ECX_40;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_41;
  undefined4 extraout_ECX_42;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_43;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_44;
  undefined4 extraout_ECX_45;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_46;
  undefined4 extraout_ECX_47;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_48;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_49;
  vector<std::string,std::allocator<std::string>> *pvVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 extraout_EDX_09;
  undefined4 extraout_EDX_10;
  undefined4 extraout_EDX_11;
  undefined4 extraout_EDX_12;
  undefined4 extraout_EDX_13;
  undefined4 extraout_EDX_14;
  undefined4 extraout_EDX_15;
  undefined4 extraout_EDX_16;
  undefined4 extraout_EDX_17;
  undefined4 extraout_EDX_18;
  undefined4 extraout_EDX_19;
  undefined4 extraout_EDX_20;
  undefined4 extraout_EDX_21;
  undefined4 extraout_EDX_22;
  undefined4 extraout_EDX_23;
  undefined4 extraout_EDX_24;
  undefined4 extraout_EDX_25;
  undefined4 extraout_EDX_26;
  undefined4 uVar6;
  undefined4 extraout_EDX_27;
  float10 fVar7;
  double local_6c;
  int local_64;
  double local_3c;
  double local_34;
  double local_2c;
  double local_24;
  double local_1c;
  double local_14;
  double local_c;
  
  local_c = 0.0;
  local_14 = 0.0;
  local_1c = 0.0;
  local_24 = 0.0;
  local_2c = 0.0;
  local_34 = 0.0;
  local_3c = 0.0;
  iVar2 = std::vector<std::string,std::allocator<std::string>>::size(this,param_2);
  local_64 = 0;
  pvVar5 = extraout_ECX;
  do {
    if (iVar2 <= local_64) {
      local_6c = local_14 * 22.0 * local_2c * local_24;
      if (40.0 < local_6c) {
        local_6c = 40.0;
      }
      fVar7 = (float10)std::pow(local_34,2);
      return (float10)(double)((float10)273.15 +
                              ((((((((float10)(((693.0 - local_c * 150.0) - local_1c * 35.0) -
                                              local_34 * 75.0) + (float10)18.0 * fVar7) -
                                   (float10)15.0 * (float10)local_2c) -
                                  (float10)22.0 * (float10)local_14 * (float10)local_2c *
                                  (float10)local_c) - (float10)local_6c) -
                                (float10)9.0 * (float10)local_24) -
                               (float10)15.0 * (float10)local_3c) -
                              (float10)18.6 * (float10)local_14));
    }
    pdVar3 = (double *)
             std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
    *pdVar3 = *pdVar3 * 100.0;
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (extraout_ECX_00,extraout_EDX,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_01,puVar4,&_rdata);
    pvVar5 = extraout_ECX_02;
    uVar6 = extraout_EDX_00;
    if (bVar1) {
      pdVar3 = (double *)
               std::vector<double,std::allocator<double>>::operator[]
                         (extraout_ECX_02,param_3,local_64);
      local_c = *pdVar3;
      pvVar5 = extraout_ECX_03;
      uVar6 = extraout_EDX_01;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_04,puVar4,&DAT_0044f505);
    pvVar5 = extraout_ECX_05;
    if (bVar1) {
LAB_0040adf6:
      pdVar3 = (double *)
               std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      local_14 = *pdVar3;
      pvVar5 = extraout_ECX_08;
      uVar6 = extraout_EDX_04;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_05,extraout_EDX_02,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_06,puVar4,&DAT_0044f6c0);
      pvVar5 = extraout_ECX_07;
      uVar6 = extraout_EDX_03;
      if (bVar1) goto LAB_0040adf6;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_09,puVar4,&DAT_0044f508);
    pvVar5 = extraout_ECX_10;
    if (bVar1) {
LAB_0040ae5b:
      pdVar3 = (double *)
               std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      local_1c = *pdVar3;
      pvVar5 = extraout_ECX_13;
      uVar6 = extraout_EDX_07;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_10,extraout_EDX_05,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_11,puVar4,&DAT_0044f6c3);
      pvVar5 = extraout_ECX_12;
      uVar6 = extraout_EDX_06;
      if (bVar1) goto LAB_0040ae5b;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_14,puVar4,&DAT_0044f50b);
    pvVar5 = extraout_ECX_15;
    if (bVar1) {
LAB_0040aec0:
      pdVar3 = (double *)
               std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      local_24 = *pdVar3;
      pvVar5 = extraout_ECX_18;
      uVar6 = extraout_EDX_10;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_15,extraout_EDX_08,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_16,puVar4,&DAT_0044f6c6);
      pvVar5 = extraout_ECX_17;
      uVar6 = extraout_EDX_09;
      if (bVar1) goto LAB_0040aec0;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_19,puVar4,&DAT_0044f510);
    pvVar5 = extraout_ECX_20;
    if (bVar1) {
LAB_0040af25:
      pdVar3 = (double *)
               std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      local_2c = *pdVar3;
      pvVar5 = extraout_ECX_23;
      uVar6 = extraout_EDX_13;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_20,extraout_EDX_11,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_21,puVar4,&DAT_0044f6c9);
      pvVar5 = extraout_ECX_22;
      uVar6 = extraout_EDX_12;
      if (bVar1) goto LAB_0040af25;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_24,puVar4,&DAT_0044f513);
    pvVar5 = extraout_ECX_25;
    if (bVar1) {
LAB_0040af8a:
      pdVar3 = (double *)
               std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      local_34 = *pdVar3;
      pvVar5 = extraout_ECX_28;
      uVar6 = extraout_EDX_16;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_25,extraout_EDX_14,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_26,puVar4,&DAT_0044f6cc);
      pvVar5 = extraout_ECX_27;
      uVar6 = extraout_EDX_15;
      if (bVar1) goto LAB_0040af8a;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_29,puVar4,&DAT_0044f516);
    pvVar5 = extraout_ECX_30;
    uVar6 = extraout_EDX_17;
    if (bVar1) {
      pdVar3 = (double *)
               std::vector<double,std::allocator<double>>::operator[]
                         (extraout_ECX_30,param_3,local_64);
      local_3c = *pdVar3;
      pvVar5 = extraout_ECX_31;
      uVar6 = extraout_EDX_18;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_32,puVar4,&DAT_0044f50e);
    pvVar5 = extraout_ECX_33;
    uVar6 = extraout_EDX_19;
    if (bVar1) {
      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_33,param_3,local_64);
      pvVar5 = extraout_ECX_34;
      uVar6 = extraout_EDX_20;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_35,puVar4,&DAT_0044f502);
    pvVar5 = extraout_ECX_36;
    if (bVar1) {
LAB_0040b069:
      std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      pvVar5 = extraout_ECX_39;
      uVar6 = extraout_EDX_23;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_36,extraout_EDX_21,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_37,puVar4,&DAT_0044f6cf);
      pvVar5 = extraout_ECX_38;
      uVar6 = extraout_EDX_22;
      if (bVar1) goto LAB_0040b069;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_40,puVar4,&DAT_0044f518);
    pvVar5 = extraout_ECX_41;
    if (bVar1) {
LAB_0040b0ce:
      std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      pvVar5 = extraout_ECX_44;
      uVar6 = extraout_EDX_26;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_41,extraout_EDX_24,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_42,puVar4,&DAT_0044f6d2);
      pvVar5 = extraout_ECX_43;
      uVar6 = extraout_EDX_25;
      if (bVar1) goto LAB_0040b0ce;
    }
    puVar4 = (undefined4 *)
             std::vector<std::string,std::allocator<std::string>>::operator[]
                       (pvVar5,uVar6,param_2,local_64);
    bVar1 = std::operator==(extraout_ECX_45,puVar4,&DAT_0044f51b);
    pvVar5 = extraout_ECX_46;
    if (bVar1) {
LAB_0040b133:
      std::vector<double,std::allocator<double>>::operator[](pvVar5,param_3,local_64);
      pvVar5 = extraout_ECX_49;
    }
    else {
      puVar4 = (undefined4 *)
               std::vector<std::string,std::allocator<std::string>>::operator[]
                         (extraout_ECX_46,extraout_EDX_27,param_2,local_64);
      bVar1 = std::operator==(extraout_ECX_47,puVar4,&DAT_0044f6d5);
      pvVar5 = extraout_ECX_48;
      if (bVar1) goto LAB_0040b133;
    }
    local_64 = local_64 + 1;
  } while( true );
}


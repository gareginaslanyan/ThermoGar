// rea decompile_all
// name: growthCalc
// address: 0x437bce
// body: available
// range: 0x437bce-0x437df1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* growthCalc(char*) */

undefined4 __fastcall growthCalc(char *param_1)

{
  double dVar1;
  double dVar2;
  double dVar3;
  uint uVar4;
  int *piVar5;
  double *pdVar6;
  double *pdVar7;
  double *pdVar8;
  uint extraout_ECX;
  uint extraout_ECX_00;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  vector<double,std::allocator<double>> *this_00;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  uint extraout_ECX_09;
  uint extraout_ECX_10;
  uint extraout_ECX_11;
  uint extraout_ECX_12;
  uint extraout_ECX_13;
  uint extraout_ECX_14;
  uint extraout_ECX_15;
  uint extraout_ECX_16;
  uint extraout_ECX_17;
  int local_18;
  int local_14;
  int local_10;
  
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize((vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            *)param_1,0x515290);
  uVar4 = extraout_ECX;
  for (local_18 = 0; local_18 < _numPhasePre; local_18 = local_18 + 1) {
    std::vector<int,std::allocator<int>>::operator[](uVar4);
    uVar4 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_00);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this,uVar4);
    local_14 = 0;
    uVar4 = extraout_ECX_01;
    while( true ) {
      piVar5 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar4);
      if (*piVar5 <= local_14) break;
      std::vector<int,std::allocator<int>>::operator[](extraout_ECX_02);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_03);
      uVar4 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_04);
      std::vector<double,std::allocator<double>>::resize(this_00,uVar4);
      local_10 = 0;
      uVar4 = extraout_ECX_05;
      while( true ) {
        piVar5 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar4);
        if (*piVar5 <= local_10) break;
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[](extraout_ECX_06);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_07);
        pdVar6 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_08);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_09);
        pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_10);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_11);
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_12);
        dVar1 = *pdVar7;
        dVar2 = *pdVar8;
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_13);
        pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_14);
        dVar3 = *pdVar7;
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_15);
        pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_16);
        *pdVar6 = ((dVar1 * dVar2 * dVar3) / 8.3144) / *pdVar7;
        local_10 = local_10 + 1;
        uVar4 = extraout_ECX_17;
      }
      local_14 = local_14 + 1;
      uVar4 = extraout_ECX_06;
    }
    uVar4 = extraout_ECX_02;
  }
  return 0;
}


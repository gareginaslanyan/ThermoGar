// rea decompile_all
// name: dLinInter
// address: 0x40df9e
// body: available
// range: 0x40df9e-0x40e335 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* dLinInter(std::vector<double, std::allocator<double> >, std::vector<double,
   std::allocator<double> >, double) */

float10 __thiscall dLinInter(void *this,int *param_2,int *param_3,double param_4)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  bool bVar5;
  int iVar6;
  double *pdVar7;
  double *pdVar8;
  double *pdVar9;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  undefined4 extraout_ECX_17;
  undefined4 extraout_ECX_18;
  undefined4 extraout_ECX_19;
  undefined4 uVar10;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  undefined4 extraout_ECX_22;
  undefined4 extraout_ECX_23;
  undefined4 extraout_ECX_24;
  undefined4 extraout_ECX_25;
  int local_24;
  double local_1c;
  
  local_1c = 0.0;
  iVar6 = std::vector<double,std::allocator<double>>::size(this,param_2);
  pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX,param_2,0);
  pdVar8 = (double *)
           std::vector<double,std::allocator<double>>::operator[]
                     (extraout_ECX_00,param_2,iVar6 + -1);
  bVar5 = *pdVar7 < *pdVar8;
  pdVar7 = (double *)
           std::vector<double,std::allocator<double>>::operator[](extraout_ECX_01,param_2,0);
  if (((param_4 < *pdVar7) && (uVar10 = extraout_ECX_02, bVar5)) ||
     ((pdVar7 = (double *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02,param_2,0),
      *pdVar7 < param_4 && (uVar10 = extraout_ECX_03, !bVar5)))) {
    pdVar7 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar10,param_3,0);
    pdVar8 = (double *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_04,param_3,1);
    pdVar9 = (double *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_05,param_3,0);
    dVar1 = *pdVar8;
    dVar2 = *pdVar9;
    pdVar8 = (double *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_06,param_2,1);
    pdVar9 = (double *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_07,param_2,0);
    dVar3 = *pdVar8;
    dVar4 = *pdVar9;
    pdVar8 = (double *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_08,param_2,0);
    local_1c = *pdVar7 + ((dVar1 - dVar2) / (dVar3 - dVar4)) * (param_4 - *pdVar8);
  }
  else {
    pdVar7 = (double *)
             std::vector<double,std::allocator<double>>::operator[]
                       (extraout_ECX_03,param_2,iVar6 + -1);
    if (((*pdVar7 < param_4) && (uVar10 = extraout_ECX_09, bVar5)) ||
       ((pdVar7 = (double *)
                  std::vector<double,std::allocator<double>>::operator[]
                            (extraout_ECX_09,param_2,iVar6 + -1), param_4 < *pdVar7 &&
        (uVar10 = extraout_ECX_10, !bVar5)))) {
      pdVar7 = (double *)
               std::vector<double,std::allocator<double>>::operator[](uVar10,param_3,iVar6 + -1);
      pdVar8 = (double *)
               std::vector<double,std::allocator<double>>::operator[]
                         (extraout_ECX_11,param_3,iVar6 + -1);
      pdVar9 = (double *)
               std::vector<double,std::allocator<double>>::operator[]
                         (extraout_ECX_12,param_3,iVar6 + -2);
      dVar1 = *pdVar8;
      dVar2 = *pdVar9;
      pdVar8 = (double *)
               std::vector<double,std::allocator<double>>::operator[]
                         (extraout_ECX_13,param_2,iVar6 + -1);
      pdVar9 = (double *)
               std::vector<double,std::allocator<double>>::operator[]
                         (extraout_ECX_14,param_2,iVar6 + -2);
      dVar3 = *pdVar8;
      dVar4 = *pdVar9;
      pdVar8 = (double *)
               std::vector<double,std::allocator<double>>::operator[]
                         (extraout_ECX_15,param_2,iVar6 + -1);
      local_1c = *pdVar7 + ((dVar1 - dVar2) / (dVar3 - dVar4)) * (param_4 - *pdVar8);
    }
    else {
      uVar10 = extraout_ECX_10;
      for (local_24 = 0; local_24 < iVar6 + -1; local_24 = local_24 + 1) {
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[](uVar10,param_2,local_24);
        uVar10 = extraout_ECX_16;
        if (((*pdVar7 <= param_4) &&
            (pdVar7 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (extraout_ECX_16,param_2,local_24 + 1), uVar10 = extraout_ECX_17,
            param_4 <= *pdVar7)) ||
           ((pdVar7 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (uVar10,param_2,local_24), uVar10 = extraout_ECX_18,
            param_4 <= *pdVar7 &&
            (pdVar7 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (extraout_ECX_18,param_2,local_24 + 1), uVar10 = extraout_ECX_19,
            *pdVar7 <= param_4)))) {
          pdVar7 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](uVar10,param_3,local_24);
          pdVar8 = (double *)
                   std::vector<double,std::allocator<double>>::operator[]
                             (extraout_ECX_20,param_3,local_24 + 1);
          pdVar9 = (double *)
                   std::vector<double,std::allocator<double>>::operator[]
                             (extraout_ECX_21,param_3,local_24);
          dVar1 = *pdVar8;
          dVar2 = *pdVar9;
          pdVar8 = (double *)
                   std::vector<double,std::allocator<double>>::operator[]
                             (extraout_ECX_22,param_2,local_24 + 1);
          pdVar9 = (double *)
                   std::vector<double,std::allocator<double>>::operator[]
                             (extraout_ECX_23,param_2,local_24);
          dVar3 = *pdVar8;
          dVar4 = *pdVar9;
          pdVar8 = (double *)
                   std::vector<double,std::allocator<double>>::operator[]
                             (extraout_ECX_24,param_2,local_24);
          local_1c = *pdVar7 + ((dVar1 - dVar2) / (dVar3 - dVar4)) * (param_4 - *pdVar8);
          uVar10 = extraout_ECX_25;
        }
      }
    }
  }
  return (float10)local_1c;
}


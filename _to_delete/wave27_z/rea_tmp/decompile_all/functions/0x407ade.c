// rea decompile_all
// name: refStateValue
// address: 0x407ade
// body: available
// range: 0x407ade-0x41521b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: This function may have set the stack pointer */
/* refStateValue(char const*, char const*, double) */

float10 refStateValue(char *param_1,char *param_2,double param_3)

{
  int iVar1;
  size_t unaff_EBP;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  undefined8 uStack00000014;
  double local_1c;
  double local_14;
  undefined4 uVar6;
  
  __alloca(unaff_EBP);
  local_14 = 0.0;
  iVar1 = strcmp(param_1);
  uVar6 = SUB84(param_3,0);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1234.93)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 118.202013) -
                                                              fVar2 * (float10)(param_3 * 23.8463314
                                                                               )) -
                                            (float10)0.001790585 * fVar3) -
                          (float10)3.98587e-07 * fVar4) -
                         (float10)12011.0 * ((float10)1 / (float10)param_3));
    }
    if ((1234.93 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      _param_1 = 0x401c000000000000;
      fVar5 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)(((float10)(double)((float10)(double)((float10)(param_3 *
                                                                                                                                                                                      
                                                  109.310993 + 3815.564) -
                                                  fVar2 * (float10)(param_3 * 23.8463314)) -
                                                  (float10)0.001790585 * fVar3) -
                                            (float10)3.98587e-07 * fVar4) -
                                           (float10)12011.0 * ((float10)1 / (float10)param_3)) -
                         (float10)1.033905e-20 * fVar5);
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1234.93)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)(((float10)(double)((float10)(double)((float10)(param_3
                                                                                             * 
                                                  109.310993 + 3815.564) -
                                                  fVar2 * (float10)(param_3 * 23.8463314)) -
                                                  (float10)0.001790585 * fVar3) -
                                              (float10)3.98587e-07 * fVar4) -
                                             (float10)12011.0 * ((float10)1 / (float10)param_3)) -
                           (float10)1.033905e-20 * fVar5);
        goto LAB_00415217;
      }
      if ((1234.93 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 180.964656 + -3587.111) -
                           fVar2 * (float10)(param_3 * 33.472));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 700.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)74092.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 137.093038 +
                                                                       -7976.15) -
                                                             fVar2 * (float10)(param_3 * 24.3671976)
                                                             ) - (float10)0.001884662 * fVar3) -
                         (float10)8.77664e-07 * fVar4));
    }
    if ((700.0 <= param_3) && (param_3 < 933.47)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)74092.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 223.048446 +
                                                                       -11276.24) -
                                                             fVar2 * (float10)(param_3 * 38.5844296)
                                                             ) + (float10)0.018531982 * fVar3) -
                         (float10)5.764227e-06 * fVar4));
    }
    if ((933.47 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(param_3 * 188.684153 + -11278.378) -
                                           fVar2 * (float10)(param_3 * 31.748192)) -
                         (float10)1.231e+28 * fVar3);
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 933.47)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(11005.553 - param_3 * 11.840873) + (float10)7.94e-20 * fVar2);
        goto LAB_00415217;
      }
      if ((933.47 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(10481.974 - param_3 * 11.252014) + (float10)1.234e+28 * fVar2);
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 929.4)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 106.830098 +
                                                                        -6938.856) -
                                                              fVar2 * (float10)(param_3 * 22.75455))
                                            - (float10)0.00385924 * fVar3) +
                          (float10)3.79625e-07 * fVar4) -
                         (float10)25097.0 * ((float10)1 / (float10)param_3));
    }
    if ((929.4 <= param_3) && (param_3 < 1337.33)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)10637210.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 1020.69543 +
                                                                       -93586.481) -
                                                             fVar2 * (float10)(param_3 * 155.7067449
                                                                              )) +
                                           (float10)0.08756015 * fVar3) -
                         (float10)1.1518713e-05 * fVar4));
    }
    if ((1337.33 <= param_3) && (param_3 < 1735.8)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(314067.829 -
                                                                        param_3 * 2016.378254) +
                                                              fVar2 * (float10)(param_3 *
                                                                               263.2522592)) -
                                            (float10)0.118216828 * fVar3) +
                          (float10)8.923844e-06 * fVar4) -
                         (float10)67999832.0 * ((float10)1 / (float10)param_3));
    }
    if ((1725.8 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      local_14 = (double)((float10)(param_3 * 165.272524 + -12133.783) -
                         fVar2 * (float10)(param_3 * 30.9616));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 929.4)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 97.444232 +
                                                                          5613.144) -
                                                                fVar2 * (float10)(param_3 * 22.75455
                                                                                 )) -
                                              (float10)0.00385924 * fVar3) +
                            (float10)3.79625e-07 * fVar4) -
                           (float10)25097.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((929.4 <= param_3) && (param_3 < 1337.33)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)10637210.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 1012.309564 +
                                                                         -81034.481) -
                                                               fVar2 * (float10)(param_3 *
                                                                                155.7067449)) +
                                             (float10)0.08756015 * fVar3) -
                           (float10)1.1518713e-05 * fVar4));
        goto LAB_00415217;
      }
      if ((1337.33 <= param_3) && (param_3 < 1735.8)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(326619.829 -
                                                                          param_3 * 2025.76412) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 263.2522592)) -
                                              (float10)0.118216828 * fVar3) +
                            (float10)8.923844e-06 * fVar4) -
                           (float10)67999832.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1725.8 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 155.886658 + 418.217) -
                           fVar2 * (float10)(param_3 * 30.9616));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1100.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)370843.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 107.111864 +
                                                                      -7735.284) -
                                                            fVar2 * (float10)(param_3 * 15.6641)) -
                                          (float10)0.006864515 * fVar3) +
                         (float10)6.18878e-07 * fVar4);
    }
    if ((1100.0 <= param_3) && (param_3 < 2348.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)1748270.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 184.801744 +
                                                                       -16649.474) -
                                                             fVar2 * (float10)(param_3 * 26.6047)) -
                                           (float10)0.00079809 * fVar3) - (float10)2.556e-08 * fVar4
                         ));
    }
    if ((2348.0 <= param_3) && (param_3 < 3000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)11205883.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 231.336244 +
                                                                      -36667.582) -
                                                            fVar2 * (float10)(param_3 * 31.5957527))
                                          - (float10)0.00159488 * fVar3) +
                         (float10)1.34719e-07 * fVar4);
    }
    if ((3000.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      local_14 = (double)((float10)(param_3 * 222.396264 + -21530.653) -
                         fVar2 * (float10)(param_3 * 31.4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 500.0)) {
        local_1c = local_14 + (48458.599 - param_3 * 20.268024);
        goto LAB_00415217;
      }
      if ((500.0 <= param_3) && (param_3 < 1100.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(48854.986 -
                                                                          param_3 * 25.010142) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 0.6813237)) -
                                              (float10)0.000231154 * fVar3) -
                            (float10)1.11531e-07 * fVar4) -
                           (float10)35359.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((1100.0 <= param_3) && (param_3 < 2348.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(57769.177 -
                                                                          param_3 * 102.700022) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 11.6219237)) -
                                              (float10)0.006297579 * fVar3) +
                            (float10)5.32907e-07 * fVar4) -
                           (float10)1412786.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((2348.0 <= param_3) && (param_3 < 3000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(65509.594 -
                                                                          param_3 * 30.388933) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 0.1957527)) +
                                              (float10)0.00159488 * fVar3) -
                            (float10)1.34719e-07 * fVar4) -
                           (float10)11205883.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((3000.0 <= param_3) && (param_3 < 6000.0)) {
        local_1c = local_14 + (50372.664 - param_3 * 21.448953);
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 544.55)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(double)((float10)(param_3 * 128.418925 +
                                                                       -7817.776) -
                                                             fVar2 * (float10)(param_3 * 28.4096529)
                                                             ) + (float10)0.012338888 * fVar3) -
                         (float10)8.381598e-06 * fVar4);
    }
    if ((544.55 <= param_3) && (param_3 < 800.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      _param_1 = 0xc022000000000000;
      fVar5 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.661e+25 * fVar5 +
                         (float10)(double)(((float10)(double)((float10)(double)((float10)(30208.022
                                                                                         - param_3 *
                                                                                                                                                                                      
                                                  393.650351) +
                                                  fVar2 * (float10)(param_3 * 51.8556592)) -
                                                  (float10)0.075311163 * fVar3) +
                                           (float10)1.3499885e-05 * fVar4) -
                                          (float10)3616168.0 * ((float10)1 / (float10)param_3)));
    }
    if ((800.0 <= param_3) && (param_3 < 1200.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      _param_1 = 0xc022000000000000;
      fVar5 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.661e+25 * fVar5 +
                         (float10)(double)((float10)(double)((float10)(double)((float10)(param_3 * 
                                                  182.548971 + -11045.664) -
                                                  fVar2 * (float10)(param_3 * 35.9824)) +
                                                  (float10)0.0074266 * fVar3) -
                                          (float10)1.046e-06 * fVar4));
    }
    if ((1200.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.661e+25 * fVar3 +
                         (float10)(double)((float10)(param_3 * 124.77144 + -7581.312) -
                                          fVar2 * (float10)(param_3 * 27.196)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 544.55)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 107.782416 + 3428.29) -
                                                  fVar2 * (float10)(param_3 * 28.4096529)) +
                                                  (float10)0.012338888 * fVar3) -
                                             (float10)8.381598e-06 * fVar4) -
                           (float10)5.9549e-19 * fVar5);
        goto LAB_00415217;
      }
      if ((544.55 <= param_3) && (param_3 < 800.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(41544.282 -
                                                                          param_3 * 414.460769) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 51.8556592)) -
                                              (float10)0.075311163 * fVar3) +
                            (float10)1.3499885e-05 * fVar4) -
                           (float10)3616168.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((800.0 <= param_3) && (param_3 < 1200.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 161.738553 +
                                                                         290.595) -
                                                               fVar2 * (float10)(param_3 * 35.9824))
                                             + (float10)0.0074266 * fVar3) -
                           (float10)1.046e-06 * fVar4);
        goto LAB_00415217;
      }
      if ((1200.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 103.961021 + 3754.947) -
                           fVar2 * (float10)(param_3 * 27.196));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      _param_1 = 0xc008000000000000;
      fVar5 = (float10)pow(uVar6);
      local_14 = (double)((float10)12000000000.0 * fVar5 +
                         (float10)(double)((float10)(double)((float10)2562600.0 *
                                                             ((float10)1 / (float10)param_3) +
                                                            ((float10)(double)((float10)(param_3 * 
                                                  170.73 + -17368.441) -
                                                  fVar2 * (float10)(param_3 * 24.3)) -
                                                  (float10)0.0004723 * fVar3)) -
                                          (float10)264300000.0 * fVar4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (((iVar1 == 0) && (298.15 <= param_3)) && (param_3 < 6000.0)) {
      local_1c = local_14 + (117369.0 - param_3 * 24.63);
      goto LAB_00415217;
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1115.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(param_3 * 72.794266 + -4955.062) -
                                              fVar2 * (float10)(param_3 * 16.3138)) -
                            (float10)0.01110455 * fVar3) -
                           (float10)133574.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1115.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)18245540.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 799.982066 +
                                                                         -107304.428) -
                                                               fVar2 * (float10)(param_3 *
                                                                                114.2922467)) +
                                             (float10)0.023733814 * fVar3) -
                           (float10)1.2438e-06 * fVar4));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 716.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)60578.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 142.970155 +
                                                                         -7020.852) -
                                                               fVar2 * (float10)(param_3 * 28.2541))
                                             + (float10)0.0072326 * fVar3) -
                           (float10)4.500217e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((716.0 <= param_3) && (param_3 < 1115.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(param_3 * 1.999694 + 1640.475) -
                                              fVar2 * (float10)(param_3 * 6.276)) -
                            (float10)0.0161921 * fVar3) -
                           (float10)523000.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1115.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)25353771.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 1023.549046 +
                                                                         -142331.096) -
                                                               fVar2 * (float10)(param_3 *
                                                                                143.8726979)) +
                                             (float10)0.032543127 * fVar3) -
                           (float10)1.704079e-06 * fVar4));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(param_3 * 62.4838 + 5844.846) -
                                              fVar2 * (float10)(param_3 * 16.3138)) -
                            (float10)0.01110455 * fVar3) -
                           (float10)133574.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((500.0 <= param_3) && (param_3 < 1115.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 18.2979 +
                                                                          7838.856) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 8.9874787)) -
                                              (float10)0.02266537 * fVar3) +
                            (float10)3.338303e-06 * fVar4) -
                           (float10)230193.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1115.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 188.9223 + -2654.938) -
                           fVar2 * (float10)(param_3 * 35.0));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 84.23022 +
                                                                          -7160.519) -
                                                                fVar2 * (float10)(param_3 * 22.3664)
                                                                ) - (float10)0.0067103 * fVar3) -
                            (float10)3.20773e-07 * fVar4) -
                           (float10)18117.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 2000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)11531707.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 659.4604 +
                                                                         -79678.506) -
                                                               fVar2 * (float10)(param_3 * 101.32248
                                                                                )) +
                                             (float10)0.026046487 * fVar3) -
                           (float10)1.9302976e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((2000.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 190.370192 + -14198.639) -
                           fVar2 * (float10)(param_3 * 37.6978));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(-1354.69 -
                                                                          param_3 * 5.21501) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 7.7305867)) -
                                              (float10)0.029098402 * fVar3) +
                            (float10)4.784299e-06 * fVar4) -
                           (float10)196303.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 1072.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 187.449688 + -12101.106) -
                           fVar2 * (float10)(param_3 * 37.6142));
        goto LAB_00415217;
      }
      if ((1072.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 186.333811 + -11950.375) -
                                                  fVar2 * (float10)(param_3 * 37.4627992)) -
                                                  (float10)5.7145e-05 * fVar3) +
                                             (float10)2.348e-09 * fVar4) - (float10)25897.0 * fVar5)
        ;
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1357.77)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(4117.865 -
                                                                          param_3 * 11.423898) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 7.5383948)) -
                                              (float10)0.02936407 * fVar3) +
                            (float10)4.827734e-06 * fVar4) -
                           (float10)198834.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1357.77 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 183.023193 + -6730.605) -
                           fVar2 * (float10)(param_3 * 37.6978));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1768.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)72526.9 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 133.36601 +
                                                                       310.241) -
                                                             fVar2 * (float10)(param_3 * 25.0861)) -
                                           (float10)0.0026547387 * fVar3) -
                         (float10)1.7348e-07 * fVar4));
    }
    if ((1768.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)9.3488e+30 * fVar3 +
                         (float10)(double)((float10)(param_3 * 253.28374 + -17197.666) -
                                          fVar2 * (float10)(param_3 * 40.5)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      uStack00000014 = 0x3fd1eb851eb851ec;
      fVar2 = (float10)gMag(1396.0,1.35,param_3,0.28);
      local_1c = local_14 + (double)fVar2;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      uStack00000014 = 0x3fd1eb851eb851ec;
      fVar2 = (float10)gMag(1396.0,1.35,param_3,0.28);
      local_1c = local_14 + (double)fVar2 + (427.591 - param_3 * 0.61525);
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1768.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)72527.0 * ((float10)1 / (float10)param_3) +
                                             ((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 124.434078 + 15395.278) -
                                                  fVar2 * (float10)(param_3 * 25.0861)) -
                                                  (float10)0.002654739 * fVar3) -
                                             (float10)1.7348e-07 * fVar4)) -
                           (float10)2.19801e-21 * fVar5);
        goto LAB_00415217;
      }
      if ((1768.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 243.599944 + -846.61) -
                           fVar2 * (float10)(param_3 * 40.5));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 2180.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)139250.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 157.48 + -8856.94)
                                                             - fVar2 * (float10)(param_3 * 26.908))
                                           + (float10)0.00189435 * fVar3) -
                         (float10)1.47721e-06 * fVar4));
    }
    if ((2180.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(param_3 * 344.18 + -34869.344) -
                                           fVar2 * (float10)(param_3 * 50.0)) -
                         (float10)2.88526e+32 * fVar3);
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      uStack00000014 = 0x3fd999999999999a;
      fVar2 = (float10)gMag(311.5,0.01,param_3,0.4);
      local_1c = local_14 + (double)fVar2;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 2180.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)2.37615e-21 * fVar5 +
                           (float10)(double)((float10)139250.0 * ((float10)1 / (float10)param_3) +
                                            ((float10)(double)((float10)(double)((float10)(param_3 *
                                                                                                                                                                                      
                                                  146.059775 + 15483.015) -
                                                  fVar2 * (float10)(param_3 * 26.908)) +
                                                  (float10)0.00189435 * fVar3) -
                                            (float10)1.47721e-06 * fVar4)));
        goto LAB_00415217;
      }
      if ((2180.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 335.616316 + -16459.984) -
                           fVar2 * (float10)(param_3 * 50.0));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1357.77)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)52478.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 130.485235 +
                                                                      -7770.458) -
                                                            fVar2 * (float10)(param_3 * 24.112392))
                                          - (float10)0.00265684 * fVar3) +
                         (float10)1.29223e-07 * fVar4);
    }
    if ((1357.77 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)3.642e+29 * fVar3 +
                         (float10)(double)((float10)(param_3 * 183.803828 + -13542.026) -
                                          fVar2 * (float10)(param_3 * 31.38)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1357.77)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(12964.736 - param_3 * 9.511904) - (float10)5.849e-21 * fVar2))
        ;
        goto LAB_00415217;
      }
      if ((1357.77 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(13495.481 - param_3 * 9.922344) - (float10)3.642e+29 * fVar2))
        ;
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1811.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)77359.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 124.134 + 1225.7)
                                                             - fVar2 * (float10)(param_3 * 23.5143))
                                           - (float10)0.00439752 * fVar3) -
                         (float10)5.8927e-08 * fVar4));
    }
    if ((1811.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)2.29603e+31 * fVar3 +
                         (float10)(double)((float10)(param_3 * 299.31255 + -25383.581) -
                                          fVar2 * (float10)(param_3 * 46.0)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      uStack00000014 = 0x3fd999999999999a;
      fVar2 = (float10)gMag(1043.0,2.22,param_3,0.4);
      local_1c = local_14 + (double)fVar2;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1811.0)) {
        uStack00000014 = 0x3fd1eb851eb851ec;
        fVar2 = (float10)gMag(67.0,0.7,param_3,0.28);
        fVar3 = (float10)log(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(local_14 + (double)fVar2) +
                           (float10)(double)((float10)(param_3 * 8.282 + -1462.4) -
                                            fVar3 * (float10)(param_3 * 1.15)) +
                           (float10)0.00064 * fVar4);
        goto LAB_00415217;
      }
      if ((1811.0 <= param_3) && (param_3 < 6000.0)) {
        uStack00000014 = 0x3fd1eb851eb851ec;
        fVar2 = (float10)gMag(67.0,0.7,param_3,0.28);
        fVar3 = (float10)log(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(local_14 + (double)fVar2) +
                           (float10)(double)((float10)(param_3 * 300.25256 + -27097.396) -
                                            fVar3 * (float10)(param_3 * 46.0)) +
                           (float10)2.78854e+31 * fVar4);
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1811.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)77359.0 * ((float10)1 / (float10)param_3) +
                                             ((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 117.57557 + 13265.87) -
                                                  fVar2 * (float10)(param_3 * 23.5143)) -
                                                  (float10)0.00439752 * fVar3) -
                                             (float10)5.8927e-08 * fVar4)) -
                           (float10)3.67516e-21 * fVar5);
        goto LAB_00415217;
      }
      if ((1811.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 291.302 + -10838.83) -
                           fVar2 * (float10)(param_3 * 46.0));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1300.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)421363.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 151.111948 +
                                                                       -11600.525) -
                                                             fVar2 * (float10)(param_3 * 32.5013)) +
                                           (float10)0.00281265 * fVar3) -
                         (float10)1.081237e-06 * fVar4));
    }
    if ((1300.0 <= param_3) && (param_3 < 1535.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(double)((float10)(param_3 * 115.953605 +
                                                                       -8106.163) -
                                                             fVar2 * (float10)(param_3 * 27.459)) -
                                           (float10)0.000276123 * fVar3) -
                         (float10)7.37325e-07 * fVar4);
    }
    if ((1535.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)30183452.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 711.994197 +
                                                                       -125618.511) -
                                                             fVar2 * (float10)(param_3 * 103.4037575
                                                                              )) +
                                           (float10)0.015817949 * fVar3) -
                         (float10)6.72548e-07 * fVar4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)421363.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 148.806951 +
                                                                         -8028.44) -
                                                               fVar2 * (float10)(param_3 * 32.5013))
                                             + (float10)0.00281265 * fVar3) -
                           (float10)1.081237e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 1535.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(86879.486 -
                                                                          param_3 * 747.960507) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 95.1961984)) -
                                              (float10)0.072542756 * fVar3) +
                            (float10)7.116157e-06 * fVar4) -
                           (float10)12664161.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1535.0 <= param_3) && (param_3 < 1587.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 192.503674 + -14097.626) -
                           fVar2 * (float10)(param_3 * 37.656));
        goto LAB_00415217;
      }
      if ((1587.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)1107440.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 217.622313 +
                                                                         -18620.027) -
                                                               fVar2 * (float10)(param_3 *
                                                                                40.9284427)) +
                                             (float10)0.000953751 * fVar3) -
                           (float10)4.1967e-08 * fVar4));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)421363.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 142.499221 +
                                                                         1957.09) -
                                                               fVar2 * (float10)(param_3 * 32.5013))
                                             + (float10)0.00281265 * fVar3) -
                           (float10)1.081237e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 1535.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(80721.646 -
                                                                          param_3 * 609.764875) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 74.8351133)) -
                                              (float10)0.061538012 * fVar3) +
                            (float10)6.061728e-06 * fVar4) -
                           (float10)10325075.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1535.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 182.116258 + -3485.133) -
                           fVar2 * (float10)(param_3 * 37.1539));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)28291.15 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 39.2636939 +
                                                                       -4761.48705) -
                                                             fVar2 * (float10)(param_3 * 15.678535))
                                           + (float10)0.00137949625 * fVar3) -
                         (float10)3.7319533e-07 * fVar4));
    }
    if ((1000.0 <= param_3) && (param_3 < 2100.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * -7.8064128 +
                                                                        90.054332) -
                                                              fVar2 * (float10)(param_3 * 8.924285))
                                            - (float10)0.00292084 * fVar3) +
                          (float10)1.5730933e-07 * fVar4) -
                         (float10)640018.0 * ((float10)1 / (float10)param_3));
    }
    if ((2100.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)1780501.2 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 46.1560128 +
                                                                      -9420.08315) -
                                                            fVar2 * (float10)(param_3 * 16.02541)) -
                                          (float10)0.00053641175 * fVar3) +
                         (float10)5.7140892e-09 * fVar4);
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 2506.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 110.744026 +
                                                                        -6987.297) -
                                                              fVar2 * (float10)(param_3 * 22.7075))
                                            - (float10)0.004146145 * fVar3) -
                          (float10)4.77e-10 * fVar4) -
                         (float10)22590.0 * ((float10)1 / (float10)param_3));
    }
    if ((2506.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)501742495.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 6193.609991 +
                                                                       -1446776.329) -
                                                             fVar2 * (float10)(param_3 * 787.5363829
                                                                              )) +
                                           (float10)0.1735215 * fVar3) -
                         (float10)7.575759e-06 * fVar4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 2506.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(double)((float10)(double)((float10)(double)((float10)(12358.0 
                                                  - param_3 * 6.908) -
                                                  fVar2 * (float10)(param_3 * 0.192)) -
                                                  (float10)6.046e-05 * fVar3) +
                                             (float10)8.724e-07 * fVar4) -
                           (float10)1.446e-10 * fVar5));
        goto LAB_00415217;
      }
      if ((2506.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(3359233.1 -
                                                                          param_3 * 14817.815721) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 1875.1505076)) -
                                              (float10)0.460378566 * fVar3) +
                            (float10)2.1003588e-05 * fVar4) -
                           (float10)1111827587.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1000.0)) {
        local_1c = local_14 + (27402.256 - param_3 * 10.953094);
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 2506.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(56718.796 -
                                                                          param_3 * 260.661417) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 34.824312)) -
                                              (float10)0.017115876 * fVar3) +
                            (float10)1.376943e-06 * fVar4) -
                           (float10)4427109.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((2506.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(1442529.112 -
                                                                          param_3 * 5928.139468) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 743.5363829)) -
                                              (float10)0.1735215 * fVar3) +
                            (float10)7.575759e-06 * fVar4) -
                           (float10)501742495.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 429.75)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 92.338115 +
                                                                        -6978.89) -
                                                              fVar2 * (float10)(param_3 * 21.8386))
                                            - (float10)0.00572566 * fVar3) -
                          (float10)2.120321e-06 * fVar4) -
                         (float10)22906.0 * ((float10)1 / (float10)param_3));
    }
    if ((429.75 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      _param_1 = 0xc022000000000000;
      fVar5 = (float10)pow(uVar6);
      local_14 = (double)((float10)3.53116e+22 * fVar5 +
                         (float10)(double)(((float10)(double)((float10)(double)((float10)(param_3 * 
                                                  124.476588 + -7033.516) -
                                                  fVar2 * (float10)(param_3 * 27.4562)) +
                                                  (float10)0.00054607 * fVar3) -
                                           (float10)8.367e-08 * fVar4) -
                                          (float10)211708.0 * ((float10)1 / (float10)param_3)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 429.75)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)(((float10)(double)((float10)(double)((float10)(param_3
                                                                                             * 
                                                  84.701255 + -3696.798) -
                                                  fVar2 * (float10)(param_3 * 21.8386)) -
                                                  (float10)0.00572566 * fVar3) -
                                              (float10)2.120321e-06 * fVar4) -
                                             (float10)22906.0 * ((float10)1 / (float10)param_3)) -
                           (float10)5.59058e-20 * fVar5);
        goto LAB_00415217;
      }
      if ((429.75 <= param_3) && (param_3 < 1600.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 116.835784 +
                                                                          -3749.81) -
                                                                fVar2 * (float10)(param_3 * 27.4562)
                                                                ) + (float10)0.00054607 * fVar3) -
                            (float10)8.367e-08 * fVar4) -
                           (float10)211708.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 550.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(param_3 * 120.284604 + -7968.403) -
                                             fVar2 * (float10)(param_3 * 26.34)) -
                           (float10)0.001295165 * fVar3);
        goto LAB_00415217;
      }
      if ((550.0 <= param_3) && (param_3 < 2000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 59.06113 +
                                                                          -3381.413) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 17.1659411)) -
                                              (float10)0.008371705 * fVar3) +
                            (float10)6.8932e-07 * fVar4) -
                           (float10)399448.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((2000.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 181.390071 + -15608.882) -
                           fVar2 * (float10)(param_3 * 34.3088));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1134.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 89.878761 +
                                                                         -6109.797) -
                                                               fVar2 * (float10)(param_3 * 21.7919))
                                             - (float10)0.004045175 * fVar3) -
                           (float10)5.25865e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((1134.0 <= param_3) && (param_3 < 2000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)20994153.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 955.878375 +
                                                                         -124598.976) -
                                                               fVar2 * (float10)(param_3 *
                                                                                139.346741)) +
                                             (float10)0.042032405 * fVar3) -
                           (float10)3.066199e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((2000.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)(fVar2 * (float10)(param_3 * 34.3088) +
                           (float10)(param_3 * 178.54399 + 12599.386));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 800.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 88.072353 +
                                                                         -3952.161) -
                                                               fVar2 * (float10)(param_3 * 21.7919))
                                             - (float10)0.004045175 * fVar3) -
                           (float10)5.25865e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((800.0 <= param_3) && (param_3 < 1134.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(321682.673 -
                                                                          param_3 * 3565.08252) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 513.440708)) -
                                              (float10)0.387295093 * fVar3) +
                            (float10)4.9547989e-05 * fVar4) -
                           (float10)36581228.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1134.0 <= param_3) && (param_3 < 1193.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 218.492988 + -16377.894) -
                           fVar2 * (float10)(param_3 * 39.5388));
        goto LAB_00415217;
      }
      if ((1193.0 <= param_3) && (param_3 < 2000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)21167204.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 1123.34397 +
                                                                         -136609.91) -
                                                               fVar2 * (float10)(param_3 *
                                                                                163.413074)) +
                                             (float10)0.053968535 * fVar3) -
                           (float10)4.056395e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((2000.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 174.836315 + -8205.988) -
                           fVar2 * (float10)(param_3 * 34.3088));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1134.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 18.23012 +
                                                                          5332.653) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 11.0188191)) -
                                              (float10)0.020171603 * fVar3) +
                            (float10)2.93775e-06 * fVar4) -
                           (float10)133541.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1357.77 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 171.018431 + -3942.004) -
                           fVar2 * (float10)(param_3 * 34.3088));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 453.69)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)159994.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 217.637482 +
                                                                         -10583.817) -
                                                               fVar2 * (float10)(param_3 * 38.940488
                                                                                )) +
                                             (float10)0.035466931 * fVar3) -
                           (float10)1.9869816e-05 * fVar4));
        goto LAB_00415217;
      }
      if ((453.69 <= param_3) && (param_3 < 500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)33885874.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 10547.879893 +
                                                                         -559579.123) -
                                                               fVar2 * (float10)(param_3 *
                                                                                1702.8886493)) +
                                             (float10)2.258329444 * fVar3) -
                           (float10)0.000571066077 * fVar4));
        goto LAB_00415217;
      }
      if ((500.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 179.278285 +
                                                                          -9062.994) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 31.2283718)) +
                                              (float10)0.002633221 * fVar3) -
                            (float10)4.38058e-07 * fVar4) -
                           (float10)102387.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 453.69)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(22598.844 -
                                                                          param_3 * 579.824561) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 100.5509304)) -
                                              (float10)0.217893394 * fVar3) +
                            (float10)8.3825487e-05 * fVar4) -
                           (float10)719962.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((453.69 <= param_3) && (param_3 < 500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(553521.814 -
                                                                          param_3 * 10375.22771) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 1671.6602775)) -
                                              (float10)2.255696223 * fVar3) +
                            (float10)0.000570628019 * fVar4) -
                           (float10)33988260.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((500.0 <= param_3) && (param_3 < 6000.0)) {
        local_1c = local_14 + (3005.685 - param_3 * 6.626102);
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 923.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)78950.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 143.675547 +
                                                                       -8367.34) -
                                                             fVar2 * (float10)(param_3 * 26.1849782)
                                                             ) + (float10)0.0004858 * fVar3) -
                         (float10)1.393669e-06 * fVar4));
    }
    if ((923.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.038192e+28 * fVar3 +
                         (float10)(double)((float10)(param_3 * 204.716215 + -14130.185) -
                                          fVar2 * (float10)(param_3 * 34.3088)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 923.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(8202.243 - param_3 * 8.83693) - (float10)8.0176e-20 * fVar2));
        goto LAB_00415217;
      }
      if ((923.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(8690.316 - param_3 * 9.392159) - (float10)1.0382e+28 * fVar2))
        ;
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1519.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0x4000000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)69827.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(param_3 * 130.059 + -8115.28) -
                                           fVar2 * (float10)(param_3 * 23.4582)) -
                         (float10)0.00734768 * fVar3));
    }
    if ((1519.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.656847e+30 * fVar3 +
                         (float10)(double)((float10)(param_3 * 312.2648 + -28733.41) -
                                          fVar2 * (float10)(param_3 * 48.0)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      uStack00000014 = 0x3fd1eb851eb851ec;
      fVar2 = (float10)gMag(95.0,0.22,param_3,0.28);
      local_1c = local_14 + (double)fVar2;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1519.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)69827.0 * ((float10)1 / (float10)param_3) +
                                             ((float10)(double)((float10)(param_3 * 117.4382 +
                                                                         9744.63) -
                                                               fVar2 * (float10)(param_3 * 23.4582))
                                             - (float10)0.00734768 * fVar3)) -
                           (float10)4.41929e-21 * fVar4);
        goto LAB_00415217;
      }
      if ((1519.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 299.036 + -9993.9) -
                           fVar2 * (float10)(param_3 * 48.0));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 2896.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      _param_1 = 0x4010000000000000;
      fVar5 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)65812.0 * ((float10)1 / (float10)param_3) +
                                           (float10)(double)((float10)(double)((float10)(param_3 * 
                                                  131.9197 + -7746.302) -
                                                  fVar2 * (float10)(param_3 * 23.56414)) -
                                                  (float10)0.003443396 * fVar3) +
                                           (float10)5.66283e-07 * fVar4) -
                         (float10)1.309265e-10 * fVar5);
    }
    if ((2896.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(param_3 * 283.559746 + -30556.41) -
                                           fVar2 * (float10)(param_3 * 42.63829)) -
                         (float10)4.849315e+33 * fVar3);
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 2896.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(41831.347 - param_3 * 14.694912) + (float10)4.24519e-22 * fVar2
                           );
        goto LAB_00415217;
      }
      if ((2896.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(34095.373 - param_3 * 11.890046) +
                           (float10)4.849315e+33 * fVar2);
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 950.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(-3750.675 -
                                                                        param_3 * 9.45425) -
                                                              fVar2 * (float10)(param_3 * 12.7819))
                                            - (float10)0.00176686 * fVar3) +
                          (float10)2.681e-09 * fVar4) -
                         (float10)32374.0 * ((float10)1 / (float10)param_3));
    }
    if ((950.0 <= param_3) && (param_3 < 3350.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)563070.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 17.2003 + -7358.85)
                                                            - fVar2 * (float10)(param_3 * 16.3699))
                                          - (float10)0.00065107 * fVar3) +
                         (float10)3.0097e-08 * fVar4);
    }
    if ((3350.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)4596375.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 50.26 + -16392.8)
                                                             - fVar2 * (float10)(param_3 * 20.4695))
                                           + (float10)0.000239754 * fVar3) -
                         (float10)8.333e-09 * fVar4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 2750.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)93399.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 142.045475 +
                                                                       -8519.353) -
                                                             fVar2 * (float10)(param_3 * 26.4711)) +
                                           (float10)0.000203475 * fVar3) -
                         (float10)3.50119e-07 * fVar4));
    }
    if ((2750.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.52824e+32 * fVar3 +
                         (float10)(double)((float10)(param_3 * 271.720843 + -37669.3) -
                                          fVar2 * (float10)(param_3 * 41.77)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 2750.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(29781.555 - param_3 * 10.816418) -
                           (float10)3.06098e-23 * fVar2));
        goto LAB_00415217;
      }
      if ((2750.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(30169.902 - param_3 * 10.964695) -
                           (float10)1.528238e+32 * fVar2));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 900.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)34887.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 111.10239 +
                                                                         -8402.93) -
                                                               fVar2 * (float10)(param_3 * 27.0858))
                                             + (float10)0.000556125 * fVar3) -
                           (float10)2.6923e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((900.0 <= param_3) && (param_3 < 1128.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 83.662617 +
                                                                         -6984.083) -
                                                               fVar2 * (float10)(param_3 * 22.7536))
                                             - (float10)0.00420402 * fVar3) -
                           (float10)1.802e-06 * fVar4);
        goto LAB_00415217;
      }
      if ((1128.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)38810350.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 1673.04075 +
                                                                         -225610.846) -
                                                               fVar2 * (float10)(param_3 *
                                                                                238.182873)) +
                                             (float10)0.078615997 * fVar3) -
                           (float10)6.048207e-06 * fVar4));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 400.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)34887.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 110.556109 +
                                                                         -6965.635) -
                                                               fVar2 * (float10)(param_3 * 27.0858))
                                             + (float10)0.000556125 * fVar3) -
                           (float10)2.6923e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((400.0 <= param_3) && (param_3 < 1128.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        _param_1 = 0x4008000000000000;
        fVar4 = (float10)pow(uVar6);
        local_14 = (double)(((float10)(double)((float10)(double)((float10)(7312.2 - param_3 * 
                                                  153.033976) +
                                                  fVar2 * (float10)(param_3 * 14.9956777)) -
                                              (float10)0.050479 * fVar3) +
                            (float10)7.287217e-06 * fVar4) -
                           (float10)831810.0 * ((float10)1 / (float10)param_3));
      }
      if ((1128.0 <= param_3) && (param_3 < 1289.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 239.677322 + -18030.266) -
                           fVar2 * (float10)(param_3 * 44.5596));
        goto LAB_00415217;
      }
      if ((1289.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(334513.017 -
                                                                          param_3 * 2363.9199) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 311.409193)) -
                                              (float10)0.156030778 * fVar3) +
                            (float10)1.2408421e-05 * fVar4) -
                           (float10)64319604.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1128.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(5350.01 -
                                                                          param_3 * 86.593963) +
                                                                fVar2 * (float10)(param_3 * 5.357301
                                                                                 )) -
                                              (float10)0.046955463 * fVar3) +
                            (float10)6.860782e-06 * fVar4) -
                           (float10)374380.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1128.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 268.625903 + -16335.232) -
                           fVar2 * (float10)(param_3 * 48.7854));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1728.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0x4000000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(param_3 * 117.854 + -5179.159) -
                                           fVar2 * (float10)(param_3 * 22.096)) -
                         (float10)0.0048407 * fVar3);
    }
    if ((1728.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.12754e+31 * fVar3 +
                         (float10)(double)((float10)(param_3 * 279.135 + -27840.655) -
                                          fVar2 * (float10)(param_3 * 43.1)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      uStack00000014 = 0x3fd1eb851eb851ec;
      fVar2 = (float10)gMag(633.0,0.52,param_3,0.28);
      local_1c = local_14 + (double)fVar2;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1728.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 108.457 +
                                                                         11235.527) -
                                                               fVar2 * (float10)(param_3 * 22.096))
                                             - (float10)0.0048407 * fVar3) -
                           (float10)3.82318e-21 * fVar4);
        goto LAB_00415217;
      }
      if ((1728.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 268.598 + -9549.775) -
                           fVar2 * (float10)(param_3 * 43.1));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if ((iVar1 == 0) && (iVar1 = strcmp(param_2), iVar1 == 0)) {
    if ((298.15 <= param_3) && (param_3 < 1000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      local_1c = (double)(((float10)(double)((float10)(double)((float10)(-3480.87 -
                                                                        param_3 * 25.503038) -
                                                              fVar2 * (float10)(param_3 * 11.136)) -
                                            (float10)0.005098888 * fVar3) +
                          (float10)6.61846e-07 * fVar4) -
                         (float10)38365.0 * ((float10)1 / (float10)param_3));
      goto LAB_00415217;
    }
    if ((1000.0 <= param_3) && (param_3 < 3333.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      local_1c = (double)((float10)262905.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 12.65988 +
                                                                      -6568.763) -
                                                            fVar2 * (float10)(param_3 * 16.8138)) -
                                          (float10)0.000595798 * fVar3) + (float10)6.781e-09 * fVar4
                         );
      goto LAB_00415217;
    }
    if ((3333.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      local_1c = (double)((float10)4383200.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 31.259625 +
                                                                      -13986.728) -
                                                            fVar2 * (float10)(param_3 * 18.9536)) -
                                          (float10)0.000425243 * fVar3) +
                         (float10)1.0721e-08 * fVar4);
      goto LAB_00415217;
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 317.3)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)1632695.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 1026.693886 +
                                                                         -43821.799) -
                                                               fVar2 * (float10)(param_3 * 178.426))
                                             + (float10)0.290708 * fVar3) -
                           (float10)0.000104022667 * fVar4));
        goto LAB_00415217;
      }
      if ((317.3 <= param_3) && (param_3 < 1000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)172966.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 152.341487 +
                                                                         -9587.448) -
                                                               fVar2 * (float10)(param_3 *
                                                                                28.7335301)) +
                                             (float10)0.001715669 * fVar3) -
                           (float10)2.2829e-07 * fVar4));
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 135.876831 + -8093.075) -
                           fVar2 * (float10)(param_3 * 26.326));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)160095.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 148.672002 +
                                                                         -25976.559) -
                                                               fVar2 * (float10)(param_3 * 25.55)) +
                                             (float10)0.0034121 * fVar3) -
                           (float10)2.418867e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((500.0 <= param_3) && (param_3 < 852.35)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 77.671736 +
                                                                          -21723.721) -
                                                                fVar2 * (float10)(param_3 * 14.368))
                                              - (float10)0.00957685 * fVar3) +
                            (float10)3.93917e-07 * fVar4) -
                           (float10)141375.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((852.35 <= param_3) && (param_3 < 1500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)12495943.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 1026.02962 +
                                                                         -119408.413) -
                                                               fVar2 * (float10)(param_3 *
                                                                                149.4495562)) +
                                             (float10)0.067272364 * fVar3) -
                           (float10)6.651929e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((1500.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 153.839181 + -24524.119) -
                           fVar2 * (float10)(param_3 * 26.326));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 317.3)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)1141147.0 * ((float10)1 / (float10)param_3) +
                           (float10)(double)((float10)(double)((float10)(param_3 * 434.9430931 +
                                                                        -26316.111) -
                                                              fVar2 * (float10)(param_3 * 70.7440584
                                                                               )) -
                                            (float10)0.002898936 * fVar3) +
                           (float10)3.9049371e-05 * fVar4);
        goto LAB_00415217;
      }
      if ((317.3 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 133.291873 + -7232.449) -
                           fVar2 * (float10)(param_3 * 26.326));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 600.61)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(double)((float10)(param_3 * 101.700244 +
                                                                       -7650.085) -
                                                             fVar2 * (float10)(param_3 * 24.5242231)
                                                             ) - (float10)0.00365895 * fVar3) -
                         (float10)2.4395e-07 * fVar4);
    }
    if ((600.61 <= param_3) && (param_3 < 1200.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0xc022000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)8.054e+25 * fVar4 +
                         (float10)(double)((float10)(double)((float10)(param_3 * 154.243182 +
                                                                      -10531.095) -
                                                            fVar2 * (float10)(param_3 * 32.4913959))
                                          + (float10)0.00154613 * fVar3));
    }
    if ((1200.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      _param_1 = 0xc022000000000000;
      fVar5 = (float10)pow(uVar6);
      local_14 = (double)((float10)8.054e+25 * fVar5 +
                         (float10)(double)(((float10)(double)((float10)(double)((float10)(param_3 * 
                                                  53.139072 + 4157.616) -
                                                  fVar2 * (float10)(param_3 * 18.9640637)) -
                                                  (float10)0.002882943 * fVar3) +
                                           (float10)9.8144e-08 * fVar4) -
                                          (float10)2696755.0 * ((float10)1 / (float10)param_3)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 600.61)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 93.949561 + -2977.961) -
                                                  fVar2 * (float10)(param_3 * 24.5242231)) -
                                                  (float10)0.00365895 * fVar3) -
                                             (float10)2.4395e-07 * fVar4) -
                           (float10)6.019e-19 * fVar5);
        goto LAB_00415217;
      }
      if ((600.61 <= param_3) && (param_3 < 1200.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        local_1c = (double)((float10)0.00154613 * fVar3 +
                           (float10)(double)((float10)(param_3 * 146.176046 + -5677.958) -
                                            fVar2 * (float10)(param_3 * 32.4913959)));
        goto LAB_00415217;
      }
      if ((1200.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 45.071937 +
                                                                          9010.753) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 18.9640637)) -
                                              (float10)0.002882943 * fVar3) +
                            (float10)9.8144e-08 * fVar4) -
                           (float10)2696755.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1300.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)7974.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 124.388275 +
                                                                       -7595.631) -
                                                             fVar2 * (float10)(param_3 * 24.5526)) -
                                           (float10)0.00248297 * fVar3) -
                         (float10)2.0138e-08 * fVar4));
    }
    if ((1300.0 <= param_3) && (param_3 < 2041.5)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 161.529615 +
                                                                        -9253.174) -
                                                              fVar2 * (float10)(param_3 * 30.2527))
                                            + (float10)0.002321665 * fVar3) -
                          (float10)6.56946e-07 * fVar4) -
                         (float10)272106.0 * ((float10)1 / (float10)param_3));
    }
    if ((2041.5 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)71539020.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 1019.358919 +
                                                                       -222048.216) -
                                                             fVar2 * (float10)(param_3 * 136.192996)
                                                             ) + (float10)0.020454938 * fVar3) -
                         (float10)7.59259e-07 * fVar4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 600.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)7974.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 115.113092 +
                                                                         12518.385) -
                                                               fVar2 * (float10)(param_3 * 24.5526))
                                             - (float10)0.00248297 * fVar3) -
                           (float10)2.0138e-08 * fVar4));
        goto LAB_00415217;
      }
      if ((600.0 <= param_3) && (param_3 < 2041.5)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 32.94182 +
                                                                          19023.491) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 12.3403769)) -
                                              (float10)0.011551507 * fVar3) +
                            (float10)9.31516e-07 * fVar4) -
                           (float10)601426.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((2041.5 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 205.858962 + 1404.468) -
                           fVar2 * (float10)(param_3 * 36.5));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 3459.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0x4000000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(param_3 * 123.758773 + -7305.045) -
                                           fVar2 * (float10)(param_3 * 23.6892641)) -
                         (float10)0.002723387 * fVar3);
    }
    if ((3459.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(38514.17 -
                                                                        param_3 * 65.920606) +
                                                              fVar2 * (float10)(param_3 * 0.0645635)
                                                              ) - (float10)0.008050184 * fVar3) +
                          (float10)2.19551e-07 * fVar4) -
                         (float10)15938253.0 * ((float10)1 / (float10)param_3));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1000.0)) {
        local_1c = local_14 + (45296.708 - param_3 * 11.184298);
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 3459.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(73366.024 -
                                                                          param_3 * 237.298894) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 31.1472995)) -
                                              (float10)0.013460417 * fVar3) +
                            (float10)7.69496e-07 * fVar4) -
                           (float10)4421721.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((3459.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)15938253.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 394.079147 +
                                                                         -43815.6) -
                                                               fVar2 * (float10)(param_3 *
                                                                                50.0645635)) +
                                             (float10)0.008050184 * fVar3) -
                           (float10)2.19551e-07 * fVar4));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)56377.0 * ((float10)1 / (float10)param_3) +
                           (float10)(double)((float10)(double)((float10)(param_3 * 127.866233 +
                                                                        -7561.873) -
                                                              fVar2 * (float10)(param_3 * 22.9143287
                                                                               )) -
                                            (float10)0.004062566 * fVar3) +
                           (float10)1.7641e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((1500.0 <= param_3) && (param_3 < 2607.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)11063885.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 489.516214 +
                                                                         -59448.103) -
                                                               fVar2 * (float10)(param_3 *
                                                                                72.3241219)) +
                                             (float10)0.018726245 * fVar3) -
                           (float10)1.952433e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((2607.0 <= param_3) && (param_3 < 2740.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)13082992629.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 168610.517401 +
                                                                         -38588773.031) -
                                                               fVar2 * (float10)(param_3 *
                                                                                21329.7050475)) +
                                             (float10)5.221638997 * fVar3) -
                           (float10)0.000240245985 * fVar4));
        goto LAB_00415217;
      }
      if ((2740.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 364.482314 + -55768.304) -
                           fVar2 * (float10)(param_3 * 51.8816));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 800.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)56377.0 * ((float10)1 / (float10)param_3) +
                           (float10)(double)((float10)(double)((float10)(param_3 * 119.467485 +
                                                                        19918.743) -
                                                              fVar2 * (float10)(param_3 * 22.9143287
                                                                               )) -
                                            (float10)0.004062566 * fVar3) +
                           (float10)1.7641e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((800.0 <= param_3) && (param_3 < 2607.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(50827.232 -
                                                                          param_3 * 179.818561) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 19.539341)) -
                                              (float10)0.026524167 * fVar3) +
                            (float10)1.667839e-06 * fVar4) -
                           (float10)3861125.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((2607.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 349.673561 + -17161.807) -
                           fVar2 * (float10)(param_3 * 51.8816));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 368.3)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)7.754333e-06 * fVar4 +
                           (float10)(double)((float10)(double)((float10)(param_3 * 55.417762 +
                                                                        -5228.956) -
                                                              fVar2 * (float10)(param_3 * 11.007)) -
                                            (float10)0.026529 * fVar3));
        goto LAB_00415217;
      }
      if ((368.3 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)39910.0 * ((float10)1 / (float10)param_3) +
                           (float10)(double)((float10)(double)((float10)(param_3 * 94.692922 +
                                                                        -6513.769) -
                                                              fVar2 * (float10)(param_3 * 17.941839)
                                                              ) - (float10)0.010895125 * fVar3) +
                           (float10)1.402558e-06 * fVar4);
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 388.36)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 77.889686 +
                                                                          -4001.549) -
                                                                fVar2 * (float10)(param_3 * 15.504))
                                              - (float10)0.018629 * fVar3) -
                            (float10)2.4942e-07 * fVar4) -
                           (float10)113945.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((388.36 <= param_3) && (param_3 < 428.14)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)264673500.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 118449.585 +
                                                                         -5285183.35) -
                                                               fVar2 * (float10)(param_3 * 19762.4))
                                             + (float10)32.79275 * fVar3) -
                           (float10)0.0102214167 * fVar4));
        goto LAB_00415217;
      }
      if ((428.14 <= param_3) && (param_3 < 432.25)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 319914.078 +
                                                                         -8174995.23) -
                                                               fVar2 * (float10)(param_3 * 57607.3))
                                             + (float10)135.3045 * fVar3) -
                           (float10)0.0529973333 * fVar4);
        goto LAB_00415217;
      }
      if ((432.25 <= param_3) && (param_3 < 453.14)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 7758.83993 +
                                                                         -219408.801) -
                                                               fVar2 * (float10)(param_3 * 1371.85))
                                             + (float10)2.845035 * fVar3) -
                           (float10)0.00101380333 * fVar4);
        goto LAB_00415217;
      }
      if ((453.14 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 176.35482 + -6889.972) -
                           fVar2 * (float10)(param_3 * 32.0));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 903.9)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)100625.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 156.154689 +
                                                                       -9242.858) -
                                                             fVar2 * (float10)(param_3 * 30.5130752)
                                                             ) + (float10)0.007748768 * fVar3) -
                         (float10)3.003415e-06 * fVar4));
    }
    if ((903.9 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)1.610442e+27 * fVar3 +
                         (float10)(double)((float10)(param_3 * 169.485713 + -11738.671) -
                                          fVar2 * (float10)(param_3 * 31.38)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 903.9)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)100625.0 * ((float10)1 / (float10)param_3) +
                                             ((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 134.231525 + 10579.47) -
                                                  fVar2 * (float10)(param_3 * 30.5130752)) +
                                                  (float10)0.007748768 * fVar3) -
                                             (float10)3.003415e-06 * fVar4)) -
                           (float10)1.74847e-20 * fVar5);
        goto LAB_00415217;
      }
      if ((903.9 <= param_3) && (param_3 < 1600.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 147.455986 + 8175.359) -
                           fVar2 * (float10)(param_3 * 31.38));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 800.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)72177.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 153.48097 +
                                                                         -8689.547) -
                                                               fVar2 * (float10)(param_3 * 28.1882))
                                             + (float10)0.00321892 * fVar3) -
                           (float10)1.64531e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((800.0 <= param_3) && (param_3 < 1608.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 132.759582 +
                                                                         -7511.295) -
                                                               fVar2 * (float10)(param_3 * 24.9132))
                                             - (float10)0.000573295 * fVar3) -
                           (float10)8.59345e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((1608.0 <= param_3) && (param_3 < 2000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(261143.04 -
                                                                          param_3 * 1817.92245) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 241.441051)) -
                                              (float10)0.117529396 * fVar3) +
                            (float10)8.7398e-06 * fVar4) -
                           (float10)50607159.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((2000.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 286.474338 + -30515.246) -
                           fVar2 * (float10)(param_3 * 44.2249));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 820.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)72177.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 152.456835 +
                                                                         -6709.819) -
                                                               fVar2 * (float10)(param_3 * 28.1882))
                                             + (float10)0.00321892 * fVar3) -
                           (float10)1.64531e-06 * fVar4));
        goto LAB_00415217;
      }
      if ((820.0 <= param_3) && (param_3 < 1000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 131.735447 +
                                                                         -5531.567) -
                                                               fVar2 * (float10)(param_3 * 24.9132))
                                             - (float10)0.000573295 * fVar3) -
                           (float10)8.59345e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 1608.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(230161.408 -
                                                                          param_3 * 2004.054685) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 276.7666402)) -
                                              (float10)0.167120107 * fVar3) +
                            (float10)1.5637371e-05 * fVar4) -
                           (float10)33783257.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1608.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 283.642312 + -25928.011) -
                           fVar2 * (float10)(param_3 * 44.2249));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1608.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 45.427539 +
                                                                          6478.66) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 10.7967803)) -
                                              (float10)0.020636524 * fVar3) +
                            (float10)2.13106e-06 * fVar4) -
                           (float10)158106.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1608.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 275.871695 + -11832.111) -
                           fVar2 * (float10)(param_3 * 44.2249));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1687.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)176667.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 137.236859 +
                                                                       -8162.609) -
                                                             fVar2 * (float10)(param_3 * 22.8317533)
                                                             ) - (float10)0.001912904 * fVar3) -
                         (float10)3.552e-09 * fVar4));
    }
    if ((1687.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(param_3 * 167.281367 + -9457.642) -
                                           fVar2 * (float10)(param_3 * 27.196)) -
                         (float10)4.2037e+30 * fVar3);
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1687.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(50696.36 - param_3 * 30.099439) + (float10)2.0931e-21 * fVar2);
        goto LAB_00415217;
      }
      if ((1687.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(49828.165 - param_3 * 29.559068) + (float10)4.2037e+30 * fVar2)
        ;
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 505.08)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 65.427891 +
                                                                          -5855.135) -
                                                                fVar2 * (float10)(param_3 * 15.961))
                                              - (float10)0.0188702 * fVar3) +
                            (float10)3.121167e-06 * fVar4) -
                           (float10)61960.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((505.08 <= param_3) && (param_3 < 800.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)(((float10)(double)((float10)(double)((float10)(param_3
                                                                                             * 
                                                  3.989845 + 2524.724) -
                                                  fVar2 * (float10)(param_3 * 8.2590486)) -
                                                  (float10)0.016814429 * fVar3) +
                                              (float10)2.623131e-06 * fVar4) -
                                             (float10)1081244.0 * ((float10)1 / (float10)param_3)) -
                           (float10)1.2307e+25 * fVar5);
        goto LAB_00415217;
      }
      if ((800.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(param_3 * 138.981456 + -8256.959) -
                                             fVar2 * (float10)(param_3 * 28.4512)) -
                           (float10)1.2307e+25 * fVar3);
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 505.08)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)1.47031e-18 * fVar5 +
                           (float10)(double)(((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 51.337011 + 1249.087) -
                                                  fVar2 * (float10)(param_3 * 15.961)) -
                                                  (float10)0.0188702 * fVar3) +
                                             (float10)3.121167e-06 * fVar4) -
                                            (float10)61960.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((505.08 <= param_3) && (param_3 < 800.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(9495.429 -
                                                                          param_3 * 9.823457) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 8.2590486)) -
                                              (float10)0.016814429 * fVar3) +
                            (float10)2.623131e-06 * fVar4) -
                           (float10)1081244.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((800.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 125.168154 + -1286.254) -
                           fVar2 * (float10)(param_3 * 28.4512));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 820.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 107.183879 +
                                                                          -7532.367) -
                                                                fVar2 * (float10)(param_3 * 23.905))
                                              - (float10)0.00461225 * fVar3) -
                            (float10)1.67477e-07 * fVar4) -
                           (float10)2055.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((820.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)850134.0 * ((float10)1 / (float10)param_3) +
                           (float10)(double)((float10)(double)((float10)(param_3 * 153.196104 +
                                                                        -13380.102) -
                                                              fVar2 * (float10)(param_3 * 30.0905432
                                                                               )) -
                                            (float10)0.003251266 * fVar3) +
                           (float10)1.84189e-07 * fVar4);
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 820.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)-6662.650346 -
                                                                (float10)(param_3 * 25.6708365) *
                                                                fVar2) - (float10)0.00312672 * fVar3
                                              ) + (float10)2.2965e-07 * fVar4) -
                           (float10)27649.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((820.0 <= param_3) && (param_3 < 1050.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        _param_1 = 0x4008000000000000;
        fVar4 = (float10)pow(uVar6);
        local_14 = (double)((float10)16495.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 122.067301 +
                                                                         -6970.594) -
                                                               fVar2 * (float10)(param_3 * 26.57)) -
                                             (float10)0.0019493 * fVar3) -
                           (float10)1.7895e-08 * fVar4));
      }
      if ((1050.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 0.423037 +
                                                                          8168.357) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 9.7788593)) -
                                              (float10)0.009539908 * fVar3) +
                            (float10)5.20221e-07 * fVar4) -
                           (float10)2414794.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1050.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(2194.997 -
                                                                          param_3 * 10.118994) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 5.0668978)) -
                                              (float10)0.031840595 * fVar3) +
                            (float10)4.981237e-06 * fVar4) -
                           (float10)265559.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1050.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 213.406219 + -10855.29) -
                           fVar2 * (float10)(param_3 * 39.463));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 1300.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 119.139857 +
                                                                        -7285.889) -
                                                              fVar2 * (float10)(param_3 * 23.7592624
                                                                               )) -
                                            (float10)0.002623033 * fVar3) +
                          (float10)1.70109e-07 * fVar4) -
                         (float10)3293.0 * ((float10)1 / (float10)param_3));
    }
    if ((1300.0 <= param_3) && (param_3 < 2500.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)2429586.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 243.88676 +
                                                                       -22389.955) -
                                                             fVar2 * (float10)(param_3 * 41.137088))
                                           + (float10)0.006167572 * fVar3) -
                         (float10)6.55136e-07 * fVar4));
    }
    if ((2500.0 <= param_3) && (param_3 < 3290.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(229382.886 -
                                                                        param_3 * 722.59722) +
                                                              fVar2 * (float10)(param_3 * 78.5244752
                                                                               )) -
                                            (float10)0.017983376 * fVar3) +
                          (float10)1.95033e-07 * fVar4) -
                         (float10)93813648.0 * ((float10)1 / (float10)param_3));
    }
    if ((3290.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)554714342.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 2985.491246 +
                                                                       -1042384.014) -
                                                             fVar2 * (float10)(param_3 * 362.1591318
                                                                              )) +
                                           (float10)0.043117795 * fVar3) -
                         (float10)1.055148e-06 * fVar4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1000.0)) {
        local_1c = local_14 + (29160.975 - param_3 * 7.578729);
        goto LAB_00415217;
      }
      if ((1000.0 <= param_3) && (param_3 < 1300.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(51170.228 -
                                                                          param_3 * 181.121652) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 23.7872147)) -
                                              (float10)0.009707033 * fVar3) +
                            (float10)4.4449e-07 * fVar4) -
                           (float10)3520045.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((1300.0 <= param_3) && (param_3 < 2500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(66274.294 -
                                                                          param_3 * 305.868555) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 41.1650403)) -
                                              (float10)0.018497638 * fVar3) +
                            (float10)1.269735e-06 * fVar4) -
                           (float10)5952924.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((2500.0 <= param_3) && (param_3 < 3290.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)90290310.0 * ((float10)1 / (float10)param_3) +
                           (float10)(double)((float10)(double)((float10)(param_3 * 660.615425 +
                                                                        -185498.547) -
                                                              fVar2 * (float10)(param_3 * 78.4965229
                                                                               )) +
                                            (float10)0.00565331 * fVar3) +
                           (float10)4.19566e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((3290.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(1036069.471 -
                                                                          param_3 * 2727.380373) +
                                                                fVar2 * (float10)(param_3 *
                                                                                 320.3191318)) -
                                              (float10)0.043117795 * fVar3) +
                            (float10)1.055148e-06 * fVar4) -
                           (float10)554714342.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 900.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)72636.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 133.615208 +
                                                                      -8059.921) -
                                                            fVar2 * (float10)(param_3 * 23.9933)) -
                                          (float10)0.004777975 * fVar3) +
                         (float10)1.06716e-07 * fVar4);
    }
    if ((900.0 <= param_3) && (param_3 < 1155.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 66.976538 +
                                                                        908.837) -
                                                              fVar2 * (float10)(param_3 * 14.9466))
                                            - (float10)0.0081465 * fVar3) +
                          (float10)2.02715e-07 * fVar4) -
                         (float10)1477660.0 * ((float10)1 / (float10)param_3));
    }
    if ((1155.0 <= param_3) && (param_3 < 1941.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)42680.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 132.988068 +
                                                                       -7811.815) -
                                                             fVar2 * (float10)(param_3 * 23.9887)) -
                                           (float10)0.0042033 * fVar3) - (float10)9.0876e-08 * fVar4
                         ));
    }
    if ((1941.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)36699805.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(double)((float10)(param_3 * 638.806871 +
                                                                       -124526.786) -
                                                             fVar2 * (float10)(param_3 * 87.2182461)
                                                             ) + (float10)0.008204849 * fVar3) -
                         (float10)3.04747e-07 * fVar4));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 900.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(param_3 * 1.099 + 6787.9)
                                                                - fVar2 * (float10)(param_3 * 1.5835
                                                                                   )) +
                                              (float10)0.004114 * fVar3) -
                            (float10)3.8552e-07 * fVar4) -
                           (float10)65428.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((900.0 <= param_3) && (param_3 < 1155.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(param_3 * 1.72613 +
                                                                          6539.8) -
                                                                fVar2 * (float10)(param_3 * 1.5881))
                                              + (float10)0.0035395 * fVar3) -
                            (float10)1.8793e-07 * fVar4) -
                           (float10)35472.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((1155.0 <= param_3) && (param_3 < 1941.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(param_3 * 38.38987 +
                                                                          5758.6) -
                                                                fVar2 * (float10)(param_3 * 7.4305))
                                              + (float10)0.0093636 * fVar3) -
                            (float10)1.04805e-06 * fVar4) -
                           (float10)525093.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((1941.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(-1376.0 - param_3 * 0.15859) + (float10)4.17375e+31 * fVar2);
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 900.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)72636.0 * ((float10)1 / (float10)param_3) +
                           (float10)(double)((float10)(double)((float10)(param_3 * 133.615208 +
                                                                        -8059.921) -
                                                              fVar2 * (float10)(param_3 * 23.9933))
                                            - (float10)0.004777975 * fVar3) +
                           (float10)1.06716e-07 * fVar4);
        goto LAB_00415217;
      }
      if ((900.0 <= param_3) && (param_3 < 1941.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)42680.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 132.988068 +
                                                                         -7811.815) -
                                                               fVar2 * (float10)(param_3 * 23.9887))
                                             - (float10)0.0042033 * fVar3) -
                           (float10)9.0876e-08 * fVar4));
        goto LAB_00415217;
      }
      if ((1941.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)36699805.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 638.806871 +
                                                                         -124526.786) -
                                                               fVar2 * (float10)(param_3 *
                                                                                87.2182461)) +
                                             (float10)0.008204849 * fVar3) -
                           (float10)3.04747e-07 * fVar4));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 790.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)69460.0 * ((float10)1 / (float10)param_3) +
                         (float10)(double)((float10)(double)((float10)(param_3 * 133.346053 +
                                                                      -7930.43) -
                                                            fVar2 * (float10)(param_3 * 24.134)) -
                                          (float10)0.003098 * fVar3) + (float10)1.2175e-07 * fVar4);
    }
    if ((790.0 <= param_3) && (param_3 < 2183.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(double)((float10)(param_3 * 143.291093 +
                                                                       -7967.842) -
                                                             fVar2 * (float10)(param_3 * 25.9)) +
                                           (float10)6.25e-05 * fVar3) - (float10)6.8e-07 * fVar4);
    }
    if ((2183.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)6.44389e+31 * fVar3 +
                         (float10)(double)((float10)(param_3 * 321.140783 + -41689.864) -
                                          fVar2 * (float10)(param_3 * 47.43)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 2183.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(20764.117 - param_3 * 9.455552) - (float10)5.19136e-22 * fVar2
                           ));
        goto LAB_00415217;
      }
      if ((2183.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(22072.354 - param_3 * 10.0848) - (float10)6.44389e+31 * fVar2)
                           );
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 3695.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      fVar4 = (float10)pow(uVar6);
      fVar5 = (float10)pow(uVar6);
      local_1c = (double)((float10)(double)((float10)44500.0 * ((float10)1 / (float10)param_3) +
                                           (float10)(double)((float10)(double)((float10)(param_3 * 
                                                  130.4 + -7646.311) -
                                                  fVar2 * (float10)(param_3 * 24.1)) -
                                                  (float10)0.001936 * fVar3) +
                                           (float10)2.07e-07 * fVar4) - (float10)5.33e-11 * fVar5);
      goto LAB_00415217;
    }
    if ((3695.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      local_1c = (double)((float10)1.528621e+33 * fVar3 +
                         (float10)(double)((float10)(param_3 * 389.362335 + -82868.801) -
                                          fVar2 * (float10)(param_3 * 54.0)));
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 3695.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)(52160.584 - param_3 * 14.10999) -
                           (float10)2.713468e-24 * fVar2);
        goto LAB_00415217;
      }
      if ((3695.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)(52432.76 - param_3 * 14.1873) - (float10)1.921718e+33 * fVar2)
        ;
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1500.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 117.532124 +
                                                                          -7347.055) -
                                                                fVar2 * (float10)(param_3 * 23.8685)
                                                                ) - (float10)0.003845475 * fVar3) +
                            (float10)1.1125e-08 * fVar4) -
                           (float10)16486.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1500.0 <= param_3) && (param_3 < 1799.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)(double)((float10)(double)((float10)(param_3 * 229.831717 +
                                                                         -15802.62) -
                                                               fVar2 * (float10)(param_3 * 40.2851))
                                             + (float10)0.0068095 * fVar3) -
                           (float10)1.14182e-06 * fVar4);
        goto LAB_00415217;
      }
      if ((1799.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)((float10)20866567.0 * ((float10)1 / (float10)param_3) +
                           ((float10)(double)((float10)(double)((float10)(param_3 * 393.885821 +
                                                                         -72946.216) -
                                                               fVar2 * (float10)(param_3 *
                                                                                58.2078433)) +
                                             (float10)0.002436461 * fVar3) -
                           (float10)7.2627e-08 * fVar4));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1752.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 97.522398 +
                                                                          -1861.198) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 20.940576)) -
                                              (float10)0.007995833 * fVar3) +
                            (float10)7.58716e-07 * fVar4) -
                           (float10)54349.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1752.0 <= param_3) && (param_3 < 1799.0)) {
        fVar2 = (float10)log(uVar6);
        local_14 = (double)((float10)(param_3 * 195.741984 + -10207.724) -
                           fVar2 * (float10)(param_3 * 35.0201));
      }
      if ((1799.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)(fVar2 * (float10)(param_3 * 39.8075986) +
                           (float10)(104813.954 - param_3 * 386.167564));
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 1799.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        local_1c = (double)(((float10)(double)((float10)(double)((float10)(param_3 * 59.921688 +
                                                                          3934.121) -
                                                                fVar2 * (float10)(param_3 *
                                                                                 14.8146562)) -
                                              (float10)0.015623487 * fVar3) +
                            (float10)1.442946e-06 * fVar4) -
                           (float10)140695.0 * ((float10)1 / (float10)param_3));
        goto LAB_00415217;
      }
      if ((1799.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)(param_3 * 258.004539 + -13337.609) -
                           fVar2 * (float10)(param_3 * 43.0952));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 692.68)) {
      fVar2 = (float10)log(uVar6);
      fVar3 = (float10)pow(uVar6);
      _param_1 = 0x4008000000000000;
      fVar4 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(double)((float10)(param_3 * 118.470069 +
                                                                       -7285.787) -
                                                             fVar2 * (float10)(param_3 * 23.701314))
                                           - (float10)0.001712034 * fVar3) -
                         (float10)1.264963e-06 * fVar4);
    }
    if ((692.68 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0xc022000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)4.70517e+26 * fVar3 +
                         (float10)(double)((float10)(param_3 * 172.34566 + -11070.559) -
                                          fVar2 * (float10)(param_3 * 31.38)));
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 923.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(double)((float10)(double)((float10)(double)((float10)(param_3 
                                                  * 108.177079 + -128.574) -
                                                  fVar2 * (float10)(param_3 * 23.701314)) -
                                                  (float10)0.001712034 * fVar3) -
                                             (float10)1.264963e-06 * fVar4) -
                           (float10)3.5896e-19 * fVar5));
        goto LAB_00415217;
      }
      if ((923.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)log(uVar6);
        local_1c = (double)((float10)local_14 +
                           ((float10)(param_3 * 161.608594 + -3620.391) -
                           fVar2 * (float10)(param_3 * 31.38)));
        goto LAB_00415217;
      }
    }
  }
  iVar1 = strcmp(param_1);
  if (iVar1 == 0) {
    if ((298.15 <= param_3) && (param_3 < 2128.0)) {
      fVar2 = (float10)log(uVar6);
      _param_1 = 0x4000000000000000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)34971.0 * ((float10)1 / (float10)param_3) +
                         ((float10)(double)((float10)(param_3 * 125.64905 + -7827.595) -
                                           fVar2 * (float10)(param_3 * 24.1618)) -
                         (float10)0.00437791 * fVar3));
    }
    if ((2128.0 <= param_3) && (param_3 < 6000.0)) {
      fVar2 = (float10)log(uVar6);
      param_2 = (char *)0xc0220000;
      fVar3 = (float10)pow(uVar6);
      local_14 = (double)((float10)(double)((float10)(param_3 * 262.724183 + -26085.921) -
                                           fVar2 * (float10)(param_3 * 42.144)) -
                         (float10)1.342895e+31 * fVar3);
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      local_1c = local_14;
      goto LAB_00415217;
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 2128.0)) {
        fVar2 = (float10)log(uVar6);
        fVar3 = (float10)pow(uVar6);
        fVar4 = (float10)pow(uVar6);
        fVar5 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (((float10)(double)((float10)(double)((float10)(double)((float10)(
                                                  7302.056 - param_3 * 0.70335) -
                                                  fVar2 * (float10)(param_3 * 1.445606)) +
                                                  (float10)0.004037826 * fVar3) -
                                              (float10)9.7289735e-09 * fVar4) -
                            (float10)7.6142894e-11 * fVar5) -
                           (float10)9737.0 * ((float10)1 / (float10)param_3)));
        goto LAB_00415217;
      }
      if ((2128.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(param_3 * 1.56 + -4620.0) + (float10)1.4005e+32 * fVar2);
        goto LAB_00415217;
      }
    }
    iVar1 = strcmp(param_2);
    if (iVar1 == 0) {
      if ((298.15 <= param_3) && (param_3 < 2128.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(18147.69 - param_3 * 9.080812) + (float10)1.6275e-22 * fVar2);
        goto LAB_00415217;
      }
      if ((2128.0 <= param_3) && (param_3 < 6000.0)) {
        fVar2 = (float10)pow(uVar6);
        local_1c = (double)((float10)local_14 +
                           (float10)(17804.661 - param_3 * 8.911574) + (float10)1.342895e+31 * fVar2
                           );
        goto LAB_00415217;
      }
    }
  }
  local_1c = 0.0;
LAB_00415217:
  return (float10)local_1c;
}


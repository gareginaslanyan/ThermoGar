// rea decompile_all
// name: tmagfu_0
// address: 0x468b9e
// body: available
// range: 0x468b9e-0x469bc1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* tmagfu_0(int, int*, int*, double*, double*, double*, double*, double*, double*, double*, double*)
    */

undefined4 __cdecl
tmagfu_0(int param_1,int *param_2,int *param_3,double *param_4,double *param_5,double *param_6,
        double *param_7,double *param_8,double *param_9,double *param_10,double *param_11)

{
  double dVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  
  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::useac =
       param_1 == 1;
  *param_5 = 0.0;
  *param_4 = 0.0;
  *param_6 = 0.0;
  *param_7 = 0.0;
  *param_8 = 0.0;
  *param_9 = 0.0;
  *param_10 = 0.0;
  if (*(int *)(&DAT_00530bb4 + *param_2 * 0x28) != 0) {
    if ((*(int *)(&DAT_00530ba4 + *param_2 * 0x28) == 1) &&
       (*(int *)(&DAT_0053ee64 + *(int *)(&DAT_00530ba8 + *param_2 * 0x28) * 0x1c) == 1)) {
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::l =
           *(int *)(&DAT_0053ee68 + *(int *)(&DAT_00530ba8 + *param_2 * 0x28) * 0x1c);
      *param_5 = *(double *)
                  (&DAT_00798be8 +
                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                  ::l * 0x18);
      *param_4 = *(double *)
                  (&DAT_00798bf0 +
                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                  ::l * 0x18);
    }
    else {
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::jsp =
           *param_3;
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::isp2
           = 0;
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::k =
           *(int *)(&DAT_00530ba8 + *param_2 * 0x28);
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::k2 =
           tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
           k + *(int *)(&DAT_00530ba4 + *param_2 * 0x28) + -1;
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::k1 =
           tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
           k;
      for (; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
             ::k <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::k2;
          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::k
               = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::k + 1) {
        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::ip1
             = *(int *)(&DAT_0053ee70 +
                       tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                       ::k * 0x1c);
        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::ip2
             = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::ip1 + *(int *)(&DAT_0053ee6c +
                               tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                               ::k * 0x1c) + -1;
        if (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::ip1 <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip2) {
          for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::n = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip1;
              tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
              ::n <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip2;
              tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
              ::n = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::n + 1) {
            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::ipol = 0;
            for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::m = 1; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m < 8;
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::m + 2) {
              if (*(int *)(&_istch +
                          (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                           ::n * 0x1f +
                          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m) * 4) != 0) {
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::ipol = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                         ::ipol + 1;
                *(undefined4 *)
                 (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::ipow +
                 tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::ipol * 4) = *(undefined4 *)
                                (&DAT_00ffe6c4 +
                                (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                 ::n * 0x1f +
                                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                ::m) * 4);
                *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::ipel +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::ipol * 4) =
                     *param_3 +
                     *(int *)(&_istch +
                             (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                              ::n * 0x1f +
                             tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                             ::m) * 4);
              }
            }
            _yy = 1.0;
            _v0 = 1.0;
            for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::m = 1; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                 ::ipol;
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::m + 1) {
              if (*(int *)(&_izuc + *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                              ::ipel +
                                            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                            ::m * 4) * 4) == 0) goto LAB_00468ffc;
              if (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                  ::useac == '\0') {
                *(undefined8 *)
                 (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                         ::m * 8) =
                     *(undefined8 *)
                      (&_conc + *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                          ::ipel +
                                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                        ::m * 4) * 8);
              }
              else {
                *(double *)
                 (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                         ::m * 8) =
                     param_11[*(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                        ::ipel +
                                      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                      ::m * 4) - *param_3];
              }
              _yy = _yy * *(double *)
                           (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                             ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                   ::m * 8);
              _v0 = _v0 - *(double *)
                           (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                             ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                   ::m * 8);
            }
            _vfct = 1.0;
            if ((tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::ipol == 2) && ((DAT_01c39a44 < 0 || (DAT_01c39a48 < 0)))) {
              if (0 < DAT_01c39a44) {
                fVar2 = (float10)power(DAT_01c39d98 - DAT_01c39da0,DAT_01c39a44);
                _vfct = (double)fVar2;
              }
              if (0 < DAT_01c39a48) {
                fVar2 = (float10)power(DAT_01c39da0 - DAT_01c39d98,DAT_01c39a48);
                _vfct = (double)fVar2;
              }
            }
            else {
              for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::m = 1; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                            ::m <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                   ::ipol;
                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                  ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::m + 1) {
                if (1 < *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                  ::ipow +
                                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                ::m * 4)) {
                  fVar2 = (float10)power(_v0 / (double)
                                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::ipol +
                                         *(double *)
                                          (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                            ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::m * 8),
                                         *(int *)(&
                                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::ipow + 
                                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::m * 4) + -1);
                  _vfct = (double)((float10)_vfct * fVar2);
                }
              }
            }
            _add = _yy * _vfct;
            *param_5 = *param_5 +
                       *(double *)
                        (&DAT_00798be8 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::n * 0x18) * _add;
            *param_4 = *param_4 +
                       *(double *)
                        (&DAT_00798bf0 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::n * 0x18) * _add;
LAB_00468ffc:
          }
        }
        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::l =
             *(int *)(&DAT_0053ee68 +
                     tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::k * 0x1c);
        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::l2
             = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::l + *(int *)(&DAT_0053ee64 +
                             tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                             ::k * 0x1c) + -1;
        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::l1
             = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::l;
        for (; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::l <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::l2;
            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::l = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                  ::l + 1) {
          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
          jsp = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::jsp + 1;
          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
          isp2 = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::isp2 + 1;
          *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::izus +
                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                  ::isp2 * 4) =
               tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::jsp;
          if (_itcf == 0) {
            if (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::useac == '\0') {
              _add = *(double *)
                      (&_asubl +
                      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::k * 8) *
                     *(double *)
                      (&_conc + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                ::jsp * 8);
            }
            else {
              _add = *(double *)
                      (&_asubl +
                      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::k * 8) *
                     param_11[(tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                               ::l - tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                     ::l1) + 1];
            }
            *param_5 = *param_5 +
                       *(double *)
                        (&DAT_00798be8 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::l * 0x18) * _add;
            *param_4 = *param_4 +
                       *(double *)
                        (&DAT_00798bf0 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::l * 0x18) * _add;
          }
        }
      }
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::ip1 =
           *(int *)(&DAT_00530bb0 + *param_2 * 0x28);
      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::ip2 =
           tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
           ip1 + *(int *)(&DAT_00530bac + *param_2 * 0x28) + -1;
      if (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
          ip1 <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::ip2) {
        if (_itcf != 0) {
          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
          ip2 = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::ip1 + *(int *)(&DAT_01524764 + *param_2 * 0xc) + -1;
          for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::n = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip1;
              tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
              ::n <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip2;
              tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
              ::n = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::n + 1) {
            _vv = 1.0;
            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::ipol = 0;
            for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::m = 2; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m < 0x1f;
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::m + 1) {
              if (*(int *)(&_istch +
                          (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                           ::n * 0x1f +
                          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m) * 4) != 0) {
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::ipol = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                         ::ipol + 1;
                *(undefined4 *)
                 (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::ipel +
                 tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::ipol * 4) = *(undefined4 *)
                                (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                  ::izus +
                                *(int *)(&_istch +
                                        (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                         ::n * 0x1f +
                                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                        ::m) * 4) * 4);
                if (*(int *)(&_izuc + *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                ::ipel +
                                              tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                              ::ipol * 4) * 4) == 0) goto LAB_004692ea;
                _vv = _vv * *(double *)
                             (&_conc + *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                 ::ipel +
                                               tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                               ::ipol * 4) * 8);
              }
            }
            *param_5 = *param_5 +
                       *(double *)
                        (&DAT_00798be8 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::n * 0x18) * _vv;
            *param_4 = *param_4 +
                       *(double *)
                        (&DAT_00798bf0 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::n * 0x18) * _vv;
LAB_004692ea:
          }
          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
          ip1 = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::ip2 + 1;
          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)::
          ip2 = *(int *)(&DAT_00530bb0 + *param_2 * 0x28) +
                *(int *)(&DAT_00530bac + *param_2 * 0x28) + -1;
        }
        if (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::ip1 <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip2) {
          for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
               ::n = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip1;
              tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
              ::n <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ip2;
              tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
              ::n = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::n + 1) {
            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::ipol = 0;
            for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::m = 1; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m < 0x1e;
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::m + 2) {
              if (*(int *)(&_istch +
                          (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                           ::n * 0x1f +
                          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m) * 4) != 0) {
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::ipol = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                         ::ipol + 1;
                *(undefined4 *)
                 (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::ipow +
                 tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::ipol * 4) = *(undefined4 *)
                                (&DAT_00ffe6c4 +
                                (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                 ::n * 0x1f +
                                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                ::m) * 4);
                *(undefined4 *)
                 (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::ipel +
                 tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                 ::ipol * 4) = *(undefined4 *)
                                (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                  ::izus +
                                *(int *)(&_istch +
                                        (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                         ::n * 0x1f +
                                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                        ::m) * 4) * 4);
              }
            }
            _vv = 1.0;
            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::m = 2;
            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
            ::m1 = 1;
LAB_00469421:
            do {
              if (*(int *)(&DAT_00b2ad88 +
                          *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                    ::ipel +
                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                  ::m1 * 4) * 0x10) ==
                  *(int *)(&DAT_00b2ad88 +
                          *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                    ::ipel +
                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                  ::m * 4) * 0x10)) {
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::m + 1;
                if (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::m <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                           ::ipol) goto LAB_00469421;
              }
              do {
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m2 = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                       ::m + -1;
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::k = 0;
                _yy = 1.0;
                for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                           ::m1;
                    tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::m <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                           ::m2;
                    tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                    ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                          ::m + 1) {
                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                  ::k = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::k + 1;
                  if (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::useac == '\0') {
                    *(undefined8 *)
                     (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                       ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                             ::k * 8) =
                         *(undefined8 *)
                          (&_conc + *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                              ::ipel +
                                            tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                            ::m * 4) * 8);
                  }
                  else {
                    *(double *)
                     (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                       ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                             ::k * 8) =
                         param_11[*(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                            ::ipel +
                                          tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                          ::m * 4) - *param_3];
                  }
                  _yy = _yy * *(double *)
                               (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                 ::x + tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                       ::k * 8);
                  *(undefined4 *)
                   (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::ippw +
                   tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                   ::k * 4) = *(undefined4 *)
                               (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                 ::ipow +
                               tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                               ::m * 4);
                }
                _vfct = 1.0;
                if ((tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::k == 2) && ((DAT_01c39a24 < 0 || (DAT_01c39a28 < 0)))) {
                  if (0 < DAT_01c39a24) {
                    fVar2 = (float10)power(DAT_01c39d98 - DAT_01c39da0,DAT_01c39a24);
                    _vfct = (double)fVar2;
                  }
                  if (0 < DAT_01c39a28) {
                    fVar2 = (float10)power(DAT_01c39da0 - DAT_01c39d98,DAT_01c39a28);
                    _vfct = (double)fVar2;
                  }
                }
                else {
                  for (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                       ::m = 1; tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                ::m <= tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                       ::k;
                      tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                            ::m + 1) {
                    if (1 < *(int *)(&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                      ::ippw +
                                    tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                    ::m * 4)) {
                      fVar2 = (float10)power(_v0 / (double)
                                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::k +
                                             *(double *)
                                              (&tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                ::x + 
                                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::m * 8),
                                             *(int *)(&
                                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::ippw + 
                                                  tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                                                  ::m * 4) + -1);
                      _vfct = (double)((float10)_vfct * fVar2);
                    }
                  }
                }
                _vv = _vv * _yy * _vfct;
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m1 = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                       ::m2 + 1;
                tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                ::m = tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                      ::m2 + 2;
              } while (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                       ::m1 == tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                               ::ipol);
            } while (tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                     ::m1 < tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                            ::ipol);
            *param_5 = *param_5 +
                       *(double *)
                        (&DAT_00798be8 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::n * 0x18) * _vv;
            *param_4 = *param_4 +
                       *(double *)
                        (&DAT_00798bf0 +
                        tmagfu_0(int,int*,int*,double*,double*,double*,double*,double*,double*,double*,double*)
                        ::n * 0x18) * _vv;
          }
        }
      }
    }
    if ((__mat_min <= *param_5) || (*param_5 <= -__mat_min)) {
      if (*param_5 < 0.0) {
        *param_10 = 1.0 / (double)*(int *)(&DAT_00530bb8 + *param_2 * 0x28);
        *param_5 = *param_5 * *param_10;
      }
      else {
        *param_10 = 1.0;
      }
      if (*param_4 < 0.0) {
        *param_4 = *param_4 / (double)*(int *)(&DAT_00530bb8 + *param_2 * 0x28);
      }
      _ta = __t / *param_5;
      *param_6 = _ta;
      _rmf = (double)*(int *)(&DAT_00530bb4 + *param_2 * 0x28) * 0.001;
      _dm = (1.0 / _rmf - 1.0) * 0.7318935837 + 0.4604444444;
      if (1.0 < _ta) {
        fVar2 = (float10)power(_ta,0xfffffffb);
        fVar3 = (float10)power(_ta,0xfffffff1);
        fVar4 = (float10)power(_ta,0xffffffe7);
        *param_7 = (double)(-(fVar4 / (float10)1500.0 +
                             (float10)(double)((float10)(double)(fVar2 / (float10)10.0) +
                                              fVar3 / (float10)315.0)) / (float10)_dm);
        fVar2 = (float10)power(_ta,0xfffffffa);
        fVar3 = (float10)power(_ta,0xfffffff0);
        fVar4 = (float10)power(_ta,0xffffffe6);
        *param_8 = (double)((fVar4 / (float10)60.0 +
                            (float10)(double)((float10)(double)(fVar2 / (float10)2.0) +
                                             fVar3 / (float10)21.0)) / (float10)_dm);
        fVar2 = (float10)power(_ta,0xfffffff9);
        fVar3 = (float10)power(_ta,0xffffffef);
        fVar4 = (float10)power(_ta,0xffffffe5);
        *param_9 = (double)(-(((float10)13.0 * fVar4) / (float10)30.0 +
                             (float10)(double)((float10)(double)((float10)3.0 * fVar2) +
                                              ((float10)16.0 * fVar3) / (float10)21.0)) /
                           (float10)_dm);
      }
      else {
        _p0 = 0.5642857143 / _rmf;
        _p1 = (1.0 / _rmf - 1.0) * 0.953722334;
        dVar1 = _p0 / _ta;
        fVar2 = (float10)power(_ta,3);
        fVar3 = (float10)power(_ta,9);
        fVar4 = (float10)power(_ta,0xf);
        *param_7 = (double)((float10)1 -
                           ((fVar4 / (float10)600.0 +
                            (float10)(double)((float10)(double)(fVar2 / (float10)6.0) +
                                             fVar3 / (float10)135.0)) * (float10)_p1 +
                           (float10)dVar1) / (float10)_dm);
        fVar2 = (float10)power(_ta,2);
        fVar3 = (float10)_p0;
        fVar4 = (float10)power(_ta,2);
        fVar5 = (float10)power(_ta,8);
        fVar6 = (float10)power(_ta,0xe);
        *param_8 = (double)(((float10)(double)(fVar3 / fVar2) -
                            (fVar6 / (float10)40.0 +
                            (float10)(double)((float10)(double)(fVar4 / (float10)2.0) +
                                             fVar5 / (float10)15.0)) * (float10)_p1) / (float10)_dm)
        ;
        dVar1 = _p0 + _p0;
        fVar3 = (float10)power(_ta,3);
        fVar4 = (float10)power(_ta,7);
        fVar2 = (float10)_ta;
        fVar5 = (float10)power(_ta,0xd);
        *param_9 = (double)(-((((float10)7.0 * fVar5) / (float10)20.0 +
                              (float10)(double)(((float10)8.0 * fVar4) / (float10)15.0 + fVar2)) *
                              (float10)_p1 + (float10)(double)((float10)dVar1 / fVar3)) /
                           (float10)_dm);
      }
    }
  }
  return 0;
}


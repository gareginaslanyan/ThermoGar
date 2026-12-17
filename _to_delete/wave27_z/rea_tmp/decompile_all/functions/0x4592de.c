// rea decompile_all
// name: polyfu
// address: 0x4592de
// body: available
// range: 0x4592de-0x459eac inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* polyfu */

undefined4 __cdecl
polyfu(int param_1,int param_2,int *param_3,double *param_4,int param_5,int param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  float10 fVar4;
  
  __i_polyfu = __i_polyfu + 1;
  *param_4 = 0.0;
  _vfct = 0.0;
  for (polyfu::m = 1; polyfu::m < 5; polyfu::m = polyfu::m + 1) {
    *(undefined8 *)(polyfu::m * 8 + param_5) = 0;
    *(undefined8 *)(&polyfu::vv1 + polyfu::m * 8) = 0;
    for (polyfu::m1 = 1; polyfu::m1 < 5; polyfu::m1 = polyfu::m1 + 1) {
      *(undefined8 *)((polyfu::m * 5 + polyfu::m1) * 8 + param_6) = 0;
    }
  }
  if (*param_3 < 2) {
    *param_4 = *(double *)(param_1 + 8);
    *(undefined8 *)(param_5 + 8) = 0x3ff0000000000000;
    return 0;
  }
  if ((*param_3 == 2) && ((*(int *)(param_2 + 4) < 0 || (*(int *)(param_2 + 8) < 0)))) {
    polyfu::m2 = 2;
    _v0 = 1.0;
    if (*(int *)(param_2 + 4) < 0) {
      polyfu::m2 = 1;
      _v0 = -1.0;
    }
    polyfu::m1 = 3 - polyfu::m2;
    polyfu::ipw = *(int *)(polyfu::m1 * 4 + param_2);
    _yy = *(double *)(param_1 + 8) * *(double *)(param_1 + 0x10);
    DAT_0198aaf8 = *(double *)(param_1 + 0x10);
    DAT_0198ab00 = *(double *)(param_1 + 8);
    if (polyfu::ipw == 0) {
      *param_4 = _yy * _vfct;
      *(double *)(param_5 + 8) = DAT_0198aac8 * _yy + DAT_0198aaf8 * _vfct;
      *(double *)(param_5 + 0x10) = DAT_0198aad0 * _yy + DAT_0198ab00 * _vfct;
      return 0;
    }
    _vv = *(double *)(polyfu::m1 * 8 + param_1) - *(double *)(polyfu::m2 * 8 + param_1);
    fVar4 = (float10)power(_vv,polyfu::ipw);
    _vfct = (double)fVar4;
    DAT_0198aac8 = (double)polyfu::ipw * _v0;
    if (1 < polyfu::ipw) {
      fVar4 = (float10)power(_vv,polyfu::ipw + -1);
      DAT_0198aac8 = (double)((float10)DAT_0198aac8 * fVar4);
    }
    DAT_0198aad0 = -DAT_0198aac8;
    _vv2 = (double)(polyfu::ipw + -1) * (double)polyfu::ipw;
    if (2 < polyfu::ipw) {
      fVar4 = (float10)power(_vv,polyfu::ipw + -2);
      _vv2 = (double)((float10)_vv2 * fVar4);
    }
    *param_4 = _yy * _vfct;
    *(double *)(param_5 + 8) = DAT_0198aac8 * _yy + DAT_0198aaf8 * _vfct;
    *(double *)(param_5 + 0x10) = DAT_0198aad0 * _yy + DAT_0198ab00 * _vfct;
    *(double *)(param_6 + 0x30) =
         _yy * _vv2 + DAT_0198aaf8 * DAT_0198aac8 + DAT_0198aaf8 * DAT_0198aac8;
    *(double *)(param_6 + 0x38) =
         (DAT_0198ab00 * DAT_0198aac8 + DAT_0198aaf8 * DAT_0198aad0 + _vfct) - _yy * _vv2;
    *(double *)(param_6 + 0x58) =
         (DAT_0198aaf8 * DAT_0198aad0 + DAT_0198ab00 * DAT_0198aac8 + _vfct) - _yy * _vv2;
    *(double *)(param_6 + 0x60) =
         _yy * _vv2 + DAT_0198ab00 * DAT_0198aad0 + DAT_0198ab00 * DAT_0198aad0;
    return 0;
  }
  _v0 = 1.0;
  _yy = 1.0;
  _vfct = 1.0;
  for (polyfu::m = 1; polyfu::m <= *param_3; polyfu::m = polyfu::m + 1) {
    _v0 = _v0 - *(double *)(polyfu::m * 8 + param_1);
    *(undefined8 *)(&polyfu::yy1 + polyfu::m * 8) = 0x3ff0000000000000;
    *(undefined8 *)(&polyfu::vvec + polyfu::m * 8) = 0x3ff0000000000000;
  }
  for (polyfu::m = 1; polyfu::m <= *param_3; polyfu::m = polyfu::m + 1) {
    _yy = _yy * *(double *)(polyfu::m * 8 + param_1);
    *(double *)(&polyfu::v + polyfu::m * 8) =
         *(double *)(polyfu::m * 8 + param_1) + _v0 / (double)*param_3;
    for (polyfu::m1 = 1; polyfu::m1 <= *param_3; polyfu::m1 = polyfu::m1 + 1) {
      if (polyfu::m != polyfu::m1) {
        *(double *)(&polyfu::yy1 + polyfu::m * 8) =
             *(double *)(&polyfu::yy1 + polyfu::m * 8) * *(double *)(polyfu::m1 * 8 + param_1);
      }
      *(undefined8 *)(&polyfu::vmat + (polyfu::m * 5 + polyfu::m1) * 8) = 0x3ff0000000000000;
    }
  }
  for (polyfu::m = 1; polyfu::m <= *param_3; polyfu::m = polyfu::m + 1) {
    iVar1 = *(int *)(polyfu::m * 4 + param_2);
    polyfu::ipw = iVar1 + -1;
    if (polyfu::ipw < 1) {
      for (polyfu::m1 = 1; polyfu::m1 <= *param_3; polyfu::m1 = polyfu::m1 + 1) {
        *(undefined8 *)(&polyfu::vmat + (polyfu::m * 5 + polyfu::m1) * 8) = 0;
        *(undefined8 *)(&polyfu::vmat + (polyfu::m1 * 5 + polyfu::m) * 8) = 0;
      }
      *(undefined8 *)(&polyfu::vvec + polyfu::m * 8) = 0;
    }
    else {
      if (polyfu::ipw == 1) {
        *(undefined8 *)(&polyfu::vmat + polyfu::m * 0x30) = 0;
      }
      else {
        if (polyfu::ipw < 3) {
          *(double *)(&polyfu::vmat + polyfu::m * 0x30) =
               *(double *)(&polyfu::vmat + polyfu::m * 0x30) +
               *(double *)(&polyfu::vmat + polyfu::m * 0x30);
        }
        else {
          iVar3 = polyfu::m * 0x30;
          iVar2 = polyfu::m * 0x30;
          fVar4 = (float10)power(*(undefined8 *)(&polyfu::v + polyfu::m * 8),iVar1 + -3);
          *(double *)(&polyfu::vmat + iVar3) =
               (double)((float10)polyfu::ipw *
                       (float10)(polyfu::ipw + -1) *
                       fVar4 * (float10)*(double *)(&polyfu::vmat + iVar2));
        }
        fVar4 = (float10)power(*(undefined8 *)(&polyfu::v + polyfu::m * 8),polyfu::ipw + -1);
        _vv = (double)((float10)polyfu::ipw * fVar4);
        *(double *)(&polyfu::vvec + polyfu::m * 8) =
             *(double *)(&polyfu::vvec + polyfu::m * 8) * _vv;
        for (polyfu::m1 = 1; polyfu::m1 <= *param_3; polyfu::m1 = polyfu::m1 + 1) {
          if (polyfu::m1 != polyfu::m) {
            *(double *)(&polyfu::vmat + (polyfu::m1 * 5 + polyfu::m) * 8) =
                 *(double *)(&polyfu::vmat + (polyfu::m1 * 5 + polyfu::m) * 8) * _vv;
            *(double *)(&polyfu::vmat + (polyfu::m * 5 + polyfu::m1) * 8) =
                 *(double *)(&polyfu::vmat + (polyfu::m * 5 + polyfu::m1) * 8) * _vv;
          }
        }
      }
      fVar4 = (float10)power(*(undefined8 *)(&polyfu::v + polyfu::m * 8),polyfu::ipw);
      _vv = (double)fVar4;
      _vfct = _vfct * _vv;
      for (polyfu::m1 = 1; polyfu::m1 <= *param_3; polyfu::m1 = polyfu::m1 + 1) {
        if (polyfu::m1 != polyfu::m) {
          *(double *)(&polyfu::vvec + polyfu::m1 * 8) =
               *(double *)(&polyfu::vvec + polyfu::m1 * 8) * _vv;
          for (polyfu::m2 = 1; polyfu::m2 <= *param_3; polyfu::m2 = polyfu::m2 + 1) {
            if (polyfu::m2 != polyfu::m) {
              *(double *)(&polyfu::vmat + (polyfu::m1 * 5 + polyfu::m2) * 8) =
                   *(double *)(&polyfu::vmat + (polyfu::m1 * 5 + polyfu::m2) * 8) * _vv;
            }
          }
        }
      }
    }
  }
  if (0.0 <= _yy) {
    if (_yy <= 5e-19) goto LAB_00459be3;
  }
  else if (-5e-19 <= _yy) goto LAB_00459be3;
  if (0.0 <= _vfct) {
    if (_vfct <= 5e-19) goto LAB_00459be3;
  }
  else if (-5e-19 <= _vfct) goto LAB_00459be3;
  *param_4 = _yy * _vfct;
LAB_00459be3:
  if (_i_pol != 0) {
    for (polyfu::m1 = 1; polyfu::m1 <= *param_3; polyfu::m1 = polyfu::m1 + 1) {
      *(undefined8 *)(&polyfu::vv1 + polyfu::m1 * 8) =
           *(undefined8 *)(&polyfu::vvec + polyfu::m1 * 8);
      for (polyfu::m2 = 1; polyfu::m2 <= *param_3; polyfu::m2 = polyfu::m2 + 1) {
        *(double *)(&polyfu::vv1 + polyfu::m1 * 8) =
             *(double *)(&polyfu::vv1 + polyfu::m1 * 8) -
             *(double *)(&polyfu::vvec + polyfu::m2 * 8) / (double)*param_3;
      }
    }
    for (polyfu::m1 = 1; polyfu::m1 <= *param_3; polyfu::m1 = polyfu::m1 + 1) {
      *(double *)(polyfu::m1 * 8 + param_5) =
           *(double *)(&polyfu::vv1 + polyfu::m1 * 8) * _yy +
           *(double *)(&polyfu::yy1 + polyfu::m1 * 8) * _vfct;
      for (polyfu::m2 = 1; polyfu::m2 <= *param_3; polyfu::m2 = polyfu::m2 + 1) {
        _yy2 = 1.0;
        if (polyfu::m1 == polyfu::m2) {
          _yy2 = 0.0;
        }
        _vv2 = 0.0;
        for (polyfu::m3 = 1; polyfu::m3 <= *param_3; polyfu::m3 = polyfu::m3 + 1) {
          if ((polyfu::m3 != polyfu::m1) && (polyfu::m3 != polyfu::m2)) {
            _yy2 = _yy2 * *(double *)(polyfu::m3 * 8 + param_1);
          }
          _fact1 = -1.0 / (double)*param_3;
          if (polyfu::m3 == polyfu::m1) {
            _fact1 = _fact1 + 1.0;
          }
          for (polyfu::m4 = 1; polyfu::m4 <= *param_3; polyfu::m4 = polyfu::m4 + 1) {
            _fact2 = -1.0 / (double)*param_3;
            if (polyfu::m4 == polyfu::m2) {
              _fact2 = _fact2 + 1.0;
            }
            _vv2 = _vv2 + *(double *)(&polyfu::vmat + (polyfu::m3 * 5 + polyfu::m4) * 8) * _fact1 *
                          _fact2;
          }
        }
        *(double *)((polyfu::m1 * 5 + polyfu::m2) * 8 + param_6) =
             *(double *)(&polyfu::vv1 + polyfu::m2 * 8) * *(double *)(&polyfu::yy1 + polyfu::m1 * 8)
             + *(double *)(&polyfu::vv1 + polyfu::m1 * 8) *
               *(double *)(&polyfu::yy1 + polyfu::m2 * 8) + _yy * _vv2 + _yy2 * _vfct;
      }
    }
  }
  return 0;
}


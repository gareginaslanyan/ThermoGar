// rea decompile_all
// name: hsval
// address: 0x44d0ee
// body: available
// range: 0x44d0ee-0x44ee25 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* hsval */

undefined4 __cdecl hsval(int param_1)

{
  int iVar1;
  float10 fVar2;
  double local_1c;
  
  cpu_time(&hsval::time_begin);
  hsval::ncm_s = 0x1d;
  hsval::ndm_s = 0x1e;
  hsval::nfdt = param_1 + 2;
  if (param_1 == 1) {
    _rt = __t * 8.31451;
  }
  if (param_1 == 2) {
    _rt = 0.0;
  }
  if (param_1 == 3) {
    _rt = -8.31451;
  }
  for (hsval::i = 1; hsval::i <= _npha; hsval::i = hsval::i + 1) {
    *(undefined8 *)(&hsval::dhidt + hsval::i * 8) = 0;
    *(undefined8 *)(&_si + hsval::i * 8) = 0;
    *(undefined8 *)(&_hi + hsval::i * 8) = 0;
  }
  __h = 0.0;
  __s = 0.0;
  __dhdt = 0.0;
  hsval::isp = 0;
  for (hsval::i = 1; hsval::i <= hsval::ncm_s; hsval::i = hsval::i + 1) {
    *(undefined4 *)(&hsval::jzce + hsval::i * 4) = 0;
  }
  for (hsval::i = 1; hsval::i < 6; hsval::i = hsval::i + 1) {
    *(undefined8 *)(&hsval::x + hsval::i * 8) = 0;
  }
  if (*(int *)(&DAT_00530bbc + *(int *)(&_jpha + hsval::i * 4) * 0x28) != 0) {
    for (hsval::i = 0; hsval::i <= hsval::ncm_s; hsval::i = hsval::i + 1) {
      for (hsval::j = 0; hsval::j < 0x5b; hsval::j = hsval::j + 1) {
        (&hsval::xdoy)[hsval::i * 0x5b + hsval::j] = 0;
      }
    }
  }
  phconc();
  if ((((_npha == 1) && (*(int *)(&DAT_00530ba4 + DAT_00540ea4 * 0x28) == 1)) &&
      (*(int *)(&DAT_0053ee64 + *(int *)(&DAT_00530ba8 + DAT_00540ea4 * 0x28) * 0x1c) == 1)) &&
     (_itcf == 0)) {
    hsval::ifmg = *(int *)(&DAT_00530bb4 + *(int *)(&_jpha + hsval::i * 4) * 0x28);
    if (0 < hsval::ifmg) {
      tmagfu(&_jpha + hsval::i * 4,&hsval::isp,&hsval::b0,&hsval::tc,&hsval::tao,&hsval::gtao,
             &hsval::dgdtao,&hsval::d2gtao,&hsval::af);
    }
    if ((_tc < __mat_min) && (-__mat_min < _tc)) {
      hsval::ifmg = 0;
    }
    hsval::l = *(int *)(&DAT_0053ee68 + *(int *)(&DAT_00530ba8 + DAT_00540ea4 * 0x28) * 0x1c);
    for (hsval::n = 1; hsval::n <= _nt; hsval::n = hsval::n + 1) {
      __h = __h + *(double *)(&_coeff + (hsval::l * 7 + hsval::n) * 8) *
                  *(double *)(&_tmat + (param_1 * 0xf + hsval::n) * 8);
      if (param_1 == 2) {
        __s = __s - *(double *)(&_coeff + (hsval::l * 7 + hsval::n) * 8) *
                    *(double *)(hsval::n * 8 + 0xb2ac08);
        __dhdt = __dhdt + *(double *)(&_coeff + (hsval::l * 7 + hsval::n) * 8) *
                          *(double *)(hsval::n * 8 + 0xb2ac80);
      }
    }
    refsp(&hsval::gr,&_jpha,&hsval::l);
    __h = __h + *(double *)(&hsval::gr + param_1 * 8);
    __s = __s - _DAT_01981a38;
    __dhdt = __dhdt + *(double *)(&hsval::gr + hsval::nfdt * 8);
    DAT_00899828 = __h;
    DAT_00b2a9a8 = __s;
    DAT_0197fce8 = __h;
    DAT_01981bd8 = __dhdt;
  }
  else {
    for (hsval::i = 1; hsval::i <= _npha; hsval::i = hsval::i + 1) {
      hsval::isp2 = 0;
      hsval::k1 = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + hsval::i * 4) * 0x28);
      hsval::k2 = hsval::k1 + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + hsval::i * 4) * 0x28) + -1;
      hsval::ifmg = *(int *)(&DAT_00530bb4 + *(int *)(&_jpha + hsval::i * 4) * 0x28);
      if (hsval::ifmg != 0) {
        tmagfu(&_jpha + hsval::i * 4,&hsval::isp,&hsval::b0,&hsval::tc,&hsval::tao,&hsval::gtao,
               &hsval::dgdtao,&hsval::d2gtao,&hsval::af);
        if ((__mat_min <= _tc) || (_tc <= -__mat_min)) {
          if (0.0 <= _b0) {
            local_1c = _b0 + 1.0;
          }
          else {
            local_1c = 1.0 - _b0;
          }
          _b1 = local_1c;
          fVar2 = (float10)log();
          _rlnb = (double)(fVar2 * (float10)8.31451);
          _rdvb = 8.31451 / _b1;
          _gdgt = _dgdtao * _tao + _gtao;
          _fm = _rlnb * _gtao * __t;
          _DAT_019819f8 = -_rlnb * _dgdtao * _tao * __t;
          _DAT_01981a00 = _rlnb * _gdgt;
          _DAT_01981a08 = (_d2gtao * _tao + _dgdtao + _dgdtao) * -_rlnb * _tao;
          _DAT_01981a10 = -_DAT_01981a08 / __t;
          _DAT_01981b90 = _tao * _tao * -_rlnb * _dgdtao;
          _DAT_01981b98 = _rdvb * _gtao * __t;
          _d1 = _tao;
          _DAT_01981ba8 = _tao * _tao * (_d2gtao * _tao + _dgdtao) * _rlnb;
          _DAT_01981bb0 = -_rdvb * _dgdtao * _tao * __t;
          _DAT_01981bc0 = -_DAT_01981a10 * _tao;
          _DAT_01981bc8 = _rdvb * _gdgt;
          *(double *)(&_hi + hsval::i * 8) = _DAT_019819f8;
          *(double *)(&_si + hsval::i * 8) = -_DAT_01981a00;
          *(double *)(&hsval::dhidt + hsval::i * 8) = _DAT_01981a08;
          if (*(int *)(&_jpha + hsval::i * 4) == 1) {
            *(double *)(&_si + hsval::i * 8) = *(double *)(&_si + hsval::i * 8) - __pln * 8.31451;
          }
        }
        else {
          hsval::ifmg = 0;
        }
      }
      for (hsval::k = hsval::k1; hsval::k <= hsval::k2; hsval::k = hsval::k + 1) {
        hsval::ip1 = *(int *)(&DAT_0053ee70 + hsval::k * 0x1c);
        hsval::ip2 = hsval::ip1 + *(int *)(&DAT_0053ee6c + hsval::k * 0x1c) + -1;
        if (hsval::ip1 <= hsval::ip2) {
          for (hsval::n = hsval::ip1; hsval::n <= hsval::ip2; hsval::n = hsval::n + 1) {
            hsval::ipol = 0;
            for (hsval::m = 1; hsval::m < 8; hsval::m = hsval::m + 2) {
              if (*(int *)(&_istch + (hsval::n * 0x1f + hsval::m) * 4) != 0) {
                hsval::ipol = hsval::ipol + 1;
                *(undefined4 *)(&hsval::ipow + hsval::ipol * 4) =
                     *(undefined4 *)(&DAT_00ffe6c4 + (hsval::n * 0x1f + hsval::m) * 4);
                *(int *)(&hsval::ipel + hsval::ipol * 4) =
                     hsval::isp + *(int *)(&_istch + (hsval::n * 0x1f + hsval::m) * 4);
                if (*(int *)(&_izuc + *(int *)(&hsval::ipel + hsval::ipol * 4) * 4) == 0)
                goto LAB_0044dc68;
                *(undefined8 *)(&hsval::x + hsval::ipol * 8) =
                     *(undefined8 *)(&_conc + *(int *)(&hsval::ipel + hsval::ipol * 4) * 8);
              }
            }
            polyfu(&hsval::x,&hsval::ipow,&hsval::ipol,&hsval::fu,&hsval::dfdy,&hsval::d2fdy2);
            _hh = 0.0;
            _ss = 0.0;
            _ht = 0.0;
            for (hsval::m = 1; hsval::m <= _nt; hsval::m = hsval::m + 1) {
              _hh = _hh + *(double *)(&_coeff + (hsval::n * 7 + hsval::m) * 8) *
                          *(double *)(&_tmat + (param_1 * 0xf + hsval::m) * 8);
              if (param_1 == 2) {
                _ss = _ss - *(double *)(&_coeff + (hsval::n * 7 + hsval::m) * 8) *
                            *(double *)(hsval::m * 8 + 0xb2ac08);
                _ht = _ht + *(double *)(&_coeff + (hsval::n * 7 + hsval::m) * 8) *
                            *(double *)(hsval::m * 8 + 0xb2ac80);
              }
            }
            *(double *)(&_hi + hsval::i * 8) = *(double *)(&_hi + hsval::i * 8) + _fu * _hh;
            *(double *)(&_si + hsval::i * 8) = *(double *)(&_si + hsval::i * 8) + _fu * _ss;
            *(double *)(&hsval::dhidt + hsval::i * 8) =
                 *(double *)(&hsval::dhidt + hsval::i * 8) + _fu * _ht;
            for (hsval::m1 = 1; hsval::m1 <= hsval::ipol; hsval::m1 = hsval::m1 + 1) {
              if (0 < hsval::ifmg) {
                _hh = _hh + (_DAT_01981bb0 * *(double *)(&DAT_00798bf0 + hsval::n * 0x18) +
                            _DAT_01981ba8 * *(double *)(&DAT_00798be8 + hsval::n * 0x18)) * _af;
              }
              *(double *)(&hsval::dhidy + *(int *)(&hsval::ipel + hsval::m1 * 4) * 8) =
                   *(double *)(&hsval::dhidy + *(int *)(&hsval::ipel + hsval::m1 * 4) * 8) +
                   *(double *)(&hsval::dfdy + hsval::m1 * 8) * _hh;
            }
LAB_0044dc68:
          }
        }
        hsval::l = *(int *)(&DAT_0053ee68 + hsval::k * 0x1c);
        hsval::l2 = hsval::l + *(int *)(&DAT_0053ee64 + hsval::k * 0x1c) + -1;
        hsval::l1 = hsval::l;
        for (; hsval::l <= hsval::l2; hsval::l = hsval::l + 1) {
          hsval::isp = hsval::isp + 1;
          hsval::isp2 = hsval::isp2 + 1;
          *(int *)(&hsval::izus + hsval::isp2 * 4) = hsval::isp;
          if (*(int *)(&_izuc + hsval::isp * 4) != 0) {
            _hh = 0.0;
            _ss = 0.0;
            _ht = 0.0;
            if ((hsval::l1 != hsval::l2) && (__conc_cutoff <= *(double *)(&_conc + hsval::isp * 8)))
            {
              fVar2 = (float10)log();
              _ss = (double)((float10)_ss - fVar2 * (float10)8.31451);
            }
            if (_itcf == 0) {
              for (hsval::it = 1; hsval::it <= _nt; hsval::it = hsval::it + 1) {
                _hh = _hh + *(double *)(&_coeff + (hsval::l * 7 + hsval::it) * 8) *
                            *(double *)(&_tmat + (param_1 * 0xf + hsval::it) * 8);
                if (param_1 == 2) {
                  _ss = _ss - *(double *)(&_coeff + (hsval::l * 7 + hsval::it) * 8) *
                              *(double *)(hsval::it * 8 + 0xb2ac08);
                  _ht = _ht + *(double *)(&_coeff + (hsval::l * 7 + hsval::it) * 8) *
                              *(double *)(hsval::it * 8 + 0xb2ac80);
                }
              }
              refsp(&hsval::gr,&_jpha + hsval::i * 4,&hsval::l);
              _hh = _hh + _DAT_01981a30;
              _ss = _ss - _DAT_01981a38;
              _ht = _ht + _DAT_01981a40;
            }
            _hh = _hh * *(double *)(&_asubl + hsval::k * 8);
            _ss = _ss * *(double *)(&_asubl + hsval::k * 8);
            _ht = _ht * *(double *)(&_asubl + hsval::k * 8);
            *(double *)(&hsval::dhidy + hsval::isp * 8) =
                 *(double *)(&_asubl + hsval::k * 8) * _rt +
                 *(double *)(&hsval::dhidy + hsval::isp * 8) + _hh;
            if (0 < hsval::ifmg) {
              *(double *)(&hsval::dhidy + hsval::isp * 8) =
                   *(double *)(&hsval::dhidy + hsval::isp * 8) +
                   (_DAT_01981bb0 * *(double *)(&DAT_00798bf0 + hsval::l * 0x18) +
                   _DAT_01981ba8 * *(double *)(&DAT_00798be8 + hsval::l * 0x18)) * _af;
            }
            *(double *)(&_si + hsval::i * 8) =
                 *(double *)(&_si + hsval::i * 8) + *(double *)(&_conc + hsval::isp * 8) * _ss;
            *(double *)(&_hi + hsval::i * 8) =
                 *(double *)(&_hi + hsval::i * 8) + *(double *)(&_conc + hsval::isp * 8) * _hh;
            *(double *)(&hsval::dhidt + hsval::i * 8) =
                 *(double *)(&hsval::dhidt + hsval::i * 8) +
                 *(double *)(&_conc + hsval::isp * 8) * _ht;
            if (*(int *)(&DAT_00530bbc + *(int *)(&_jpha + hsval::i * 4) * 0x28) != 0) {
              for (hsval::j = 1; hsval::j <= _ncomp; hsval::j = hsval::j + 1) {
                if (*(int *)(&_istch + (hsval::l * 0x1f + *(int *)(&_jcomp + hsval::j * 4)) * 4) !=
                    0) {
                  _add = *(double *)(&_asubl + hsval::k * 8) *
                         (double)*(int *)(&_istch +
                                         (hsval::l * 0x1f + *(int *)(&_jcomp + hsval::j * 4)) * 4);
                  (&hsval::xdoy)[*(int *)(&_jcomp + hsval::j * 4) * 0x5b + hsval::isp2] = _add;
                  (&hsval::xdoy)[hsval::isp2] =
                       *(undefined8 *)(&_cmat + (hsval::j * 0x20 + hsval::i) * 8);
                  (&hsval::xdoy)[*(int *)(&_jcomp + hsval::j * 4) * 0x5b] =
                       (double)(&hsval::xdoy)[*(int *)(&_jcomp + hsval::j * 4) * 0x5b] +
                       *(double *)(&_conc + hsval::isp * 8) * _add;
                  *(undefined4 *)(&hsval::jzce + hsval::isp2 * 4) =
                       *(undefined4 *)(&_jcomp + hsval::j * 4);
                }
              }
            }
          }
        }
      }
      hsval::ip1 = *(int *)(&DAT_00530bb0 + *(int *)(&_jpha + hsval::i * 4) * 0x28);
      iVar1 = hsval::ip1 + *(int *)(&DAT_00530bac + *(int *)(&_jpha + hsval::i * 4) * 0x28);
      if (_itcf != 0) {
        hsval::ip2 = hsval::ip1 + *(int *)(&DAT_01524764 + *(int *)(&_jpha + hsval::i * 4) * 0xc) +
                     -1;
        hsval::nh = *(int *)(&DAT_01524768 + *(int *)(&_jpha + hsval::i * 4) * 0xc);
        for (hsval::n = hsval::ip1; hsval::n <= hsval::ip2; hsval::n = hsval::n + 1) {
          hsval::ipol = 0;
          for (hsval::m = 2; hsval::m <= hsval::ndm_s; hsval::m = hsval::m + 1) {
            if (*(int *)(&_istch + (hsval::n * 0x1f + hsval::m) * 4) != 0) {
              hsval::ipol = hsval::ipol + 1;
              *(undefined4 *)(&hsval::ipel + hsval::ipol * 4) =
                   *(undefined4 *)
                    (&hsval::izus + *(int *)(&_istch + (hsval::n * 0x1f + hsval::m) * 4) * 4);
              if (*(int *)(&_izuc + *(int *)(&hsval::ipel + hsval::ipol * 4) * 4) == 0)
              goto LAB_0044e71c;
            }
          }
          _vv = 1.0;
          for (hsval::m = 1; hsval::m <= hsval::ipol; hsval::m = hsval::m + 1) {
            *(undefined8 *)(&hsval::x + hsval::m * 8) =
                 *(undefined8 *)(&_conc + *(int *)(&hsval::ipel + hsval::m * 4) * 8);
            *(undefined8 *)(&hsval::vv1 + hsval::m * 8) = 0x3ff0000000000000;
          }
          for (hsval::m1 = 1; hsval::m1 <= hsval::ipol; hsval::m1 = hsval::m1 + 1) {
            _vv = _vv * *(double *)(&hsval::x + hsval::m1 * 8);
            for (hsval::m3 = 1; hsval::m3 <= hsval::ipol; hsval::m3 = hsval::m3 + 1) {
              if (hsval::m1 != hsval::m3) {
                *(double *)(&hsval::vv1 + hsval::m3 * 8) =
                     *(double *)(&hsval::vv1 + hsval::m3 * 8) *
                     *(double *)(&hsval::x + hsval::m1 * 8);
              }
            }
          }
          hsval::m1 = hsval::nh;
          hsval::m2 = hsval::nh + *(int *)(&DAT_00ffe6c4 + hsval::n * 0x7c) + -1;
          if (__t < *(double *)(&_phasta + hsval::nh * 0x80)) {
            hsval::m2 = hsval::nh;
            warnga(2,&_t,&_phasta + hsval::nh * 0x80,&_istch + (hsval::n * 0x1f + hsval::j) * 4,
                   &_jpha + hsval::i * 4);
          }
          else if (__tmax < __t) {
            hsval::m1 = hsval::m2;
            warnga(2,&_t,&_phasta + hsval::m2 * 0x80,&_istch + (hsval::n * 0x1f + hsval::j) * 4,
                   &_jpha + hsval::i * 4);
          }
          _hh = 0.0;
          _ss = 0.0;
          _ht = 0.0;
          hsval::m = hsval::m1;
          while( true ) {
            if (hsval::m2 < hsval::m) goto LAB_0044e5f9;
            if ((hsval::m == hsval::m2) || (__t <= (double)(&DAT_008999a0)[hsval::m * 0x10])) break;
            hsval::m = hsval::m + 1;
          }
          for (hsval::m3 = 1; hsval::m3 <= _ntu; hsval::m3 = hsval::m3 + 1) {
            _hh = _hh + *(double *)(&_phasta + (hsval::m * 0x10 + hsval::m3) * 8) *
                        *(double *)(&_tmat + (param_1 * 0xf + hsval::m3) * 8);
            if (param_1 == 2) {
              _ss = _ss - *(double *)(&_phasta + (hsval::m * 0x10 + hsval::m3) * 8) *
                          *(double *)(hsval::m3 * 8 + 0xb2ac08);
              _ht = _ht + *(double *)(&_phasta + (hsval::m * 0x10 + hsval::m3) * 8) *
                          *(double *)(hsval::m3 * 8 + 0xb2ac80);
            }
          }
LAB_0044e5f9:
          *(double *)(&_hi + hsval::i * 8) = *(double *)(&_hi + hsval::i * 8) + _vv * _hh;
          *(double *)(&_si + hsval::i * 8) = *(double *)(&_si + hsval::i * 8) + _vv * _ss;
          *(double *)(&hsval::dhidt + hsval::i * 8) =
               *(double *)(&hsval::dhidt + hsval::i * 8) + _vv * _ht;
          if (0 < hsval::ifmg) {
            _hh = _hh + (_DAT_01981bb0 * *(double *)(&DAT_00798bf0 + hsval::n * 0x18) +
                        _DAT_01981ba8 * *(double *)(&DAT_00798be8 + hsval::n * 0x18)) * _af;
          }
          for (hsval::m1 = 1; hsval::m1 <= hsval::ipol; hsval::m1 = hsval::m1 + 1) {
            *(double *)(&hsval::dhidy + *(int *)(&hsval::ipel + hsval::m1 * 4) * 8) =
                 *(double *)(&hsval::dhidy + *(int *)(&hsval::ipel + hsval::m1 * 4) * 8) +
                 *(double *)(&hsval::vv1 + hsval::m1 * 8) * _hh;
          }
LAB_0044e71c:
          hsval::nh = hsval::nh + *(int *)(&DAT_00ffe6c4 + hsval::n * 0x7c);
        }
        hsval::ip1 = hsval::ip2 + 1;
        iVar1 = *(int *)(&DAT_00530bb0 + *(int *)(&_jpha + hsval::i * 4) * 0x28) +
                *(int *)(&DAT_00530bac + *(int *)(&_jpha + hsval::i * 4) * 0x28);
      }
      hsval::ip2 = iVar1 + -1;
      if (hsval::ip1 <= hsval::ip2) {
        for (hsval::n = hsval::ip1; hsval::n <= hsval::ip2; hsval::n = hsval::n + 1) {
          hsval::ipol = 0;
          for (hsval::m = 1; hsval::m <= hsval::ncm_s; hsval::m = hsval::m + 2) {
            if (*(int *)(&_istch + (hsval::n * 0x1f + hsval::m) * 4) != 0) {
              hsval::ipol = hsval::ipol + 1;
              *(undefined4 *)(&hsval::ipow + hsval::ipol * 4) =
                   *(undefined4 *)(&DAT_00ffe6c4 + (hsval::n * 0x1f + hsval::m) * 4);
              *(undefined4 *)(&hsval::ipel + hsval::ipol * 4) =
                   *(undefined4 *)
                    (&hsval::izus + *(int *)(&_istch + (hsval::n * 0x1f + hsval::m) * 4) * 4);
              if (*(int *)(&_izuc + *(int *)(&hsval::ipel + hsval::ipol * 4) * 4) == 0)
              goto LAB_0044ecc3;
            }
          }
          _vv = 1.0;
          for (hsval::m3 = 1; hsval::m3 <= hsval::ipol; hsval::m3 = hsval::m3 + 1) {
            *(undefined8 *)(&hsval::vv1 + hsval::m3 * 8) = 0x3ff0000000000000;
          }
          hsval::m = 2;
          hsval::m1 = 1;
LAB_0044e8c9:
          do {
            if (*(int *)(&DAT_00b2ad88 + *(int *)(&hsval::ipel + hsval::m1 * 4) * 0x10) ==
                *(int *)(&DAT_00b2ad88 + *(int *)(&hsval::ipel + hsval::m * 4) * 0x10)) {
              hsval::m = hsval::m + 1;
              if (hsval::m <= hsval::ipol) goto LAB_0044e8c9;
            }
            do {
              hsval::m2 = hsval::m + -1;
              hsval::k = 0;
              for (hsval::m = hsval::m1; hsval::m <= hsval::m2; hsval::m = hsval::m + 1) {
                hsval::k = hsval::k + 1;
                *(undefined8 *)(&hsval::x + hsval::k * 8) =
                     *(undefined8 *)(&_conc + *(int *)(&hsval::ipel + hsval::m * 4) * 8);
                *(undefined4 *)(&hsval::ippw + hsval::k * 4) =
                     *(undefined4 *)(&hsval::ipow + hsval::m * 4);
              }
              polyfu(&hsval::x,&hsval::ippw,&hsval::k,&hsval::fu,&hsval::dfdy,&hsval::d2fdy2);
              _vv = _vv * _fu;
              for (hsval::m3 = 1; hsval::m3 <= hsval::ipol; hsval::m3 = hsval::m3 + 1) {
                if (*(int *)(&DAT_00b2ad88 + *(int *)(&hsval::ipel + hsval::m1 * 4) * 0x10) ==
                    *(int *)(&DAT_00b2ad88 + *(int *)(&hsval::ipel + hsval::m3 * 4) * 0x10)) {
                  *(double *)(&hsval::vv1 + hsval::m3 * 8) =
                       *(double *)(&hsval::vv1 + hsval::m3 * 8) *
                       *(double *)(&hsval::dfdy + (hsval::m3 - (hsval::m1 + -1)) * 8);
                }
                else {
                  *(double *)(&hsval::vv1 + hsval::m3 * 8) =
                       *(double *)(&hsval::vv1 + hsval::m3 * 8) * _fu;
                }
              }
              hsval::m1 = hsval::m2 + 1;
              hsval::m = hsval::m2 + 2;
            } while (hsval::m1 == hsval::ipol);
          } while (hsval::m1 < hsval::ipol);
          _hh = 0.0;
          _ss = 0.0;
          _ht = 0.0;
          for (hsval::m = 1; hsval::m <= _nt; hsval::m = hsval::m + 1) {
            _hh = _hh + *(double *)(&_coeff + (hsval::n * 7 + hsval::m) * 8) *
                        *(double *)(&_tmat + (param_1 * 0xf + hsval::m) * 8);
            if (param_1 == 2) {
              _ss = _ss - *(double *)(&_coeff + (hsval::n * 7 + hsval::m) * 8) *
                          *(double *)(hsval::m * 8 + 0xb2ac08);
              _ht = _ht + *(double *)(&_coeff + (hsval::n * 7 + hsval::m) * 8) *
                          *(double *)(hsval::m * 8 + 0xb2ac80);
            }
          }
          *(double *)(&_hi + hsval::i * 8) = *(double *)(&_hi + hsval::i * 8) + _vv * _hh;
          *(double *)(&_si + hsval::i * 8) = *(double *)(&_si + hsval::i * 8) + _vv * _ss;
          *(double *)(&hsval::dhidt + hsval::i * 8) =
               *(double *)(&hsval::dhidt + hsval::i * 8) + _vv * _ht;
          if (0 < hsval::ifmg) {
            _hh = _hh + (_DAT_01981bb0 * *(double *)(&DAT_00798bf0 + hsval::n * 0x18) +
                        _DAT_01981ba8 * *(double *)(&DAT_00798be8 + hsval::n * 0x18)) * _af;
          }
          for (hsval::m1 = 1; hsval::m1 <= hsval::ipol; hsval::m1 = hsval::m1 + 1) {
            *(double *)(&hsval::dhidy + *(int *)(&hsval::ipel + hsval::m1 * 4) * 8) =
                 *(double *)(&hsval::dhidy + *(int *)(&hsval::ipel + hsval::m1 * 4) * 8) +
                 *(double *)(&hsval::vv1 + hsval::m1 * 8) * _hh;
          }
LAB_0044ecc3:
        }
      }
      if (*(int *)(&DAT_00530bbc + *(int *)(&_jpha + hsval::i * 4) * 0x28) != 0) {
        hsdop(&hsval::dhidt,&hsval::dhidy,&hsval::i,&hsval::isp,&hsval::isp2,&hsval::izus,
              &hsval::jzce,&hsval::xdoy);
      }
      if ((_scheil_flag != '\0') && (*(double *)(&_aphas + hsval::i * 8) == 0.0)) {
        *(double *)(&_aphas + hsval::i * 8) = 1.0 / *(double *)(&DAT_01526d40 + hsval::i * 8);
      }
      __h = __h + *(double *)(&_hi + hsval::i * 8) * *(double *)(&_aphas + hsval::i * 8);
      __s = __s + *(double *)(&_si + hsval::i * 8) * *(double *)(&_aphas + hsval::i * 8);
      __dhdt = __dhdt + *(double *)(&hsval::dhidt + hsval::i * 8) *
                        *(double *)(&_aphas + hsval::i * 8);
    }
    cpu_time(&hsval::time_end);
    __delta_time_hsval = __delta_time_hsval + (_time_end - _time_begin);
  }
  return 0;
}


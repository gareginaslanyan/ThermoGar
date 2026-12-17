// rea decompile_all
// name: eqcalc
// address: 0x444ede
// body: available
// range: 0x444ede-0x44bcbe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x445fe3 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* eqcalc */

undefined4 __cdecl eqcalc(int *param_1,int param_2)

{
  double dVar1;
  float10 fVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  double local_24;
  undefined4 local_18;
  char local_11;
  int local_10;
  
  local_10 = 0;
  eqcalc::ndim1 = 0x15e;
  eqcalc::ndim2 = 0x15f;
  eqcalc::ndim3 = 0x15e;
  eqcalc::ndim4 = 0x15f;
  local_11 = '\0';
  phconc();
  eqcalc::ie = 0;
  _xa = __component_cutoff;
  for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
    eqcalc::itest1 = 0;
    *(undefined4 *)(&eqcalc::ie0 + eqcalc::j * 4) = 0;
    for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
      if (_xa < *(double *)(&_cmat + (eqcalc::j * 0x20 + eqcalc::i) * 8)) {
        eqcalc::itest1 = 1;
      }
    }
    if (eqcalc::itest1 == 0) {
      *(undefined4 *)(&eqcalc::ie0 + eqcalc::j * 4) = *(undefined4 *)(&_jcomp + eqcalc::j * 4);
    }
    else {
      eqcalc::ie = eqcalc::ie + 1;
    }
  }
  for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
    *(undefined8 *)(eqcalc::j * 0x100 + 0x1525038) = *(undefined8 *)(eqcalc::j * 8 + param_2);
  }
  eqcalc::idim = 1;
LAB_0044503a:
  _neq = 0;
  eqcalc::nsu = 0;
  _nsp = 0;
  for (eqcalc::i = 1; eqcalc::i < 0x1e; eqcalc::i = eqcalc::i + 1) {
    *(undefined4 *)(eqcalc::i * 4 + 0x186da78) = 0;
    *(undefined4 *)(eqcalc::i * 4 + 0x186daf0) = 0;
    *(undefined4 *)(&eqcalc::izun + eqcalc::i * 4) = 0;
  }
  for (eqcalc::i = 1; eqcalc::i < 0x20; eqcalc::i = eqcalc::i + 1) {
    *(undefined4 *)(&eqcalc::izue + eqcalc::i * 4) = 0;
    *(undefined4 *)(&DAT_01524440 + eqcalc::i * 4) = 0;
    *(undefined4 *)(eqcalc::i * 4 + 0x15244c0) = 0;
  }
  for (eqcalc::i = 1; eqcalc::i < 0x3a3; eqcalc::i = eqcalc::i + 1) {
    *(undefined4 *)(&_izuc + eqcalc::i * 4) = 0;
    for (eqcalc::j = 1; eqcalc::j < 4; eqcalc::j = eqcalc::j + 1) {
      *(undefined4 *)(&_ikl + (eqcalc::i * 4 + eqcalc::j) * 4) = 0;
    }
  }
  for (eqcalc::i = 1; eqcalc::i < 0x7d; eqcalc::i = eqcalc::i + 1) {
    *(undefined4 *)(&eqcalc::izul + eqcalc::i * 4) = 0;
  }
  for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
    eqcalc::itest2 = 0;
    eqcalc::k = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28);
    eqcalc::k2 = eqcalc::k + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) + -1;
    eqcalc::k1 = eqcalc::k;
    for (; eqcalc::k <= eqcalc::k2; eqcalc::k = eqcalc::k + 1) {
      eqcalc::itest3 = 0;
      eqcalc::nsu = eqcalc::nsu + 1;
      eqcalc::l = *(int *)(&DAT_0053ee68 + eqcalc::k * 0x1c);
      eqcalc::l2 = eqcalc::l + *(int *)(&DAT_0053ee64 + eqcalc::k * 0x1c) + -1;
      eqcalc::l1 = eqcalc::l;
      for (; eqcalc::l <= eqcalc::l2; eqcalc::l = eqcalc::l + 1) {
        eqcalc::itest1 = 1;
        _nsp = _nsp + 1;
        for (eqcalc::j = 1; eqcalc::j <= _nc_db; eqcalc::j = eqcalc::j + 1) {
          if (*(int *)(&_istch + (eqcalc::l * 0x1f + eqcalc::j) * 4) != 0) {
            eqcalc::itest4 = 0;
            for (eqcalc::jj = 1; eqcalc::jj <= _ncomp; eqcalc::jj = eqcalc::jj + 1) {
              if (*(int *)(&_jcomp + eqcalc::jj * 4) == eqcalc::j) {
                eqcalc::itest4 = eqcalc::jj;
              }
            }
            if (eqcalc::itest4 == 0) {
              eqcalc::itest1 = -1;
            }
            else if ((*(int *)(&eqcalc::ie0 + eqcalc::itest4 * 4) != 0) && (-1 < eqcalc::itest1)) {
              eqcalc::itest1 = 0;
            }
          }
        }
        *(undefined4 *)(_nsp * 0x10 + 0xb2ad84) = *(undefined4 *)(&_jpha + eqcalc::i * 4);
        *(int *)(&DAT_00b2ad88 + _nsp * 0x10) = eqcalc::k;
        *(int *)(_nsp * 0x10 + 0xb2ad8c) = eqcalc::l;
        if (((eqcalc::itest1 == 1) || (eqcalc::idim == 6)) && (-1 < eqcalc::itest1)) {
          if (*(int *)(&DAT_00ffe738 + eqcalc::l * 0x7c) != 0) {
            eqcalc::itest2 = 1;
          }
          _neq = _neq + 1;
          *(int *)(&_izuc + _nsp * 4) = _neq;
          eqcalc::itest3 = eqcalc::itest3 + 1;
          if (eqcalc::itest1 < 1) {
            *(double *)(&_conc + _nsp * 8) = __mat_min / 10.0;
          }
          else if (((eqcalc::idim == 1) && (*(double *)(&_conc + _nsp * 8) <= __mat_min)) &&
                  ((_nsc != 10 && (local_11 != '\0')))) {
            printf("Conc. of species %i set to zero. Phase %i comp %i\n",eqcalc::l,eqcalc::i,
                   eqcalc::j);
          }
        }
      }
      if ((eqcalc::itest3 == 0) && (_nsc != 10)) {
        fprintf(_fort11,"izup(2,NDM) = %i\n",DAT_01524538);
        if (local_11 != '\0') {
          printf("izup(2,NDM) = %i\n",DAT_01524538);
        }
        __error1 = 5;
        return 0;
      }
      if (eqcalc::itest3 < 2) {
        eqcalc::l2 = _nsp;
        eqcalc::l = (_nsp - *(int *)(&DAT_0053ee64 + eqcalc::k * 0x1c)) + 1;
        eqcalc::l1 = eqcalc::l;
        for (; eqcalc::l <= eqcalc::l2; eqcalc::l = eqcalc::l + 1) {
          if (*(int *)(&_izuc + eqcalc::l * 4) != 0) {
            *(undefined4 *)(&_izuc + eqcalc::l * 4) = 0xffffffff;
            *(undefined8 *)(&_conc + eqcalc::l * 8) = 0x3ff0000000000000;
          }
        }
        _neq = _neq + -1;
      }
      else {
        _neq = _neq + 1;
        *(int *)(&eqcalc::izul + eqcalc::nsu * 4) = _neq;
      }
    }
    if (eqcalc::itest2 != 0) {
      _neq = _neq + 1;
      *(int *)(&eqcalc::izue + eqcalc::i * 4) = _neq;
    }
  }
  if (((_nsc == 1) || (_nsc == 10)) && (_npha == 1)) {
    for (eqcalc::l = 1; eqcalc::l <= _nsp; eqcalc::l = eqcalc::l + 1) {
      if (*(int *)(&_izuc + eqcalc::l * 4) < 0) {
        for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
          eqcalc::jj = *(int *)(&_jcomp + eqcalc::j * 4);
          eqcalc::itest4 = 0;
          for (eqcalc::k = 1; eqcalc::k <= _nsp; eqcalc::k = eqcalc::k + 1) {
            if ((0 < *(int *)(&_izuc + eqcalc::k * 4)) &&
               (*(int *)(&_istch + (*(int *)(eqcalc::l * 0x10 + 0xb2ad8c) * 0x1f + eqcalc::jj) * 4)
                == *(int *)(&_istch +
                           (*(int *)(eqcalc::k * 0x10 + 0xb2ad8c) * 0x1f + eqcalc::jj) * 4))) {
              eqcalc::itest4 = eqcalc::itest4 + 1;
            }
          }
          if (eqcalc::itest4 == 0) {
            *(int *)(&eqcalc::ie0 + eqcalc::j * 4) = -eqcalc::jj;
          }
        }
      }
    }
  }
  if (_nsc == 10) {
    tmatdp(eqcalc::itmat1,0xf,&_t,&_tmat,&_ntpow,&_ntu);
    return 0;
  }
  eqcalc::nuknwn = _neq;
  eqcalc::izud = 0;
  if ((_nsc == 4) && (_npha < 2)) {
    eqcalc::nuknwn = _neq + 1;
    eqcalc::izud = eqcalc::nuknwn;
  }
  else {
    _izut = 0;
    eqcalc::izpp = 0;
    if ((_nsc == 3) || ((((_nsc == 5 || (_nsc == 6)) || (_nsc == 9)) || (10 < _nsc)))) {
      eqcalc::nuknwn = _neq + 1;
      _izut = eqcalc::nuknwn;
    }
    if (((_nsc == 4) || (_nsc == 5)) || ((_nsc == 7 || (9 < _nsc)))) {
      eqcalc::nuknwn = eqcalc::nuknwn + 1;
      eqcalc::izpp = eqcalc::nuknwn;
    }
  }
  for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
    if ((*(int *)(&eqcalc::ie0 + eqcalc::j * 4) == 0) || (eqcalc::idim == 6)) {
      eqcalc::nuknwn = eqcalc::nuknwn + 1;
      *(int *)(eqcalc::j * 4 + 0x186daf0) = eqcalc::nuknwn;
      if ((_nsc < 2) || ((5 < _nsc || (-1 < *(int *)(&_lmy + eqcalc::j * 4))))) {
        _neq = _neq + 1;
        if (*(int *)(&_lmy + eqcalc::j * 4) < 0) {
          *(int *)(eqcalc::j * 4 + 0x186da78) = _neq;
        }
        else {
          *(int *)(&eqcalc::izun + eqcalc::j * 4) = _neq;
        }
      }
    }
  }
  for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
    _neq = _neq + 1;
    *(int *)(&DAT_01524440 + eqcalc::i * 4) = _neq;
    if (((_nsc < 2) || (5 < _nsc)) || (((_nsc < 6 || (10 < _nsc)) && (eqcalc::i != _npha)))) {
      eqcalc::nuknwn = eqcalc::nuknwn + 1;
      *(int *)(eqcalc::i * 4 + 0x15244c0) = eqcalc::nuknwn;
    }
  }
  if (_nsc == 8) {
    eqcalc::nuknwn = eqcalc::nuknwn + 1;
    DAT_01524538 = eqcalc::nuknwn;
  }
  eqcalc::i1 = _my + _npha;
  if ((_neq != eqcalc::nuknwn) && (_nsc != 10)) {
    printf("neq %i != nuknwn %i\n",_neq,eqcalc::nuknwn);
    iVar3 = eqcalc::nuknwn;
    fprintf(_fort11,"neq %i != nuknwn %i\n",_neq,eqcalc::nuknwn);
    fprintf(_fort11,"%-i Species ",_nsp);
    for (eqcalc::j = 1; eqcalc::j <= _nsp; eqcalc::j = eqcalc::j + 1) {
      uVar4 = *(undefined4 *)(&_izuc + eqcalc::j * 4);
      fprintf(_fort11,&PTR_DAT_004c2487,uVar4,iVar3);
      if (eqcalc::j == _nsp) {
        fprintf(_fort11,&DAT_004c248b,uVar4,iVar3);
      }
    }
    fprintf(_fort11,"%-i sublatt ",eqcalc::nsu,iVar3);
    for (eqcalc::j = 1; eqcalc::j <= eqcalc::nsu; eqcalc::j = eqcalc::j + 1) {
      uVar4 = *(undefined4 *)(&eqcalc::izul + eqcalc::j * 4);
      fprintf(_fort11,&PTR_DAT_004c2487,uVar4);
      if (eqcalc::j == eqcalc::nsu) {
        fprintf(_fort11,&DAT_004c248b,uVar4);
      }
    }
    iVar3 = _izut;
    iVar5 = eqcalc::izpp;
    iVar6 = eqcalc::izud;
    fprintf(_fort11,"izut = %i, izpp = %i, izud = %i\n",_izut,eqcalc::izpp,eqcalc::izud);
    for (eqcalc::j = 1; eqcalc::j <= _npha; eqcalc::j = eqcalc::j + 1) {
      iVar3 = *(int *)(&eqcalc::izue + eqcalc::j * 4);
      fprintf(_fort11,&PTR_DAT_004c2487,iVar3,iVar5,iVar6);
      if (eqcalc::j == _npha) {
        fprintf(_fort11,&DAT_004c248b,iVar3,iVar5,iVar6);
      }
    }
    fprintf(_fort11,"izum =",iVar3,iVar5,iVar6);
    for (eqcalc::j = 1; eqcalc::j < 0x1e; eqcalc::j = eqcalc::j + 1) {
      iVar3 = *(int *)(eqcalc::j * 4 + 0x186da78);
      fprintf(_fort11,&PTR_DAT_004c2487,iVar3,iVar5,iVar6);
      if (eqcalc::j == 0x10) {
        fprintf(_fort11,"\n      ",iVar3);
      }
      if (eqcalc::j == 0x1d) {
        fprintf(_fort11,&DAT_004c248b,iVar3);
      }
    }
    fprintf(_fort11,"      ",iVar3,iVar5,iVar6);
    for (eqcalc::j = 1; eqcalc::j < 0x1e; eqcalc::j = eqcalc::j + 1) {
      iVar3 = *(int *)(eqcalc::j * 4 + 0x186daf0);
      fprintf(_fort11,&PTR_DAT_004c2487,iVar3);
      if (eqcalc::j == 0x10) {
        fprintf(_fort11,"\n      ",iVar3);
      }
      if (eqcalc::j == 0x1d) {
        fprintf(_fort11,&DAT_004c248b,iVar3);
      }
    }
    fprintf(_fort11,"izun =",iVar3);
    for (eqcalc::j = 1; eqcalc::j < 0x1e; eqcalc::j = eqcalc::j + 1) {
      iVar3 = *(int *)(&eqcalc::izun + eqcalc::j * 4);
      fprintf(_fort11,&PTR_DAT_004c2487,iVar3);
      if (eqcalc::j == 0x10) {
        fprintf(_fort11,"\n      ",iVar3);
      }
      if (eqcalc::j == 0x1d) {
        fprintf(_fort11,&DAT_004c248b,iVar3);
      }
    }
    fprintf(_fort11,"izup =",iVar3);
    for (eqcalc::j = 1; eqcalc::j < 0x1e; eqcalc::j = eqcalc::j + 1) {
      iVar3 = *(int *)(&DAT_01524440 + eqcalc::j * 4);
      fprintf(_fort11,&PTR_DAT_004c2487,iVar3);
      if (eqcalc::j == 0x10) {
        fprintf(_fort11,"\n      ",iVar3);
      }
      if (eqcalc::j == 0x1d) {
        fprintf(_fort11,&DAT_004c248b,iVar3);
      }
    }
    fprintf(_fort11,"      ",iVar3);
    for (eqcalc::j = 1; eqcalc::j < 0x1e; eqcalc::j = eqcalc::j + 1) {
      uVar4 = *(undefined4 *)(eqcalc::j * 4 + 0x15244c0);
      fprintf(_fort11,&PTR_DAT_004c2487,uVar4);
      if (eqcalc::j == 0x10) {
        fprintf(_fort11,"\n      ",uVar4);
      }
      if (eqcalc::j == 0x1d) {
        fprintf(_fort11,&DAT_004c248b,uVar4);
      }
    }
    fprintf(_fort11,"ie  = %4i\nie0 = ",eqcalc::ie);
    for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
      uVar4 = *(undefined4 *)(&eqcalc::ie0 + eqcalc::j * 4);
      fprintf(_fort11,&PTR_DAT_004c2487,uVar4);
      if (eqcalc::j == 0x10) {
        fprintf(_fort11,"\n      ",uVar4);
      }
      if (eqcalc::j == _ncomp) {
        fprintf(_fort11,&DAT_004c248b,uVar4);
      }
    }
    __error1 = 1;
    return 0;
  }
  if (0x3c1 < _neq) {
    printf("neq %i is larger than dimensions allow\n",_neq);
    fprintf(_fort11,"neq %i is larger than dimensions allow\n",_neq);
    __error1 = 2;
    return 0;
  }
  if (0x3a2 < _nsp) {
    printf("nsp %i is larger than dimensions allow\n",_nsp);
    fprintf(_fort11,"nsp %i is larger than dimensions allow\n",_nsp);
    __error1 = 3;
    return 0;
  }
  if (0x7c < eqcalc::nsu) {
    printf("nsu %i is larger than dimensions allow\n",eqcalc::nsu);
    fprintf(_fort11,"nsu %i is larger than dimensions allow\n",eqcalc::nsu);
    __error1 = 4;
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  eqcalc::neq1 = _neq + 1;
  *param_1 = 0;
  eqcalc::i1 = 1;
  _e = 9.0;
  if ((eqcalc::idim != 4) && (eqcalc::idim != 5)) {
    if (eqcalc::idim != 2) {
      __gdf = 0.0;
      for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
        *(undefined8 *)(&_rmy + eqcalc::j * 8) = 0;
      }
      for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
        *(undefined8 *)(&eqcalc::elambd + eqcalc::i * 8) = 0;
      }
      for (eqcalc::k = 1; eqcalc::k <= eqcalc::nsu; eqcalc::k = eqcalc::k + 1) {
        *(undefined8 *)(&eqcalc::slambd + eqcalc::k * 8) = 0;
      }
    }
    if (eqcalc::idim != 3) {
      for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
        *(undefined8 *)(&_aphas + eqcalc::i * 8) = 0;
      }
      _DAT_01524f30 = 0;
    }
  }
LAB_00446106:
  *param_1 = *param_1 + 1;
  if ((eqcalc::idim != 6) && (1 < *param_1)) {
    if (0xc6 < *param_1) {
      return 0;
    }
    if (((_e < 1.0) && (eqcalc::ie != _ncomp)) && (eqcalc::i1 == 0)) goto code_r0x00446162;
  }
  _rt = __t * 8.31451;
  if ((*param_1 == 1) || (_izut != 0)) {
    tmatdp(eqcalc::itmat,0xf,&_t,&_tmat,&_ntpow,&_ntu);
  }
  phconc();
  for (eqcalc::i = 1; eqcalc::i <= _neq; eqcalc::i = eqcalc::i + 1) {
    (&_dt)[eqcalc::i] = 0;
    (&eqcalc::dbdy)[eqcalc::i] = 0;
    *(undefined8 *)(&eqcalc::dtdy + eqcalc::i * 8) = 0;
    for (eqcalc::j = 1; eqcalc::j <= eqcalc::neq1; eqcalc::j = eqcalc::j + 1) {
      (&_rmat)[eqcalc::i * 0x15e + eqcalc::j] = 0;
    }
  }
  for (eqcalc::i = 1; eqcalc::i < 0x5a; eqcalc::i = eqcalc::i + 1) {
    *(undefined4 *)(&eqcalc::jzce + eqcalc::i * 4) = 0;
  }
  for (eqcalc::i = 1; eqcalc::i < 0x1d; eqcalc::i = eqcalc::i + 1) {
    for (eqcalc::j = 1; eqcalc::j < 0x5a; eqcalc::j = eqcalc::j + 1) {
      *(undefined8 *)(&eqcalc::xdoy + (eqcalc::i * 0x5b + eqcalc::j) * 8) = 0;
    }
  }
  eqcalc::isu = 0;
  eqcalc::isp = 0;
  for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
    eqcalc::isp2 = 0;
    eqcalc::ize = *(int *)(&eqcalc::izue + eqcalc::i * 4);
    eqcalc::izp1 = *(int *)(&DAT_01524440 + eqcalc::i * 4);
    eqcalc::izp2 = *(int *)(eqcalc::i * 4 + 0x15244c0);
    eqcalc::k1 = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28);
    eqcalc::k2 = eqcalc::k1 + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) + -1
    ;
    if (eqcalc::izp1 != 0) {
      if (*(int *)(&_jpha + eqcalc::i * 4) == 1) {
        (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] =
             (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] + _rt * __pln;
        (&_dt)[eqcalc::izp1] = __pln * 8.31451;
        if (_izut != 0) {
          (&_rmat)[eqcalc::izp1 * 0x15e + _izut] =
               (double)(&_rmat)[eqcalc::izp1 * 0x15e + _izut] + __pln * 8.31451;
        }
        if (eqcalc::izpp != 0) {
          (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izpp] =
               (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izpp] + _rt;
        }
      }
      _b0 = 0.0;
      _tc = 0.0;
      _tao = 0.0;
      _gtao = 0.0;
      _dgdtao = 0.0;
      _d2gtao = 0.0;
      _af = 0.0;
      eqcalc::ifmg = *(int *)(&DAT_00530bb4 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28);
      if (eqcalc::ifmg != 0) {
        tmagfu(&_jpha + eqcalc::i * 4,&eqcalc::isp,&eqcalc::b0,&eqcalc::tc,&eqcalc::tao,
               &eqcalc::gtao,&eqcalc::dgdtao,&eqcalc::d2gtao,&eqcalc::af);
        if ((__mat_min <= _tc) || (_tc <= -__mat_min)) {
          if (0.0 <= _b0) {
            local_24 = _b0 + 1.0;
          }
          else {
            local_24 = 1.0 - _b0;
          }
          _b1 = local_24;
          fVar2 = (float10)log(local_24);
          dVar1 = _dgdtao;
          _rlnb = (double)(fVar2 * (float10)8.31451);
          _rdvb = 8.31451 / _b1;
          _gdgt = _dgdtao * _tao + _gtao;
          _d2gdt2 = ((_d2gtao * _tao + _dgdtao + _dgdtao) * _rlnb) / _tc;
          _rbtg = _rdvb * __t * _gtao;
          fVar2 = (float10)power(_tao,2);
          _add = (double)(fVar2 * (float10)-dVar1);
          _rbdgt = _rdvb * _add;
          _rlbdt = _rlnb * _add;
          _rbbtg = -_rbtg / _b1;
          _rlbg2 = -_d2gdt2 * _tao;
          _rlbgt = -_rlbg2 * _tao;
          _rbgdg = _rdvb * _gdgt;
          (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] =
               (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] + _rlnb * __t * _gtao;
          _add = _rlnb * _gdgt;
          (&_dt)[eqcalc::izp1] = (double)(&_dt)[eqcalc::izp1] + _add;
          if (_izut != 0) {
            (&_rmat)[eqcalc::izp1 * 0x15e + _izut] =
                 (double)(&_rmat)[eqcalc::izp1 * 0x15e + _izut] + _add;
          }
        }
        else {
          eqcalc::ifmg = 0;
        }
      }
    }
    for (eqcalc::k = eqcalc::k1; eqcalc::k <= eqcalc::k2; eqcalc::k = eqcalc::k + 1) {
      eqcalc::isu = eqcalc::isu + 1;
      eqcalc::izl = *(int *)(&eqcalc::izul + eqcalc::isu * 4);
      if (0 < eqcalc::izl) {
        (&_rmat)[eqcalc::izl * 0x15e + eqcalc::neq1] = 0xbff0000000000000;
      }
      eqcalc::ip1 = *(int *)(&DAT_0053ee70 + eqcalc::k * 0x1c);
      eqcalc::ip2 = eqcalc::ip1 + *(int *)(&DAT_0053ee6c + eqcalc::k * 0x1c) + -1;
      if (eqcalc::ip1 <= eqcalc::ip2) {
        for (eqcalc::n = eqcalc::ip1; eqcalc::n <= eqcalc::ip2; eqcalc::n = eqcalc::n + 1) {
          eqcalc::ipol = 0;
          for (eqcalc::m = 1; eqcalc::m < 8; eqcalc::m = eqcalc::m + 2) {
            if (*(int *)(&_istch + (eqcalc::n * 0x1f + eqcalc::m) * 4) != 0) {
              eqcalc::ipol = eqcalc::ipol + 1;
              *(undefined4 *)(&eqcalc::ipow + eqcalc::ipol * 4) =
                   *(undefined4 *)(&DAT_00ffe6c4 + (eqcalc::n * 0x1f + eqcalc::m) * 4);
              *(int *)(&eqcalc::ipel + eqcalc::ipol * 4) =
                   eqcalc::isp + *(int *)(&_istch + (eqcalc::n * 0x1f + eqcalc::m) * 4);
            }
          }
          for (eqcalc::m = 1; eqcalc::m <= eqcalc::ipol; eqcalc::m = eqcalc::m + 1) {
            if (*(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::m * 4) * 4) < 1)
            goto LAB_00446fb8;
            *(undefined8 *)(&eqcalc::x + eqcalc::m * 8) =
                 *(undefined8 *)(&_conc + *(int *)(&eqcalc::ipel + eqcalc::m * 4) * 8);
          }
          polyfu(&eqcalc::x,&eqcalc::ipow,&eqcalc::ipol,&eqcalc::fu,&eqcalc::dfdy,&eqcalc::d2fdy2);
          _g = 0.0;
          _gt = 0.0;
          for (eqcalc::m = 1; eqcalc::m <= _nt; eqcalc::m = eqcalc::m + 1) {
            _g = _g + *(double *)(&_coeff + (eqcalc::n * 7 + eqcalc::m) * 8) *
                      *(double *)(eqcalc::m * 8 + 0xb2ab18);
            _gt = _gt + *(double *)(&_coeff + (eqcalc::n * 7 + eqcalc::m) * 8) *
                        *(double *)(eqcalc::m * 8 + 0xb2ac08);
          }
          if (eqcalc::izp1 != 0) {
            (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] =
                 (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] + _g * _fu;
            (&_dt)[eqcalc::izp1] = (double)(&_dt)[eqcalc::izp1] + _gt * _fu;
            if (0 < _izut) {
              (&_rmat)[eqcalc::izp1 * 0x15e + _izut] =
                   (double)(&_rmat)[eqcalc::izp1 * 0x15e + _izut] + _gt * _fu;
            }
          }
          for (eqcalc::m1 = 1; eqcalc::m1 <= eqcalc::ipol; eqcalc::m1 = eqcalc::m1 + 1) {
            eqcalc::izc = *(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 4);
            if (eqcalc::izc != 0) {
              (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                   (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] +
                   *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _g;
              (&_dt)[eqcalc::izc] =
                   (double)(&_dt)[eqcalc::izc] + *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _gt;
              if (0 < _izut) {
                (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] +
                     *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _gt;
              }
              if (0 < eqcalc::izp1) {
                (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                     (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] +
                     *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _g;
              }
              if (eqcalc::ifmg != 0) {
                _gm = (*(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _rlbdt +
                      *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _rbtg) * _af;
                _gtm = (*(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _rlbg2 +
                       *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _rbgdg) * _af;
                (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] +
                     *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _gm;
                (&_dt)[eqcalc::izc] =
                     (double)(&_dt)[eqcalc::izc] +
                     *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _gtm;
                if (0 < _izut) {
                  (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                       (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] +
                       *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _gtm;
                }
                if (0 < eqcalc::izp1) {
                  (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                       (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] +
                       *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) * _gm;
                }
                (&eqcalc::dbdy)[eqcalc::izc] =
                     (double)(&eqcalc::dbdy)[eqcalc::izc] +
                     *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) *
                     *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _af;
                *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) =
                     *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) +
                     *(double *)(&eqcalc::dfdy + eqcalc::m1 * 8) *
                     *(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _af;
              }
              for (eqcalc::m2 = 1; eqcalc::m2 <= eqcalc::ipol; eqcalc::m2 = eqcalc::m2 + 1) {
                eqcalc::izc1 = *(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::m2 * 4) * 4);
                if ((0 < eqcalc::izc1) &&
                   ((&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] =
                         (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] +
                         *(double *)(&eqcalc::d2fdy2 + (eqcalc::m1 * 5 + eqcalc::m2) * 8) * _g,
                   0 < eqcalc::ifmg)) {
                  (&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] =
                       (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] +
                       *(double *)(&eqcalc::d2fdy2 + (eqcalc::m1 * 5 + eqcalc::m2) * 8) * _gm;
                }
              }
            }
          }
LAB_00446fb8:
        }
      }
      eqcalc::l = *(int *)(&DAT_0053ee68 + eqcalc::k * 0x1c);
      eqcalc::l2 = eqcalc::l + *(int *)(&DAT_0053ee64 + eqcalc::k * 0x1c) + -1;
      eqcalc::l1 = eqcalc::l;
      for (; eqcalc::l <= eqcalc::l2; eqcalc::l = eqcalc::l + 1) {
        eqcalc::isp = eqcalc::isp + 1;
        eqcalc::isp2 = eqcalc::isp2 + 1;
        *(int *)(&eqcalc::izus + eqcalc::isp2 * 4) = eqcalc::isp;
        eqcalc::izc = *(int *)(&_izuc + eqcalc::isp * 4);
        if (eqcalc::izc != 0) {
          _g = _rt;
          _gt = 8.31451;
          _dg = 0.0;
          if (eqcalc::l1 != eqcalc::l2) {
            if (*(double *)(&_conc + eqcalc::isp * 8) < __mat_min) {
              if (eqcalc::idim == 6) goto LAB_00447175;
              *(double *)(&_conc + eqcalc::isp * 8) = __mat_min / 10.0;
            }
            fVar2 = (float10)log();
            _fact1 = (double)fVar2;
            _g = _g + _rt * _fact1;
            _gt = _gt + _fact1 * 8.31451;
            if (*(double *)(&_conc + eqcalc::isp * 8) < __mat_min * 100.0) {
              _dg = _dg + __mat_max;
            }
            else {
              _dg = _dg + _rt / *(double *)(&_conc + eqcalc::isp * 8);
            }
          }
LAB_00447175:
          if (_itcf == 0) {
            for (eqcalc::it = 1; eqcalc::it <= _nt; eqcalc::it = eqcalc::it + 1) {
              _gt = _gt + *(double *)(&_coeff + (eqcalc::l * 7 + eqcalc::it) * 8) *
                          *(double *)(eqcalc::it * 8 + 0xb2ac08);
              _g = _g + *(double *)(&_coeff + (eqcalc::l * 7 + eqcalc::it) * 8) *
                        *(double *)(eqcalc::it * 8 + 0xb2ab18);
            }
            refsp(&eqcalc::gr,&_jpha + eqcalc::i * 4,&eqcalc::l);
            _g = _g + _DAT_018738e8;
            _gt = _gt + _DAT_018738f8;
          }
          _g = _g * *(double *)(&_asubl + eqcalc::k * 8);
          _gt = _gt * *(double *)(&_asubl + eqcalc::k * 8);
          _dg = _dg * *(double *)(&_asubl + eqcalc::k * 8);
          if ((eqcalc::izc < 1) && (eqcalc::izp1 != 0)) {
LAB_004475dc:
            (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] =
                 (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] +
                 (_g - *(double *)(&_asubl + eqcalc::k * 8) * _rt) *
                 *(double *)(&_conc + eqcalc::isp * 8);
            (&_dt)[eqcalc::izp1] =
                 (double)(&_dt)[eqcalc::izp1] +
                 (_gt - *(double *)(&_asubl + eqcalc::k * 8) * 8.31451) *
                 *(double *)(&_conc + eqcalc::isp * 8);
            if (_izut != 0) {
              (&_rmat)[eqcalc::izp1 * 0x15e + _izut] =
                   (double)(&_rmat)[eqcalc::izp1 * 0x15e + _izut] +
                   (_gt - *(double *)(&_asubl + eqcalc::k * 8) * 8.31451) *
                   *(double *)(&_conc + eqcalc::isp * 8);
            }
          }
          else if (0 < eqcalc::izc) {
            (&_rmat)[eqcalc::izc * 0x15f] = (double)(&_rmat)[eqcalc::izc * 0x15f] + _dg;
            (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                 (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] + _g;
            (&_dt)[eqcalc::izc] = (double)(&_dt)[eqcalc::izc] + _gt;
            if (_izut != 0) {
              (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                   (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] + _gt;
            }
            if (eqcalc::izp1 != 0) {
              (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                   (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] + _g;
            }
            if ((eqcalc::ifmg != 0) && (_itcf == 0)) {
              _gm = (*(double *)(&DAT_00798be8 + eqcalc::l * 0x18) * _rlbdt +
                    *(double *)(&DAT_00798bf0 + eqcalc::l * 0x18) * _rbtg) *
                    *(double *)(&_asubl + eqcalc::k * 8) * _af;
              _gtm = (*(double *)(&DAT_00798be8 + eqcalc::l * 0x18) * _rlbg2 +
                     *(double *)(&DAT_00798bf0 + eqcalc::l * 0x18) * _rbgdg) *
                     *(double *)(&_asubl + eqcalc::k * 8) * _af;
              (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                   (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] + _gm;
              (&_dt)[eqcalc::izc] = (double)(&_dt)[eqcalc::izc] + _gtm;
              if (0 < _izut) {
                (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] + _gtm;
              }
              if (0 < eqcalc::izp1) {
                (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                     (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] + _gm;
              }
              (&eqcalc::dbdy)[eqcalc::izc] =
                   (double)(&eqcalc::dbdy)[eqcalc::izc] +
                   *(double *)(&_asubl + eqcalc::k * 8) *
                   *(double *)(&DAT_00798bf0 + eqcalc::l * 0x18) * _af;
              *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) =
                   *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) +
                   *(double *)(&_asubl + eqcalc::k * 8) *
                   *(double *)(&DAT_00798be8 + eqcalc::l * 0x18) * _af;
            }
            goto LAB_004475dc;
          }
          if ((eqcalc::izl != 0) &&
             ((&_rmat)[eqcalc::izl * 0x15e + eqcalc::neq1] =
                   (double)(&_rmat)[eqcalc::izl * 0x15e + eqcalc::neq1] +
                   *(double *)(&_conc + eqcalc::isp * 8), eqcalc::izc != 0)) {
            (&_rmat)[eqcalc::izl * 0x15e + eqcalc::izc] = 0x3ff0000000000000;
            (&_rmat)[eqcalc::izc * 0x15e + eqcalc::izl] = 0x3ff0000000000000;
            (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                 (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] +
                 *(double *)(&eqcalc::slambd + eqcalc::isu * 8);
          }
          if (eqcalc::ize != 0) {
            _add = *(double *)(&_asubl + eqcalc::k * 8) *
                   (double)*(int *)(&DAT_00ffe738 + eqcalc::l * 0x7c);
            (&_rmat)[eqcalc::ize * 0x15e + eqcalc::neq1] =
                 (double)(&_rmat)[eqcalc::ize * 0x15e + eqcalc::neq1] +
                 *(double *)(&_conc + eqcalc::isp * 8) * _add;
            if (eqcalc::izc != 0) {
              (&_rmat)[eqcalc::ize * 0x15e + eqcalc::izc] = _add;
              (&_rmat)[eqcalc::izc * 0x15e + eqcalc::ize] = _add;
              (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                   (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] +
                   *(double *)(&eqcalc::elambd + eqcalc::i * 8) * _add;
            }
          }
          for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
            eqcalc::izm1 = *(int *)(eqcalc::j * 4 + 0x186da78);
            eqcalc::izm2 = *(int *)(eqcalc::j * 4 + 0x186daf0);
            _add = *(double *)(&_asubl + eqcalc::k * 8) *
                   (double)*(int *)(&_istch +
                                   (eqcalc::l * 0x1f + *(int *)(&_jcomp + eqcalc::j * 4)) * 4);
            if ((*(int *)(&DAT_00530bbc + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) != 0) &&
               (*(int *)(&_istch + (eqcalc::l * 0x1f + *(int *)(&_jcomp + eqcalc::j * 4)) * 4) != 0)
               ) {
              *(double *)
               (&eqcalc::xdoy + (*(int *)(&_jcomp + eqcalc::j * 4) * 0x5b + eqcalc::isp2) * 8) =
                   _add;
              *(undefined8 *)(&eqcalc::xdoy + eqcalc::isp2 * 8) =
                   *(undefined8 *)(&_cmat + (eqcalc::j * 0x20 + eqcalc::i) * 8);
              *(double *)(&eqcalc::xdoy + *(int *)(&_jcomp + eqcalc::j * 4) * 0x2d8) =
                   *(double *)(&eqcalc::xdoy + *(int *)(&_jcomp + eqcalc::j * 4) * 0x2d8) +
                   *(double *)(&_conc + eqcalc::isp * 8) * _add;
              *(undefined4 *)(&eqcalc::jzce + eqcalc::isp2 * 4) =
                   *(undefined4 *)(&_jcomp + eqcalc::j * 4);
            }
            if ((eqcalc::idim != 6) || (*(int *)(&eqcalc::ie0 + eqcalc::j * 4) == 0)) {
              if (eqcalc::izp1 != 0) {
                (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] =
                     (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] -
                     *(double *)(&_conc + eqcalc::isp * 8) * _add *
                     *(double *)(&_rmy + eqcalc::j * 8);
                if (eqcalc::izm2 != 0) {
                  (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izm2] =
                       (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izm2] -
                       *(double *)(&_conc + eqcalc::isp * 8) * _add;
                }
                if (eqcalc::izc < 1) goto LAB_00447bb5;
                (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                     (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] -
                     *(double *)(&_rmy + eqcalc::j * 8) * _add;
              }
              if (0 < eqcalc::izc) {
                if (eqcalc::izm2 != 0) {
                  (&_rmat)[eqcalc::izc * 0x15e + eqcalc::izm2] = -_add;
                }
                (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] -
                     *(double *)(&_rmy + eqcalc::j * 8) * _add;
              }
            }
LAB_00447bb5:
            if (((_nsc < 2) || (5 < _nsc)) && (eqcalc::izm1 != 0)) {
              (&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] =
                   (double)(&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] +
                   *(double *)(&_conc + eqcalc::isp * 8) * _add *
                   *(double *)(&_aphas + eqcalc::i * 8);
              if (eqcalc::izp2 != 0) {
                (&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::izp2] =
                     (double)(&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::izp2] +
                     *(double *)(&_conc + eqcalc::isp * 8) * _add;
              }
              if (0 < eqcalc::izc) {
                (&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::izc] =
                     (double)(&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::izc] +
                     *(double *)(&_aphas + eqcalc::i * 8) * _add;
              }
            }
          }
        }
      }
    }
    eqcalc::ip1 = *(int *)(&DAT_00530bb0 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28);
    eqcalc::ip2 = eqcalc::ip1 + *(int *)(&DAT_00530bac + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) +
                  -1;
    if (eqcalc::ip1 <= eqcalc::ip2) {
      if (_itcf != 0) {
        eqcalc::ip2 = eqcalc::ip1 + *(int *)(&DAT_01524764 + *(int *)(&_jpha + eqcalc::i * 4) * 0xc)
                      + -1;
        eqcalc::nh = *(int *)(&DAT_01524768 + *(int *)(&_jpha + eqcalc::i * 4) * 0xc);
        for (eqcalc::n = eqcalc::ip1; eqcalc::n <= eqcalc::ip2; eqcalc::n = eqcalc::n + 1) {
          eqcalc::ipol = 0;
          for (eqcalc::m = 2; eqcalc::m < 0x1f; eqcalc::m = eqcalc::m + 1) {
            if (*(int *)(&_istch + (eqcalc::n * 0x1f + eqcalc::m) * 4) != 0) {
              eqcalc::ipol = eqcalc::ipol + 1;
              *(undefined4 *)(&eqcalc::ipel + eqcalc::ipol * 4) =
                   *(undefined4 *)
                    (&eqcalc::izus + *(int *)(&_istch + (eqcalc::n * 0x1f + eqcalc::m) * 4) * 4);
              if (*(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::ipol * 4) * 4) == 0)
              goto LAB_00448742;
            }
          }
          _vv = 1.0;
          for (eqcalc::m = 1; eqcalc::m <= eqcalc::ipol; eqcalc::m = eqcalc::m + 1) {
            *(undefined8 *)(&eqcalc::x + eqcalc::m * 8) =
                 *(undefined8 *)(&_conc + *(int *)(&eqcalc::ipel + eqcalc::m * 4) * 8);
            *(undefined8 *)(&eqcalc::vv1 + eqcalc::m * 8) = 0x3ff0000000000000;
            for (eqcalc::m4 = 1; eqcalc::m4 <= eqcalc::ipol; eqcalc::m4 = eqcalc::m4 + 1) {
              *(undefined8 *)(&eqcalc::vv2 + (eqcalc::m * 0x5a + eqcalc::m4) * 8) =
                   0x3ff0000000000000;
            }
          }
          for (eqcalc::m1 = 1; eqcalc::m1 <= eqcalc::ipol; eqcalc::m1 = eqcalc::m1 + 1) {
            _vv = _vv * *(double *)(&eqcalc::x + eqcalc::m1 * 8);
            for (eqcalc::m3 = 1; eqcalc::m3 <= eqcalc::ipol; eqcalc::m3 = eqcalc::m3 + 1) {
              if (eqcalc::m1 != eqcalc::m3) {
                *(double *)(&eqcalc::vv1 + eqcalc::m3 * 8) =
                     *(double *)(&eqcalc::vv1 + eqcalc::m3 * 8) *
                     *(double *)(&eqcalc::x + eqcalc::m1 * 8);
              }
              for (eqcalc::m4 = 1; eqcalc::m4 <= eqcalc::ipol; eqcalc::m4 = eqcalc::m4 + 1) {
                if ((eqcalc::m1 == eqcalc::m3) && (eqcalc::m1 == eqcalc::m4)) {
                  *(undefined8 *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) = 0;
                }
                if ((eqcalc::m1 != eqcalc::m3) && (eqcalc::m1 != eqcalc::m4)) {
                  *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) =
                       *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) *
                       *(double *)(&eqcalc::x + eqcalc::m1 * 8);
                }
              }
            }
          }
          eqcalc::m1 = eqcalc::nh;
          eqcalc::m2 = eqcalc::nh + *(int *)(&DAT_00ffe6c4 + eqcalc::n * 0x7c) + -1;
          if (__t < *(double *)(&_phasta + eqcalc::nh * 0x80)) {
            eqcalc::m2 = eqcalc::nh;
            warnga(2,&_t,&_phasta + eqcalc::nh * 0x80,&_istch + (eqcalc::n * 0x1f + eqcalc::j) * 4,
                   &_jpha + eqcalc::i * 4);
          }
          else if (__tmax < __t) {
            eqcalc::m1 = eqcalc::m2;
            warnga(2,&_t,&_phasta + eqcalc::m2 * 0x80,&_istch + (eqcalc::n * 0x1f + eqcalc::j) * 4,
                   &_jpha + eqcalc::i * 4);
          }
          _g = 0.0;
          _gt = 0.0;
          eqcalc::m = eqcalc::m1;
          while( true ) {
            if (eqcalc::m2 < eqcalc::m) goto LAB_0044821e;
            if ((eqcalc::m == eqcalc::m2) || (__t <= (double)(&DAT_008999a0)[eqcalc::m * 0x10]))
            break;
            eqcalc::m = eqcalc::m + 1;
          }
          for (eqcalc::m3 = 1; eqcalc::m3 <= _ntu; eqcalc::m3 = eqcalc::m3 + 1) {
            _g = _g + *(double *)(&_phasta + (eqcalc::m * 0x10 + eqcalc::m3) * 8) *
                      *(double *)(eqcalc::m3 * 8 + 0xb2ab18);
            _gt = _gt + *(double *)(&_phasta + (eqcalc::m * 0x10 + eqcalc::m3) * 8) *
                        *(double *)(eqcalc::m3 * 8 + 0xb2ac08);
          }
LAB_0044821e:
          if (eqcalc::izp1 != 0) {
            (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] =
                 (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] + _vv * _g;
            (&_dt)[eqcalc::izp1] = (double)(&_dt)[eqcalc::izp1] + _vv * _gt;
            if (_izut != 0) {
              (&_rmat)[eqcalc::izp1 * 0x15e + _izut] =
                   (double)(&_rmat)[eqcalc::izp1 * 0x15e + _izut] + _vv * _gt;
            }
          }
          for (eqcalc::m1 = 1; eqcalc::m1 <= eqcalc::ipol; eqcalc::m1 = eqcalc::m1 + 1) {
            eqcalc::izc = *(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 4);
            if (0 < eqcalc::izc) {
              (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                   (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] +
                   *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _g;
              (&_dt)[eqcalc::izc] =
                   (double)(&_dt)[eqcalc::izc] + *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _gt;
              if (_izut != 0) {
                (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] +
                     *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _gt;
              }
              if (eqcalc::izp1 != 0) {
                (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                     (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] +
                     *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _g;
              }
              if (eqcalc::ifmg != 0) {
                _gm = (*(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _rlbdt +
                      *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _rbtg) *
                      *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _af;
                _gtm = (*(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _rlbg2 +
                       *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _rbgdg) *
                       *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _af;
                (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] + _gm;
                (&_dt)[eqcalc::izc] = (double)(&_dt)[eqcalc::izc] + _gtm;
                if (0 < _izut) {
                  (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                       (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] + _gtm;
                }
                if (0 < eqcalc::izp1) {
                  (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                       (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] + _gm;
                }
                (&eqcalc::dbdy)[eqcalc::izc] =
                     (double)(&eqcalc::dbdy)[eqcalc::izc] +
                     *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) *
                     *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _af;
                *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) =
                     *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) +
                     *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) *
                     *(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _af;
              }
              for (eqcalc::m2 = 1; eqcalc::m2 <= eqcalc::ipol; eqcalc::m2 = eqcalc::m2 + 1) {
                eqcalc::izc1 = *(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::m2 * 4) * 4);
                if ((0 < eqcalc::izc1) &&
                   ((&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] =
                         (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] +
                         *(double *)(&eqcalc::vv2 + (eqcalc::m1 * 0x5a + eqcalc::m2) * 8) * _g,
                   0 < eqcalc::ifmg)) {
                  (&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] =
                       (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] +
                       *(double *)(&eqcalc::vv2 + (eqcalc::m1 * 0x5a + eqcalc::m2) * 8) * _gm;
                }
              }
            }
          }
LAB_00448742:
          eqcalc::nh = eqcalc::nh + *(int *)(&DAT_00ffe6c4 + eqcalc::n * 0x7c);
        }
        eqcalc::ip1 = eqcalc::ip2 + 1;
        eqcalc::ip2 = *(int *)(&DAT_00530bb0 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) +
                      *(int *)(&DAT_00530bac + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) + -1;
      }
      for (eqcalc::n = eqcalc::ip1; eqcalc::n <= eqcalc::ip2; eqcalc::n = eqcalc::n + 1) {
        eqcalc::ipol = 0;
        for (eqcalc::m = 1; eqcalc::m < 0x1e; eqcalc::m = eqcalc::m + 2) {
          if (*(int *)(&_istch + (eqcalc::n * 0x1f + eqcalc::m) * 4) != 0) {
            eqcalc::ipol = eqcalc::ipol + 1;
            *(undefined4 *)(&eqcalc::ipow + eqcalc::ipol * 4) =
                 *(undefined4 *)(&DAT_00ffe6c4 + (eqcalc::n * 0x1f + eqcalc::m) * 4);
            *(undefined4 *)(&eqcalc::ipel + eqcalc::ipol * 4) =
                 *(undefined4 *)
                  (&eqcalc::izus + *(int *)(&_istch + (eqcalc::n * 0x1f + eqcalc::m) * 4) * 4);
            if (*(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::ipol * 4) * 4) == 0)
            goto LAB_0044928d;
          }
        }
        _vv = 1.0;
        for (eqcalc::m3 = 1; eqcalc::m3 <= eqcalc::ipol; eqcalc::m3 = eqcalc::m3 + 1) {
          *(undefined8 *)(&eqcalc::vv1 + eqcalc::m3 * 8) = 0x3ff0000000000000;
          for (eqcalc::m4 = 1; eqcalc::m4 <= eqcalc::ipol; eqcalc::m4 = eqcalc::m4 + 1) {
            *(undefined8 *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) =
                 0x3ff0000000000000;
          }
        }
        eqcalc::m = 2;
        eqcalc::m1 = 1;
LAB_00448910:
        do {
          if (*(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 0x10) ==
              *(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m * 4) * 0x10)) {
            eqcalc::m = eqcalc::m + 1;
            if (eqcalc::m <= eqcalc::ipol) goto LAB_00448910;
          }
          do {
            eqcalc::m2 = eqcalc::m + -1;
            eqcalc::k = 0;
            for (eqcalc::m = eqcalc::m1; eqcalc::m <= eqcalc::m2; eqcalc::m = eqcalc::m + 1) {
              eqcalc::k = eqcalc::k + 1;
              *(undefined8 *)(&eqcalc::x + eqcalc::k * 8) =
                   *(undefined8 *)(&_conc + *(int *)(&eqcalc::ipel + eqcalc::m * 4) * 8);
              *(undefined4 *)(&eqcalc::ippw + eqcalc::k * 4) =
                   *(undefined4 *)(&eqcalc::ipow + eqcalc::m * 4);
            }
            polyfu(&eqcalc::x,&eqcalc::ippw,&eqcalc::k,&eqcalc::fu,&eqcalc::dfdy,&eqcalc::d2fdy2);
            _vv = _vv * _fu;
            for (eqcalc::m3 = 1; eqcalc::m3 <= eqcalc::ipol; eqcalc::m3 = eqcalc::m3 + 1) {
              eqcalc::m = eqcalc::m1 + -1;
              if (*(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 0x10) ==
                  *(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m3 * 4) * 0x10)) {
                *(double *)(&eqcalc::vv1 + eqcalc::m3 * 8) =
                     *(double *)(&eqcalc::vv1 + eqcalc::m3 * 8) *
                     *(double *)(&eqcalc::dfdy + (eqcalc::m3 - eqcalc::m) * 8);
              }
              else {
                *(double *)(&eqcalc::vv1 + eqcalc::m3 * 8) =
                     *(double *)(&eqcalc::vv1 + eqcalc::m3 * 8) * _fu;
              }
              for (eqcalc::m4 = 1; eqcalc::m4 <= eqcalc::ipol; eqcalc::m4 = eqcalc::m4 + 1) {
                if (*(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 0x10) ==
                    *(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m3 * 4) * 0x10)) {
                  if (*(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 0x10) ==
                      *(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m4 * 4) * 0x10)) {
                    *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) =
                         *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) *
                         *(double *)
                          (&eqcalc::d2fdy2 + (eqcalc::m3 * 5 + eqcalc::m * -6 + eqcalc::m4) * 8);
                  }
                  else {
                    *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) =
                         *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) *
                         *(double *)(&eqcalc::dfdy + (eqcalc::m3 - eqcalc::m) * 8);
                  }
                }
                else if (*(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 0x10)
                         == *(int *)(&DAT_00b2ad88 + *(int *)(&eqcalc::ipel + eqcalc::m4 * 4) * 0x10
                                    )) {
                  *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) =
                       *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) *
                       *(double *)(&eqcalc::dfdy + (eqcalc::m4 - eqcalc::m) * 8);
                }
                else {
                  *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) =
                       *(double *)(&eqcalc::vv2 + (eqcalc::m3 * 0x5a + eqcalc::m4) * 8) * _fu;
                }
              }
            }
            eqcalc::m1 = eqcalc::m2 + 1;
            eqcalc::m = eqcalc::m2 + 2;
          } while (eqcalc::m1 == eqcalc::ipol);
        } while (eqcalc::m1 < eqcalc::ipol);
        _g = 0.0;
        _gt = 0.0;
        for (eqcalc::m = 1; eqcalc::m <= _nt; eqcalc::m = eqcalc::m + 1) {
          _g = _g + *(double *)(&_coeff + (eqcalc::n * 7 + eqcalc::m) * 8) *
                    *(double *)(eqcalc::m * 8 + 0xb2ab18);
          _gt = _gt + *(double *)(&_coeff + (eqcalc::n * 7 + eqcalc::m) * 8) *
                      *(double *)(eqcalc::m * 8 + 0xb2ac08);
        }
        if (eqcalc::izp1 != 0) {
          (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] =
               (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::neq1] + _vv * _g;
          (&_dt)[eqcalc::izp1] = (double)(&_dt)[eqcalc::izp1] + _vv * _gt;
          if (_izut != 0) {
            (&_rmat)[eqcalc::izp1 * 0x15e + _izut] =
                 (double)(&_rmat)[eqcalc::izp1 * 0x15e + _izut] + _vv * _gt;
          }
        }
        for (eqcalc::m1 = 1; eqcalc::m1 <= eqcalc::ipol; eqcalc::m1 = eqcalc::m1 + 1) {
          eqcalc::izc = *(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::m1 * 4) * 4);
          if (0 < eqcalc::izc) {
            (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                 (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] +
                 *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _g;
            (&_dt)[eqcalc::izc] =
                 (double)(&_dt)[eqcalc::izc] + *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _gt;
            if (_izut != 0) {
              (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                   (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] +
                   *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _gt;
            }
            if (eqcalc::izp1 != 0) {
              (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                   (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] +
                   *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _g;
            }
            if (eqcalc::ifmg != 0) {
              _gm = (*(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _rlbdt +
                    *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _rbtg) *
                    *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _af;
              _gtm = (*(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _rlbg2 +
                     *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _rbgdg) *
                     *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) * _af;
              (&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] =
                   (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::neq1] + _gm;
              (&_dt)[eqcalc::izc] = (double)(&_dt)[eqcalc::izc] + _gtm;
              if (0 < _izut) {
                (&_rmat)[eqcalc::izc * 0x15e + _izut] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + _izut] + _gtm;
              }
              if (0 < eqcalc::izp1) {
                (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] =
                     (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izc] + _gm;
              }
              (&eqcalc::dbdy)[eqcalc::izc] =
                   (double)(&eqcalc::dbdy)[eqcalc::izc] +
                   *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) *
                   *(double *)(&DAT_00798bf0 + eqcalc::n * 0x18) * _af;
              *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) =
                   *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) +
                   *(double *)(&eqcalc::vv1 + eqcalc::m1 * 8) *
                   *(double *)(&DAT_00798be8 + eqcalc::n * 0x18) * _af;
            }
            for (eqcalc::m2 = 1; eqcalc::m2 <= eqcalc::ipol; eqcalc::m2 = eqcalc::m2 + 1) {
              eqcalc::izc1 = *(int *)(&_izuc + *(int *)(&eqcalc::ipel + eqcalc::m2 * 4) * 4);
              if ((0 < eqcalc::izc1) &&
                 ((&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] =
                       (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] +
                       *(double *)(&eqcalc::vv2 + (eqcalc::m1 * 0x5a + eqcalc::m2) * 8) * _g,
                 0 < eqcalc::ifmg)) {
                (&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] =
                     (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] +
                     *(double *)(&eqcalc::vv2 + (eqcalc::m1 * 0x5a + eqcalc::m2) * 8) * _gm;
              }
            }
          }
        }
LAB_0044928d:
      }
    }
    iVar3 = eqcalc::ifmg;
    if (*(int *)(&DAT_00530bbc + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) != 0) {
      disorp(&eqcalc::i,&eqcalc::isp,&eqcalc::isp2,&eqcalc::izus,&eqcalc::jzce,&eqcalc::xdoy,&_rmat,
             &eqcalc::dbdy,&eqcalc::dtdy,&eqcalc::rbbtg,&eqcalc::rlbgt,&eqcalc::rbdgt);
      iVar3 = *(int *)(&DAT_00530bb4 +
                      *(int *)(&DAT_00530bbc + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) * 0x28);
    }
    if (iVar3 != 0) {
      for (eqcalc::m1 = 1; eqcalc::m1 <= eqcalc::isp2; eqcalc::m1 = eqcalc::m1 + 1) {
        eqcalc::izc = *(int *)(&_izuc + *(int *)(&eqcalc::izus + eqcalc::m1 * 4) * 4);
        if (0 < eqcalc::izc) {
          for (eqcalc::m2 = 1; eqcalc::m2 <= eqcalc::isp2; eqcalc::m2 = eqcalc::m2 + 1) {
            eqcalc::izc1 = *(int *)(&_izuc + *(int *)(&eqcalc::izus + eqcalc::m2 * 4) * 4);
            if (0 < eqcalc::izc1) {
              (&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1] =
                   (*(double *)(&eqcalc::dtdy + eqcalc::izc * 8) *
                    (double)(&eqcalc::dbdy)[eqcalc::izc1] +
                   (double)(&eqcalc::dbdy)[eqcalc::izc] *
                   *(double *)(&eqcalc::dtdy + eqcalc::izc1 * 8)) * _rbdgt +
                   *(double *)(&eqcalc::dtdy + eqcalc::izc * 8) * _rlbgt *
                   *(double *)(&eqcalc::dtdy + eqcalc::izc1 * 8) +
                   (double)(&eqcalc::dbdy)[eqcalc::izc] * _rbbtg *
                   (double)(&eqcalc::dbdy)[eqcalc::izc1] +
                   (double)(&_rmat)[eqcalc::izc * 0x15e + eqcalc::izc1];
            }
          }
        }
      }
    }
  }
  for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
    eqcalc::izm1 = *(int *)(eqcalc::j * 4 + 0x186da78);
    eqcalc::izm2 = *(int *)(&eqcalc::izun + eqcalc::j * 4);
    if (((_nsc < 3) || (7 < _nsc)) || (eqcalc::izm1 != 0)) {
      (&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] =
           (double)(&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] -
           *(double *)(eqcalc::j * 0x100 + 0x1525038);
    }
    if (eqcalc::izm2 != 0) {
      (&_rmat)[eqcalc::izm2 * 0x15e + *(int *)(eqcalc::j * 4 + 0x186daf0)] = 0x3ff0000000000000;
      (&_rmat)[eqcalc::izm2 * 0x15e + eqcalc::neq1] =
           *(double *)(&_rmy + eqcalc::j * 8) - *(double *)(&_cmy + eqcalc::j * 8);
      eqcalc::n1 = *(int *)(&_lmy + eqcalc::j * 4);
      if (eqcalc::n1 != 0) {
        for (eqcalc::n = 1; eqcalc::n <= _nt; eqcalc::n = eqcalc::n + 1) {
          (&_rmat)[eqcalc::izm2 * 0x15e + eqcalc::neq1] =
               (double)(&_rmat)[eqcalc::izm2 * 0x15e + eqcalc::neq1] -
               *(double *)(&_coeff + (eqcalc::n1 * 7 + eqcalc::n) * 8) *
               *(double *)(eqcalc::n * 8 + 0xb2ab18);
        }
        local_18 = 0;
        refsp(&eqcalc::gr,&local_18,&eqcalc::n1);
        (&_rmat)[eqcalc::izm2 * 0x15e + eqcalc::neq1] =
             (double)(&_rmat)[eqcalc::izm2 * 0x15e + eqcalc::neq1] - _DAT_018738e8;
        (&_rmat)[eqcalc::izm2 * 0x15e + *(int *)(eqcalc::j * 4 + 0x186daf0)] = 0x3ff0000000000000;
      }
    }
  }
  if (eqcalc::izud != 0) {
    eqcalc::izp1 = DAT_01524444;
    (&_rmat)[DAT_01524444 * 0x15e + eqcalc::neq1] =
         (double)(&_rmat)[DAT_01524444 * 0x15e + eqcalc::neq1] + __gdf;
    (&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izud] =
         (double)(&_rmat)[eqcalc::izp1 * 0x15e + eqcalc::izud] + 1.0;
  }
  if ((eqcalc::idim < 4) && (*param_1 < 2)) {
    if (eqcalc::idim != 2) {
      eqcalc::nq = _npha + _ncomp + eqcalc::nsu;
      eqcalc::nq1 = eqcalc::nq + 1;
      for (eqcalc::i = 1; eqcalc::i <= eqcalc::nq; eqcalc::i = eqcalc::i + 1) {
        for (eqcalc::j = 1; eqcalc::j <= eqcalc::nq1; eqcalc::j = eqcalc::j + 1) {
          *(undefined8 *)(&eqcalc::qmat + (eqcalc::i * 0x15e + eqcalc::j) * 8) = 0;
        }
      }
      for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
        for (eqcalc::j = 1; eqcalc::j <= eqcalc::nq; eqcalc::j = eqcalc::j + 1) {
          *(undefined8 *)(&eqcalc::rq + eqcalc::j * 8) = 0;
        }
        if (*(int *)(&DAT_01524440 + eqcalc::i * 4) != 0) {
          for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
            if (*(int *)(eqcalc::j * 4 + 0x186daf0) != 0) {
              *(undefined8 *)(&eqcalc::rq + eqcalc::j * 8) =
                   (&_rmat)[*(int *)(&DAT_01524440 + eqcalc::i * 4) * 0x15e +
                            *(int *)(eqcalc::j * 4 + 0x186daf0)];
            }
          }
          _rq1 = (double)(&_rmat)[*(int *)(&DAT_01524440 + eqcalc::i * 4) * 0x15e + eqcalc::neq1];
          for (eqcalc::j = 1; eqcalc::j <= eqcalc::nq; eqcalc::j = eqcalc::j + 1) {
            *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::nq1) * 8) =
                 *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::nq1) * 8) +
                 *(double *)(&eqcalc::rq + eqcalc::j * 8) * _rq1;
            for (eqcalc::k = 1; eqcalc::k <= eqcalc::nq; eqcalc::k = eqcalc::k + 1) {
              *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::k) * 8) =
                   *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::k) * 8) +
                   *(double *)(&eqcalc::rq + eqcalc::j * 8) *
                   *(double *)(&eqcalc::rq + eqcalc::k * 8);
            }
          }
        }
      }
      eqcalc::isp = 0;
      eqcalc::isu = 0;
      for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
        eqcalc::k = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28);
        eqcalc::k2 = eqcalc::k + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) +
                     -1;
        eqcalc::k1 = eqcalc::k;
        for (; eqcalc::k <= eqcalc::k2; eqcalc::k = eqcalc::k + 1) {
          eqcalc::isu = eqcalc::isu + 1;
          eqcalc::l = *(int *)(&DAT_0053ee68 + eqcalc::k * 0x1c);
          eqcalc::l2 = eqcalc::l + *(int *)(&DAT_0053ee64 + eqcalc::k * 0x1c) + -1;
          eqcalc::l1 = eqcalc::l;
          for (; eqcalc::l <= eqcalc::l2; eqcalc::l = eqcalc::l + 1) {
            eqcalc::isp = eqcalc::isp + 1;
            if (0 < *(int *)(&_izuc + eqcalc::isp * 4)) {
              for (eqcalc::n = 1; eqcalc::n <= eqcalc::nq; eqcalc::n = eqcalc::n + 1) {
                *(undefined8 *)(&eqcalc::rq + eqcalc::n * 8) = 0;
              }
              _rq1 = (double)(&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e + eqcalc::neq1];
              for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
                if (*(int *)(eqcalc::j * 4 + 0x186daf0) != 0) {
                  *(undefined8 *)(&eqcalc::rq + eqcalc::j * 8) =
                       (&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e +
                                *(int *)(eqcalc::j * 4 + 0x186daf0)];
                }
              }
              if (*(int *)(&eqcalc::izue + eqcalc::i * 4) != 0) {
                *(undefined8 *)(&eqcalc::rq + (_ncomp + eqcalc::i) * 8) =
                     (&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e +
                              *(int *)(&eqcalc::izue + eqcalc::i * 4)];
              }
              if (*(int *)(&eqcalc::izul + eqcalc::isu * 4) != 0) {
                *(undefined8 *)(&eqcalc::rq + (eqcalc::isu + _npha + _ncomp) * 8) =
                     (&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e +
                              *(int *)(&eqcalc::izul + eqcalc::isu * 4)];
              }
              for (eqcalc::j = 1; eqcalc::j <= eqcalc::nq; eqcalc::j = eqcalc::j + 1) {
                *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::nq1) * 8) =
                     *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::nq1) * 8) +
                     *(double *)(&eqcalc::rq + eqcalc::j * 8) * _rq1;
                for (eqcalc::n = 1; eqcalc::n <= eqcalc::nq; eqcalc::n = eqcalc::n + 1) {
                  *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::n) * 8) =
                       *(double *)(&eqcalc::qmat + (eqcalc::j * 0x15e + eqcalc::n) * 8) +
                       *(double *)(&eqcalc::rq + eqcalc::j * 8) *
                       *(double *)(&eqcalc::rq + eqcalc::n * 8);
                }
              }
            }
          }
        }
      }
      eqcalc::itest1 = 0;
      lingld(eqcalc::ndim3,eqcalc::ndim4,&eqcalc::qmat,&eqcalc::rq,&eqcalc::nq,&eqcalc::itest1);
      for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
        *(double *)(&_rmy + eqcalc::j * 8) = -*(double *)(&eqcalc::rq + eqcalc::j * 8);
      }
      for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
        *(double *)(&eqcalc::elambd + eqcalc::i * 8) =
             -*(double *)(&eqcalc::rq + (eqcalc::i + _ncomp) * 8);
      }
      for (eqcalc::n = 1; eqcalc::n <= eqcalc::nsu; eqcalc::n = eqcalc::n + 1) {
        *(double *)(&eqcalc::slambd + eqcalc::n * 8) =
             -*(double *)(&eqcalc::rq + (eqcalc::n + _npha + _ncomp) * 8);
      }
      eqcalc::isu = 0;
      eqcalc::isp = 0;
      for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
        eqcalc::k = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28);
        eqcalc::k2 = eqcalc::k + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) +
                     -1;
        eqcalc::k1 = eqcalc::k;
        for (; eqcalc::k <= eqcalc::k2; eqcalc::k = eqcalc::k + 1) {
          eqcalc::isu = eqcalc::isu + 1;
          eqcalc::l = *(int *)(&DAT_0053ee68 + eqcalc::k * 0x1c);
          eqcalc::l2 = eqcalc::l + *(int *)(&DAT_0053ee64 + eqcalc::k * 0x1c) + -1;
          eqcalc::l1 = eqcalc::l;
          for (; eqcalc::l <= eqcalc::l2; eqcalc::l = eqcalc::l + 1) {
            eqcalc::isp = eqcalc::isp + 1;
            if (0 < *(int *)(&_izuc + eqcalc::isp * 4)) {
              if (*(int *)(&eqcalc::izul + eqcalc::isu * 4) != 0) {
                (&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e + eqcalc::neq1] =
                     (double)(&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e + eqcalc::neq1] +
                     *(double *)(&eqcalc::slambd + eqcalc::isu * 8);
              }
              if (*(int *)(&eqcalc::izue + eqcalc::i * 4) != 0) {
                (&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e + eqcalc::neq1] =
                     (double)(&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e + eqcalc::neq1] +
                     (double)*(int *)(&DAT_00ffe738 + eqcalc::l * 0x7c) *
                     *(double *)(&eqcalc::elambd + eqcalc::i * 8) *
                     *(double *)(&_asubl + eqcalc::k * 8);
              }
            }
            for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
              if (*(int *)(eqcalc::j * 4 + 0x186daf0) != 0) {
                _add = (double)*(int *)(&_istch +
                                       (eqcalc::l * 0x1f + *(int *)(&_jcomp + eqcalc::j * 4)) * 4) *
                       *(double *)(&_asubl + eqcalc::k * 8) * *(double *)(&_rmy + eqcalc::j * 8);
                if (0 < *(int *)(&_izuc + eqcalc::isp * 4)) {
                  (&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e + eqcalc::neq1] =
                       (double)(&_rmat)[*(int *)(&_izuc + eqcalc::isp * 4) * 0x15e + eqcalc::neq1] -
                       _add;
                }
                if ((*(int *)(&DAT_01524440 + eqcalc::i * 4) != 0) &&
                   ((&_rmat)[*(int *)(&DAT_01524440 + eqcalc::i * 4) * 0x15e + eqcalc::neq1] =
                         (double)(&_rmat)[*(int *)(&DAT_01524440 + eqcalc::i * 4) * 0x15e +
                                          eqcalc::neq1] -
                         *(double *)(&_conc + eqcalc::isp * 8) * _add,
                   0 < *(int *)(&_izuc + eqcalc::isp * 4))) {
                  (&_rmat)[*(int *)(&DAT_01524440 + eqcalc::i * 4) * 0x15e +
                           *(int *)(&_izuc + eqcalc::isp * 4)] =
                       (double)(&_rmat)[*(int *)(&DAT_01524440 + eqcalc::i * 4) * 0x15e +
                                        *(int *)(&_izuc + eqcalc::isp * 4)] - _add;
                }
              }
            }
          }
        }
      }
      for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
        eqcalc::izm1 = *(int *)(&eqcalc::izun + eqcalc::j * 4);
        if (eqcalc::izm1 != 0) {
          (&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] =
               (double)(&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] +
               *(double *)(&_rmy + eqcalc::j * 8);
        }
      }
    }
    if (eqcalc::idim != 3) {
      eqcalc::nq = _npha;
      eqcalc::nq1 = _npha + 1;
      for (eqcalc::i = 1; eqcalc::i <= eqcalc::nq; eqcalc::i = eqcalc::i + 1) {
        for (eqcalc::j = 1; eqcalc::j <= eqcalc::nq1; eqcalc::j = eqcalc::j + 1) {
          *(undefined8 *)(&eqcalc::qmat + (eqcalc::i * 0x15e + eqcalc::j) * 8) = 0;
        }
      }
      for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
        if (*(int *)(eqcalc::j * 4 + 0x186da78) != 0) {
          eqcalc::k = 0;
          for (eqcalc::i = 1; eqcalc::i < 0x1f; eqcalc::i = eqcalc::i + 1) {
            *(undefined8 *)(&eqcalc::rq + eqcalc::i * 8) = 0;
            if (*(int *)(eqcalc::i * 4 + 0x15244c0) != 0) {
              eqcalc::k = eqcalc::k + 1;
              *(undefined8 *)(&eqcalc::rq + eqcalc::k * 8) =
                   (&_rmat)[*(int *)(eqcalc::j * 4 + 0x186da78) * 0x15e +
                            *(int *)(eqcalc::i * 4 + 0x15244c0)];
            }
          }
          _rq1 = (double)(&_rmat)[*(int *)(eqcalc::j * 4 + 0x186da78) * 0x15e + eqcalc::neq1];
          for (eqcalc::i = 1; eqcalc::i <= eqcalc::nq; eqcalc::i = eqcalc::i + 1) {
            *(double *)(&eqcalc::qmat + (eqcalc::i * 0x15e + eqcalc::nq1) * 8) =
                 *(double *)(&eqcalc::qmat + (eqcalc::i * 0x15e + eqcalc::nq1) * 8) +
                 *(double *)(&eqcalc::rq + eqcalc::i * 8) * _rq1;
            for (eqcalc::k = 1; eqcalc::k <= eqcalc::nq; eqcalc::k = eqcalc::k + 1) {
              *(double *)(&eqcalc::qmat + (eqcalc::i * 0x15e + eqcalc::k) * 8) =
                   *(double *)(&eqcalc::qmat + (eqcalc::i * 0x15e + eqcalc::k) * 8) +
                   *(double *)(&eqcalc::rq + eqcalc::i * 8) *
                   *(double *)(&eqcalc::rq + eqcalc::k * 8);
            }
          }
        }
      }
      eqcalc::itest1 = 0;
      lingld(eqcalc::ndim3,eqcalc::ndim4,&eqcalc::qmat,&eqcalc::rq,&eqcalc::nq,&eqcalc::itest1);
      eqcalc::k = 0;
      for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
        if (*(int *)(eqcalc::i * 4 + 0x15244c0) != 0) {
          eqcalc::k = eqcalc::k + 1;
          *(double *)(&_aphas + eqcalc::i * 8) = -*(double *)(&eqcalc::rq + eqcalc::k * 8);
        }
      }
      for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
        eqcalc::izm1 = *(int *)(eqcalc::j * 4 + 0x186da78);
        if (eqcalc::izm1 != 0) {
          eqcalc::isp = 0;
          for (eqcalc::i = 1; eqcalc::i <= eqcalc::nq; eqcalc::i = eqcalc::i + 1) {
            eqcalc::k = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28);
            eqcalc::k2 = eqcalc::k +
                         *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + eqcalc::i * 4) * 0x28) + -1;
            eqcalc::k1 = eqcalc::k;
            for (; eqcalc::k <= eqcalc::k2; eqcalc::k = eqcalc::k + 1) {
              _add = *(double *)(&_aphas + eqcalc::i * 8) * *(double *)(&_asubl + eqcalc::k * 8);
              eqcalc::l = *(int *)(&DAT_0053ee68 + eqcalc::k * 0x1c);
              eqcalc::l2 = eqcalc::l + *(int *)(&DAT_0053ee64 + eqcalc::k * 0x1c) + -1;
              eqcalc::l1 = eqcalc::l;
              for (; eqcalc::l <= eqcalc::l2; eqcalc::l = eqcalc::l + 1) {
                eqcalc::isp = eqcalc::isp + 1;
                (&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] =
                     (double)(&_rmat)[eqcalc::izm1 * 0x15e + eqcalc::neq1] +
                     (double)*(int *)(&_istch +
                                     (eqcalc::l * 0x1f + *(int *)(&_jcomp + eqcalc::j * 4)) * 4) *
                     *(double *)(&_conc + eqcalc::isp * 8) * _add;
                if (0 < *(int *)(&_izuc + eqcalc::isp * 4)) {
                  (&_rmat)[eqcalc::izm1 * 0x15e + *(int *)(&_izuc + eqcalc::isp * 4)] =
                       (double)(&_rmat)[eqcalc::izm1 * 0x15e + *(int *)(&_izuc + eqcalc::isp * 4)] +
                       (double)*(int *)(&_istch +
                                       (eqcalc::l * 0x1f + *(int *)(&_jcomp + eqcalc::j * 4)) * 4) *
                       _add;
                }
              }
            }
          }
        }
      }
    }
  }
  if (((_e < 1.0) && (eqcalc::i1 == 0)) || (eqcalc::idim == 6)) {
LAB_0044bc81:
    if (1999 < *param_1) {
      return 0;
    }
    if (eqcalc::n == 0) {
      *param_1 = *param_1 + 200;
      return 0;
    }
    return 0;
  }
  eqcalc::itest1 = 0;
  cpu_time(&eqcalc::time_begin);
  lingld(eqcalc::ndim1,eqcalc::ndim2,&_rmat,&eqcalc::corr,&_neq,&eqcalc::itest1);
  cpu_time();
  __delta_time_eqcalc = __delta_time_eqcalc + (_time_end - _time_begin);
  eqcalc::i1 = 0;
  do {
    _e = 0.0;
    eqcalc::itest1 = 0;
    for (eqcalc::l = 1; eqcalc::l <= _nsp; eqcalc::l = eqcalc::l + 1) {
      eqcalc::n = *(int *)(&_izuc + eqcalc::l * 4);
      if (0 < eqcalc::n) {
        *(double *)(&_conc + eqcalc::l * 8) =
             *(double *)(&_conc + eqcalc::l * 8) - (double)(&eqcalc::corr)[eqcalc::n];
        if (*(double *)(&_conc + eqcalc::l * 8) <= __conc_cutoff) {
          eqcalc::itest1 = 1;
        }
        if (1e-05 <= *(double *)(&_conc + eqcalc::l * 8)) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044a905;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044a905:
            fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
            _e = (double)((float10)_e + (float10)1000000000000.0 * fVar2);
          }
        }
        if ((*(double *)(&_conc + eqcalc::l * 8) < 1e-05) &&
           (1e-10 <= *(double *)(&_conc + eqcalc::l * 8))) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-25 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044a9c6;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-25) {
LAB_0044a9c6:
            fVar2 = (float10)power((double)(&eqcalc::corr)[eqcalc::n] /
                                   *(double *)(&_conc + eqcalc::l * 8),2);
            _e = (double)((float10)_e + (float10)1000000.0 * fVar2);
          }
        }
        if ((*(double *)(&_conc + eqcalc::l * 8) < 1e-10) &&
           (1e-20 <= *(double *)(&_conc + eqcalc::l * 8))) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-35 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044aa94;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-35) {
LAB_0044aa94:
            fVar2 = (float10)power((double)(&eqcalc::corr)[eqcalc::n] /
                                   *(double *)(&_conc + eqcalc::l * 8),2);
            _e = (double)((float10)_e + (float10)10000.0 * fVar2);
          }
        }
        if ((*(double *)(&_conc + eqcalc::l * 8) < 1e-20) &&
           (1e-50 <= *(double *)(&_conc + eqcalc::l * 8))) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-56 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044ab62;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-56) {
LAB_0044ab62:
            fVar2 = (float10)power((double)(&eqcalc::corr)[eqcalc::n] /
                                   *(double *)(&_conc + eqcalc::l * 8),2);
            _e = (double)((float10)_e + (float10)100.0 * fVar2);
          }
        }
      }
    }
    for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
      eqcalc::n = *(int *)(&eqcalc::izue + eqcalc::i * 4);
      if (eqcalc::n != 0) {
        *(double *)(&eqcalc::elambd + eqcalc::i * 8) =
             *(double *)(&eqcalc::elambd + eqcalc::i * 8) - (double)(&eqcalc::corr)[eqcalc::n];
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044ac5c;
        }
        else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044ac5c:
          fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
          _e = (double)((float10)_e + fVar2);
        }
      }
    }
    for (eqcalc::k = 1; eqcalc::k <= eqcalc::nsu; eqcalc::k = eqcalc::k + 1) {
      eqcalc::n = *(int *)(&eqcalc::izul + eqcalc::k * 4);
      if (eqcalc::n != 0) {
        *(double *)(&eqcalc::slambd + eqcalc::k * 8) =
             *(double *)(&eqcalc::slambd + eqcalc::k * 8) - (double)(&eqcalc::corr)[eqcalc::n];
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044ad41;
        }
        else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044ad41:
          fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
          _e = (double)((float10)_e + fVar2);
        }
      }
    }
    for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
      eqcalc::n = *(int *)(eqcalc::j * 4 + 0x186daf0);
      if (eqcalc::n != 0) {
        *(double *)(&_rmy + eqcalc::j * 8) =
             *(double *)(&_rmy + eqcalc::j * 8) - (double)(&eqcalc::corr)[eqcalc::n];
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044ae26;
        }
        else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044ae26:
          fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
          _e = (double)((float10)_e + fVar2);
        }
      }
    }
    if (_izut != 0) {
      __t = __t - (double)(&eqcalc::corr)[_izut];
      if (0.0 <= (double)(&eqcalc::corr)[_izut]) {
        if (1e-16 < (double)(&eqcalc::corr)[_izut]) goto LAB_0044aed1;
      }
      else if ((double)(&eqcalc::corr)[_izut] < -1e-16) {
LAB_0044aed1:
        fVar2 = (float10)power((&eqcalc::corr)[_izut],2);
        _e = (double)((float10)_e + (float10)1000.0 * fVar2);
      }
      if (__t <= 1.0) {
        eqcalc::itest1 = 1;
      }
    }
    if (eqcalc::izpp != 0) {
      __pln = __pln - (double)(&eqcalc::corr)[eqcalc::izpp];
      if (0.0 <= (double)(&eqcalc::corr)[eqcalc::izpp]) {
        if (1e-18 < (double)(&eqcalc::corr)[eqcalc::izpp]) goto LAB_0044af94;
      }
      else if ((double)(&eqcalc::corr)[eqcalc::izpp] < -1e-18) {
LAB_0044af94:
        fVar2 = (float10)power((&eqcalc::corr)[eqcalc::izpp],2);
        _e = (double)((float10)_e + (float10)1000000.0 * fVar2);
      }
    }
    for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
      eqcalc::n = *(int *)(eqcalc::i * 4 + 0x15244c0);
      if (eqcalc::n != 0) {
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          dVar1 = (double)(&eqcalc::corr)[eqcalc::n];
        }
        else {
          dVar1 = -(double)(&eqcalc::corr)[eqcalc::n];
        }
        if (dVar1 < eqcalc::aphas_corr_limit) {
          *(double *)(&_aphas + eqcalc::i * 8) =
               *(double *)(&_aphas + eqcalc::i * 8) - (double)(&eqcalc::corr)[eqcalc::n];
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-20 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b0cd;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-20) {
LAB_0044b0cd:
            fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
            _e = (double)((float10)_e + (float10)1000000000000.0 * fVar2);
          }
        }
      }
    }
    if (eqcalc::izud != 0) {
      __gdf = __gdf - (double)(&eqcalc::corr)[eqcalc::izud];
      if (0.0 <= (double)(&eqcalc::corr)[eqcalc::izud]) {
        if (1e-15 < (double)(&eqcalc::corr)[eqcalc::izud]) goto LAB_0044b180;
      }
      else if ((double)(&eqcalc::corr)[eqcalc::izud] < -1e-15) {
LAB_0044b180:
        fVar2 = (float10)power((&eqcalc::corr)[eqcalc::izud],2);
        _e = (double)((float10)_e + fVar2);
      }
    }
    if (eqcalc::itest1 == 0) goto LAB_00446106;
    eqcalc::i1 = eqcalc::i1 + 1;
    _e = 0.0;
    for (eqcalc::l = 1; eqcalc::l <= _nsp; eqcalc::l = eqcalc::l + 1) {
      eqcalc::n = *(int *)(&_izuc + eqcalc::l * 4);
      if (0 < eqcalc::n) {
        *(double *)(&_conc + eqcalc::l * 8) =
             *(double *)(&_conc + eqcalc::l * 8) + (double)(&eqcalc::corr)[eqcalc::n];
        if (1e-05 <= *(double *)(&_conc + eqcalc::l * 8)) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b296;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044b296:
            fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
            _e = (double)((float10)_e + (float10)1000000000000.0 * fVar2);
          }
        }
        if ((*(double *)(&_conc + eqcalc::l * 8) < 1e-05) &&
           (1e-10 <= *(double *)(&_conc + eqcalc::l * 8))) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-25 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b357;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-25) {
LAB_0044b357:
            fVar2 = (float10)power((double)(&eqcalc::corr)[eqcalc::n] /
                                   *(double *)(&_conc + eqcalc::l * 8),2);
            _e = (double)((float10)_e + (float10)1000000.0 * fVar2);
          }
        }
        if ((*(double *)(&_conc + eqcalc::l * 8) < 1e-10) &&
           (1e-20 <= *(double *)(&_conc + eqcalc::l * 8))) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-35 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b425;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-35) {
LAB_0044b425:
            fVar2 = (float10)power((double)(&eqcalc::corr)[eqcalc::n] /
                                   *(double *)(&_conc + eqcalc::l * 8),2);
            _e = (double)((float10)_e + (float10)10000.0 * fVar2);
          }
        }
        if ((*(double *)(&_conc + eqcalc::l * 8) < 1e-20) &&
           (1e-50 <= *(double *)(&_conc + eqcalc::l * 8))) {
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-56 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b4f3;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-56) {
LAB_0044b4f3:
            fVar2 = (float10)power((double)(&eqcalc::corr)[eqcalc::n] /
                                   *(double *)(&_conc + eqcalc::l * 8),2);
            _e = (double)((float10)_e + (float10)100.0 * fVar2);
          }
        }
        (&eqcalc::corr)[eqcalc::n] = (double)(&eqcalc::corr)[eqcalc::n] / 2.0;
      }
    }
    for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
      eqcalc::n = *(int *)(&eqcalc::izue + eqcalc::i * 4);
      if (eqcalc::n != 0) {
        *(double *)(&eqcalc::elambd + eqcalc::i * 8) =
             *(double *)(&eqcalc::elambd + eqcalc::i * 8) + (double)(&eqcalc::corr)[eqcalc::n];
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b60e;
        }
        else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044b60e:
          fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
          _e = (double)((float10)_e + fVar2);
        }
        (&eqcalc::corr)[eqcalc::n] = (double)(&eqcalc::corr)[eqcalc::n] / 2.0;
      }
    }
    for (eqcalc::k = 1; eqcalc::k <= eqcalc::nsu; eqcalc::k = eqcalc::k + 1) {
      eqcalc::n = *(int *)(&eqcalc::izul + eqcalc::k * 4);
      if (eqcalc::n != 0) {
        *(double *)(&eqcalc::slambd + eqcalc::k * 8) =
             *(double *)(&eqcalc::slambd + eqcalc::k * 8) + (double)(&eqcalc::corr)[eqcalc::n];
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b714;
        }
        else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044b714:
          fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
          _e = (double)((float10)_e + fVar2);
        }
        (&eqcalc::corr)[eqcalc::n] = (double)(&eqcalc::corr)[eqcalc::n] / 2.0;
      }
    }
    for (eqcalc::j = 1; eqcalc::j <= _ncomp; eqcalc::j = eqcalc::j + 1) {
      eqcalc::n = *(int *)(eqcalc::j * 4 + 0x186daf0);
      if (eqcalc::n != 0) {
        *(double *)(&_rmy + eqcalc::j * 8) =
             *(double *)(&_rmy + eqcalc::j * 8) + (double)(&eqcalc::corr)[eqcalc::n];
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          if (1e-15 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044b81a;
        }
        else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-15) {
LAB_0044b81a:
          fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
          _e = (double)((float10)_e + fVar2);
        }
        (&eqcalc::corr)[eqcalc::n] = (double)(&eqcalc::corr)[eqcalc::n] / 2.0;
      }
    }
    if (_izut != 0) {
      __t = __t + (double)(&eqcalc::corr)[_izut];
      if (0.0 <= (double)(&eqcalc::corr)[_izut]) {
        if (1e-16 < (double)(&eqcalc::corr)[_izut]) goto LAB_0044b8e6;
      }
      else if ((double)(&eqcalc::corr)[_izut] < -1e-16) {
LAB_0044b8e6:
        fVar2 = (float10)power((&eqcalc::corr)[_izut],2);
        _e = (double)((float10)_e + (float10)1000.0 * fVar2);
      }
      (&eqcalc::corr)[_izut] = (double)(&eqcalc::corr)[_izut] / 2.0;
    }
    if (eqcalc::izpp != 0) {
      __pln = __pln + (double)(&eqcalc::corr)[eqcalc::izpp];
      if (0.0 <= (double)(&eqcalc::corr)[eqcalc::izpp]) {
        if (1e-18 < (double)(&eqcalc::corr)[eqcalc::izpp]) goto LAB_0044b9af;
      }
      else if ((double)(&eqcalc::corr)[eqcalc::izpp] < -1e-18) {
LAB_0044b9af:
        fVar2 = (float10)power((&eqcalc::corr)[eqcalc::izpp],2);
        _e = (double)((float10)_e + (float10)1000000.0 * fVar2);
      }
      (&eqcalc::corr)[eqcalc::izpp] = (double)(&eqcalc::corr)[eqcalc::izpp] / 2.0;
    }
    for (eqcalc::i = 1; eqcalc::i <= _npha; eqcalc::i = eqcalc::i + 1) {
      eqcalc::n = *(int *)(eqcalc::i * 4 + 0x15244c0);
      if (eqcalc::n != 0) {
        if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
          dVar1 = (double)(&eqcalc::corr)[eqcalc::n];
        }
        else {
          dVar1 = -(double)(&eqcalc::corr)[eqcalc::n];
        }
        if (dVar1 < eqcalc::aphas_corr_limit) {
          *(double *)(&_aphas + eqcalc::i * 8) =
               *(double *)(&_aphas + eqcalc::i * 8) + (double)(&eqcalc::corr)[eqcalc::n];
          if (0.0 <= (double)(&eqcalc::corr)[eqcalc::n]) {
            if (1e-20 < (double)(&eqcalc::corr)[eqcalc::n]) goto LAB_0044bb09;
          }
          else if ((double)(&eqcalc::corr)[eqcalc::n] < -1e-20) {
LAB_0044bb09:
            fVar2 = (float10)power((&eqcalc::corr)[eqcalc::n],2);
            _e = (double)((float10)_e + (float10)1000000000000.0 * fVar2);
          }
          (&eqcalc::corr)[eqcalc::n] = (double)(&eqcalc::corr)[eqcalc::n] / 2.0;
        }
        else {
          _e = _e + 1.0;
        }
      }
    }
    if (eqcalc::izud != 0) {
      __gdf = __gdf + (double)(&eqcalc::corr)[eqcalc::izud];
      if (0.0 <= (double)(&eqcalc::corr)[eqcalc::izud]) {
        if (1e-15 < (double)(&eqcalc::corr)[eqcalc::izud]) goto LAB_0044bbef;
      }
      else if ((double)(&eqcalc::corr)[eqcalc::izud] < -1e-15) {
LAB_0044bbef:
        fVar2 = (float10)power((&eqcalc::corr)[eqcalc::izud],2);
        _e = (double)((float10)_e + fVar2);
      }
      (&eqcalc::corr)[eqcalc::izud] = (double)(&eqcalc::corr)[eqcalc::izud] / 2.0;
    }
    if (_e <= 1e-08) {
      *param_1 = eqcalc::i1 * 2000 + *param_1;
      goto LAB_0044bc81;
    }
    local_10 = local_10 + 1;
    if (200 < local_10) {
      return 0;
    }
  } while( true );
code_r0x00446162:
  if ((_npha != 1) || (eqcalc::ie != 1)) {
    *param_1 = *param_1 + 0x3c1;
    return 0;
  }
  eqcalc::idim = 6;
  eqcalc::ie = _ncomp;
  goto LAB_0044503a;
}


// rea decompile_all
// name: set
// address: 0x46199e
// body: available
// range: 0x46199e-0x46263b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* set */

undefined4 __cdecl set(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  float10 fVar4;
  undefined8 *puVar5;
  undefined4 *puVar6;
  double dVar7;
  undefined4 uVar8;
  int iVar9;
  undefined4 uVar10;
  double local_244;
  double local_23c;
  int local_230;
  double local_22c;
  int local_220;
  int local_21c;
  undefined8 local_214;
  double local_20c;
  undefined1 local_1fd;
  undefined8 local_1fc [30];
  undefined8 local_10c [30];
  undefined4 local_18;
  int local_14;
  int local_10;
  
  local_1fd = 0x4f;
  open_close(0x4f,_typflg);
  __t = __tstart;
  __tstart_original = __tstart;
  if ((((_typflg == 1) || (_typflg == 3)) || (_typflg == 6)) || ((_typflg == 7 || (_typflg == 8))))
  {
    local_20c = ABS((__tstart - __tend) / __tstepsz);
    fVar4 = (float10)floor(local_20c);
    local_22c = (double)fVar4 - local_20c;
    fVar4 = (float10)floor(local_20c);
    if (fVar4 - (float10)local_20c < (float10)0) {
      local_22c = -local_22c;
    }
    fVar4 = (float10)ceil(local_20c);
    if ((float10)0 <= fVar4 - (float10)local_20c) {
      fVar4 = (float10)ceil(local_20c);
      if (fVar4 - (float10)local_20c <= (float10)local_22c) goto LAB_00461b1e;
LAB_00461ae4:
      fVar4 = (float10)floor(local_20c);
    }
    else {
      fVar4 = (float10)ceil(local_20c);
      if ((float10)local_22c < -(fVar4 - (float10)local_20c)) goto LAB_00461ae4;
LAB_00461b1e:
      fVar4 = (float10)ceil(local_20c);
    }
    local_220 = (int)ROUND(fVar4);
    _nos_steps_t = local_220 + 1;
  }
  if (_typflg != 0xb) goto LAB_00461d7e;
  if (0.0 <= (__tstart - __tend) / __tstepsz) {
    dVar7 = (__tstart - __tend) / __tstepsz;
  }
  else {
    dVar7 = -((__tstart - __tend) / __tstepsz);
  }
  local_230 = (int)ROUND(dVar7);
  local_23c = (__tstart - __tend) / __tstepsz;
  if ((__tstart - __tend) / __tstepsz < 0.0) {
    local_23c = -local_23c;
  }
  if (0.0 <= (__tstart - __tend) / __tstepsz) {
    dVar7 = (__tstart - __tend) / __tstepsz;
  }
  else {
    dVar7 = -((__tstart - __tend) / __tstepsz);
  }
  local_21c = (int)ROUND(dVar7);
  local_244 = local_23c - (double)local_21c;
  local_20c = local_244;
  if (0.0 <= local_244) {
    if (1e-06 < local_244) goto LAB_00461d50;
  }
  else if (local_244 < -1e-06) {
LAB_00461d50:
    _nos_steps_t = local_230 + 2;
    __tend_virtual = (double)_nos_steps_t * __tstepsz + __tstart;
    _step_correct = 1;
    goto LAB_00461d7e;
  }
  _nos_steps_t = local_230 + 1;
LAB_00461d7e:
  for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
    *(undefined8 *)(&_xstart + local_14 * 8) = *(undefined8 *)(&_x_in + local_14 * 8);
    *(undefined8 *)(&_xfinish + local_14 * 8) = *(undefined8 *)(&_x_end + local_14 * 8);
    *(double *)(&_xstepsz + local_14 * 8) =
         (*(double *)(&_xfinish + local_14 * 8) - *(double *)(&_xstart + local_14 * 8)) /
         (double)(_nos_steps_x + -1);
  }
  if (_comp_unit == 1) {
    convert_at_wt(local_10c,&_x_in,&_elem_name_in,_ncomp,1);
    for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
      *(undefined8 *)(&_xstart + local_14 * 8) = local_10c[local_14];
    }
  }
  local_18 = 0;
  uVar10 = 0;
  iVar9 = _ncomp;
  convert_at_wt(&_xstart,local_1fc,&_elem_name_in,_ncomp,0);
  __original_weight_alloy = __total_weight;
  _ncomp2 = _ncomp;
  for (local_14 = 1; iVar1 = local_14, local_14 <= _ncomp2; local_14 = local_14 + 1) {
    *(undefined8 *)(&_alloy + *(int *)(&_jcomp + local_14 * 4) * 8) =
         *(undefined8 *)(&_xstart + local_14 * 8);
    *(undefined4 *)(&_jcomp2 + local_14 * 4) = *(undefined4 *)(&_jcomp + local_14 * 4);
    iVar2 = strlen((&_elem_name_in)[local_14]);
    uVar3 = malloc(iVar2 + 1);
    *(undefined4 *)(&_elem_name_in2 + iVar1 * 4) = uVar3;
    strcpy();
  }
  _npha2 = _npha;
  for (local_14 = 1; local_14 <= _npha2; local_14 = local_14 + 1) {
    *(undefined4 *)(&_jpha2 + local_14 * 4) = *(undefined4 *)(&_jpha + local_14 * 4);
    (&_phapre)[local_14] = 0;
  }
  defpha();
  for (local_14 = 1; local_14 <= _npha2; local_14 = local_14 + 1) {
    if ((&_phapre)[local_14] != -2) {
      if (*(int *)(&_pripha + local_14 * 4) == 1) {
        local_10 = -local_14;
      }
      else {
        local_10 = local_14;
      }
      ingues();
    }
  }
  local_214 = 0x3fb999999999999a;
  uVar3 = DAT_004c73c4;
  fprintf(_stream,"#I HEADER = %s",DAT_004c73c4);
  dVar7 = (double)CONCAT44(iVar9,uVar3);
  for (local_14 = 2; uVar3 = (undefined4)((ulonglong)dVar7 >> 0x20), local_14 <= _ncomp;
      local_14 = local_14 + 1) {
    fVar4 = (float10)modf(*(double *)(&_x_in + local_14 * 8) * 1000.0,&local_214);
    local_20c = (double)fVar4;
    if ((local_20c <= 0.0001) || (0.99999 < local_20c)) {
      uVar10 = (&_elem_name_in)[local_14];
      dVar7 = *(double *)(&_x_in + local_14 * 8) * 100.0;
      fprintf(_stream,"-%3.1f%s",dVar7,uVar10);
    }
    else {
      fVar4 = (float10)modf(*(double *)(&_x_in + local_14 * 8) * 10000.0,&local_214);
      local_20c = (double)fVar4;
      if ((local_20c <= 0.0001) || (0.99999 < local_20c)) {
        uVar10 = (&_elem_name_in)[local_14];
        dVar7 = *(double *)(&_x_in + local_14 * 8) * 100.0;
        fprintf(_stream,"-%4.2f%s",dVar7,uVar10);
      }
      else {
        fVar4 = (float10)modf(*(double *)(&_x_in + local_14 * 8) * 100000.0,&local_214);
        local_20c = (double)fVar4;
        if ((local_20c <= 0.0001) || (0.99999 < local_20c)) {
          uVar10 = (&_elem_name_in)[local_14];
          dVar7 = *(double *)(&_x_in + local_14 * 8) * 100.0;
          fprintf(_stream,"-%5.3f%s",dVar7,uVar10);
        }
        else {
          fVar4 = (float10)modf(*(double *)(&_x_in + local_14 * 8) * 1000000.0,&local_214);
          local_20c = (double)fVar4;
          if ((local_20c <= 0.0001) || (0.99999 < local_20c)) {
            uVar10 = (&_elem_name_in)[local_14];
            dVar7 = *(double *)(&_x_in + local_14 * 8) * 100.0;
            fprintf(_stream,"-%6.4f%s",dVar7,uVar10);
          }
          else {
            fVar4 = (float10)modf(*(double *)(&_x_in + local_14 * 8) * 10000000.0,&local_214);
            local_20c = (double)fVar4;
            if ((local_20c <= 0.0001) || (0.99999 < local_20c)) {
              uVar10 = (&_elem_name_in)[local_14];
              dVar7 = *(double *)(&_x_in + local_14 * 8) * 100.0;
              fprintf(_stream,"-%7.5f%s",dVar7,uVar10);
            }
            else {
              puVar5 = &local_214;
              fVar4 = (float10)modf();
              dVar7 = (double)CONCAT44(uVar3,puVar5);
              local_20c = (double)fVar4;
              if ((local_20c <= 0.0001) || (0.99999 < local_20c)) {
                uVar10 = (&_elem_name_in)[local_14];
                dVar7 = *(double *)(&_x_in + local_14 * 8) * 100.0;
                fprintf(_stream,"-%8.6f%s",dVar7,uVar10);
              }
            }
          }
        }
      }
    }
  }
  if (_comp_unit == 0) {
    fprintf(_stream," at(%%)\n",dVar7,uVar10);
  }
  if (_comp_unit == 1) {
    fprintf(_stream," wt(%%)\n",dVar7,uVar10);
  }
  if ((_typflg == 0) || (_typflg == 5)) {
    fprintf(_stream,"#I STEP TYPE = NONE\n\n",SUB84(dVar7,0));
    print_subl_info();
    fprintf(_stream,"[Alloy composition - BEGIN]\n");
  }
  if ((_typflg == 1) || (_typflg == 0xb)) {
    fprintf(_stream,"#I STEP TYPE = TEMPERATURE\n\n");
    print_subl_info();
    fprintf(_stream,"[Alloy composition - BEGIN]\n");
  }
  uVar3 = (undefined4)((ulonglong)dVar7 >> 0x20);
  if (_typflg == 2) {
    fprintf(_stream,"#I STEP TYPE = COMPOSITION\n");
    fprintf(_stream,"#I Variable = %s\n",(&_elem_name_in)[_indx1]);
    uVar8 = (&_elem_name_in)[_indx2];
    fprintf(_stream,"#I Balance  = %s\n",uVar8);
    print_subl_info();
    dVar7 = (double)CONCAT44(uVar3,uVar8);
  }
  if (_typflg == 3) {
    fprintf(_stream,"#I STEP TYPE = SCHEIL-GULLIVER\n\n",SUB84(dVar7,0));
    print_subl_info();
    fprintf(_stream,"[Alloy composition - BEGIN]\n");
  }
  if (_typflg == 4) {
    fprintf(_stream,"#I STEP TYPE = RANDOM\n\n",SUB84(dVar7,0));
    print_subl_info();
  }
  if ((((_typflg == 0) || (_typflg == 1)) || (_typflg == 3)) || ((_typflg == 5 || (_typflg == 0xb)))
     ) {
    for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
      uVar8 = (undefined4)*(undefined8 *)(&_xstart + local_14 * 8);
      uVar10 = (undefined4)((ulonglong)*(undefined8 *)(&_xstart + local_14 * 8) >> 0x20);
      uVar3 = (&_elem_name_in)[local_14];
      fprintf(_stream,"X[%-2s] = %10.3e\n",uVar3,uVar8,uVar10);
      dVar7 = (double)CONCAT44(uVar8,uVar3);
    }
    fprintf(_stream,&DAT_004c3bb3,dVar7,uVar10);
    local_18 = 0;
    uVar10 = 0;
    puVar6 = &_elem_name_in;
    iVar9 = _ncomp;
    convert_at_wt(&_xstart,local_1fc,&_elem_name_in,_ncomp,0);
    for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
      iVar9 = (int)local_1fc[local_14];
      uVar10 = (undefined4)((ulonglong)local_1fc[local_14] >> 0x20);
      puVar6 = (undefined4 *)(&_elem_name_in)[local_14];
      fprintf(_stream,"W[%-2s] = %10.3e\n",puVar6,iVar9,uVar10);
    }
    fprintf(_stream,"[Alloy composition - END]\n",puVar6,iVar9,uVar10);
  }
  return 0;
}


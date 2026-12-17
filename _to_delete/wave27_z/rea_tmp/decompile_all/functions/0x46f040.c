// rea decompile_all
// name: ___gxx_personality_sj0
// address: 0x46f040
// body: available
// range: 0x46f040-0x46f1f8 inclusive
// range: 0x46f200-0x46f2ea inclusive
// range: 0x46f2f0-0x46f37b inclusive
// range: 0x46f380-0x46f41c inclusive
// range: 0x46f420-0x46f580 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46f4fa to 0x4726c0 std::terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x46f562 to 0x472660 __cxxabiv1::__terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x46f57c to 0x4726c0 std::terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
___gxx_personality_sj0
          (int param_1,uint param_2,int param_3,int param_4,int param_5,_Unwind_Context *param_6)

{
  _func_void *p_Var1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  uchar extraout_CL;
  uchar extraout_CL_00;
  uchar *puVar9;
  lsda_header_info *plVar10;
  uchar *extraout_ECX;
  uchar *extraout_ECX_00;
  uchar *extraout_ECX_01;
  lsda_header_info *extraout_ECX_02;
  lsda_header_info *extraout_ECX_03;
  lsda_header_info *extraout_ECX_04;
  lsda_header_info *extraout_ECX_05;
  lsda_header_info *extraout_ECX_06;
  undefined4 *puVar11;
  undefined4 *puVar12;
  bool bVar13;
  undefined1 auStackY_14c [128];
  lsda_header_info *plVar14;
  _Unwind_Context *p_Var15;
  int in_stack_ffffff38;
  type_info *local_ac;
  _Unwind_Context *local_a8;
  int local_a4;
  int local_a0;
  int local_98;
  uchar *local_94;
  undefined4 local_8c;
  uint local_88;
  lsda_header_info *local_84;
  int local_80;
  _Unwind_Context *local_7c;
  uint local_78;
  uint local_74;
  lsda_header_info local_70 [4];
  undefined4 local_6c;
  code *local_58;
  undefined **local_54;
  undefined1 *local_50;
  undefined4 local_4c;
  undefined1 *local_48;
  _Unwind_Context local_3c [8];
  undefined4 local_34;
  uchar *local_30;
  int local_2c;
  undefined1 local_1c [12];
  
  puVar12 = (undefined4 *)(local_1c + 0x18);
  local_50 = local_1c;
  local_48 = auStackY_14c + 0x80;
  plVar14 = local_70;
  local_58 = ___gxx_personality_sj0;
  local_54 = &_gcc_except_table;
  local_4c = 0x46f50b;
  __Unwind_SjLj_Register();
  iVar4 = param_5;
  local_8c = 3;
  puVar11 = (undefined4 *)(param_5 + -0x30);
  local_84 = (lsda_header_info *)(param_5 + 0x20);
  if (param_1 != 1) goto LAB_0046f2cf;
  if ((param_3 == 0x432b2b00 && param_4 == 0x474e5543) && param_2 == 6) {
    local_a8 = *(_Unwind_Context **)(param_5 + -0x18);
    local_94 = *(uchar **)(param_5 + -0x10);
    plVar10 = (lsda_header_info *)((-(uint)(*(int *)(param_5 + -0xc) == 0) & 0xfffffffe) + 3);
  }
  else {
    local_6c = 0xffffffff;
    p_Var15 = param_6;
    local_94 = (uchar *)__Unwind_GetLanguageSpecificData();
    local_8c = 8;
    if (local_94 == (uchar *)0x0) goto LAB_0046f2cf;
    local_6c = 0xffffffff;
    parse_lsda_header(local_3c,local_94,(lsda_header_info *)p_Var15);
    local_34 = base_of_encoded_value(extraout_CL,param_6);
    plVar14 = (lsda_header_info *)param_6;
    local_a4 = __Unwind_GetIP();
    local_a0 = 0;
    local_a4 = local_a4 + -1;
    puVar9 = (uchar *)0x8;
    local_98 = 0;
    local_a8 = (_Unwind_Context *)0x0;
    local_8c = 8;
    if (local_a4 < 0) goto LAB_0046f2cf;
    if (local_a4 == 0) {
      plVar10 = (lsda_header_info *)0x1;
    }
    else {
      do {
        read_uleb128(puVar9,&local_74);
        read_uleb128(extraout_ECX,&local_78);
        local_a4 = local_a4 + -1;
        puVar9 = extraout_ECX_00;
      } while (local_a4 != 0);
      local_a0 = local_74 + 1;
      if (local_78 != 0) {
        local_98 = local_78 + local_2c + -1;
      }
      plVar10 = (lsda_header_info *)0x0;
      if ((local_a0 != 0) && (plVar10 = (lsda_header_info *)0x2, local_98 != 0)) {
        bVar3 = false;
        bVar2 = false;
        if (((param_2 & 8) == 0) && (param_4 == 0x474e5543 && param_3 == 0x432b2b00)) {
          local_ac = (type_info *)*puVar11;
        }
        else {
          local_ac = (type_info *)0x0;
        }
LAB_0046f39c:
        iVar6 = read_sleb128((uchar *)plVar10,(int *)&local_7c);
        read_sleb128(extraout_ECX_01,&local_80);
        if (local_7c == (_Unwind_Context *)0x0) {
          bVar3 = true;
          plVar10 = extraout_ECX_02;
LAB_0046f387:
          if (local_80 == 0) goto LAB_0046f3fd;
          local_98 = local_80 + iVar6;
          goto LAB_0046f39c;
        }
        if ((int)local_7c < 1) {
          if (local_ac == (type_info *)0x0) {
            read_uleb128(local_30,&local_88);
            bVar13 = local_88 == 0;
            plVar10 = extraout_ECX_06;
          }
          else {
            local_6c = 0xffffffff;
            plVar14 = (lsda_header_info *)local_7c;
            cVar5 = check_exception_spec(local_84,local_ac,local_7c,in_stack_ffffff38);
            bVar13 = cVar5 == '\0';
            plVar10 = extraout_ECX_05;
          }
          if (bVar13) goto LAB_0046f3f6;
          goto LAB_0046f387;
        }
        iVar7 = get_ttype_entry(extraout_ECX_02,(uint)local_7c);
        if (iVar7 != 0) {
          plVar10 = extraout_ECX_03;
          if (local_ac != (type_info *)0x0) {
            local_6c = 0xffffffff;
            cVar5 = get_adjusted_ptr((type_info *)&local_84,local_ac,(void **)plVar14);
            plVar10 = extraout_ECX_04;
            if (cVar5 != '\0') goto LAB_0046f3f6;
          }
          goto LAB_0046f387;
        }
LAB_0046f3f6:
        bVar2 = true;
LAB_0046f3fd:
        if (bVar2) {
          plVar10 = (lsda_header_info *)0x3;
          local_a8 = local_7c;
        }
        else {
          plVar10 = (lsda_header_info *)(~-(uint)!bVar3 & 2);
        }
      }
    }
    local_8c = 8;
    if (plVar10 == (lsda_header_info *)0x0) goto LAB_0046f2cf;
    if ((param_2 & 1) != 0) {
      if (plVar10 != (lsda_header_info *)0x2) {
        if (param_4 == 0x474e5543 && param_3 == 0x432b2b00) {
          *(_Unwind_Context **)(iVar4 + -0x18) = local_a8;
          *(int *)(iVar4 + -0x14) = local_98;
          *(uchar **)(iVar4 + -0x10) = local_94;
          *(lsda_header_info **)(iVar4 + -8) = local_84;
          *(int *)(iVar4 + -0xc) = local_a0;
        }
        __Unwind_SjLj_Unregister();
        return 6;
      }
      goto LAB_0046f2cf;
    }
  }
  if (((param_2 & 8) == 0) && (param_4 == 0x474e5543 && param_3 == 0x432b2b00)) {
    if (plVar10 == (lsda_header_info *)0x1) {
LAB_0046f53e:
      ___cxa_begin_catch();
      p_Var1 = *(_func_void **)(puVar12[-0x23] + 0xc);
      puVar12[-0x1a] = 0xffffffff;
                    /* WARNING: Subroutine does not return */
      __cxxabiv1::__terminate(p_Var1);
    }
    if ((int)local_a8 < 0) {
      local_6c = 0xffffffff;
      parse_lsda_header(local_3c,local_94,plVar14);
      uVar8 = base_of_encoded_value(extraout_CL_00,param_6);
      *(undefined4 *)(iVar4 + -0xc) = uVar8;
    }
  }
  else {
    if (plVar10 == (lsda_header_info *)0x1) {
      local_6c = 0xffffffff;
                    /* WARNING: Subroutine does not return */
      std::terminate();
    }
    if ((int)local_a8 < 0) {
      local_6c = 2;
      std::unexpected();
      puVar12 = &param_5;
      if (local_54 == (undefined **)0x1) {
        ___cxa_begin_catch();
        local_54 = (undefined **)0x1;
                    /* WARNING: Subroutine does not return */
        std::terminate();
      }
      local_54 = (undefined **)0x0;
      ___cxa_end_catch();
      local_54 = (undefined **)0xffffffff;
      __Unwind_SjLj_Resume();
      goto LAB_0046f53e;
    }
  }
  local_6c = 0xffffffff;
  __Unwind_SetGR();
  __Unwind_SetGR();
  __Unwind_SetIP();
  local_8c = 7;
LAB_0046f2cf:
  __Unwind_SjLj_Unregister();
  return local_8c;
}


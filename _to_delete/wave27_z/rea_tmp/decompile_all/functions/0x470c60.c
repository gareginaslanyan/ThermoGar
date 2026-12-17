// rea decompile_all
// name: std::_Rb_tree_rebalance_for_erase
// address: 0x470c60
// body: available
// range: 0x470c60-0x470d2e inclusive
// range: 0x470d30-0x470f87 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::_Rb_tree_rebalance_for_erase(std::_Rb_tree_node_base*, std::_Rb_tree_node_base&) */

_Rb_tree_node_base *
std::_Rb_tree_rebalance_for_erase(_Rb_tree_node_base *param_1,_Rb_tree_node_base *param_2)

{
  _Rb_tree_node_base *p_Var1;
  undefined4 uVar2;
  int *piVar3;
  _Rb_tree_node_base *p_Var4;
  int iVar5;
  _Rb_tree_node_base *p_Var6;
  _Rb_tree_node_base *p_Var7;
  int *piVar8;
  _Rb_tree_node_base *p_Var9;
  _Rb_tree_node_base *p_Var10;
  _Rb_tree_node_base *p_Var11;
  _Rb_tree_node_base *p_Var12;
  _Rb_tree_node_base *p_Var13;
  
  p_Var1 = param_2 + 4;
  p_Var6 = param_2 + 8;
  p_Var4 = param_2 + 0xc;
  p_Var11 = *(_Rb_tree_node_base **)(param_1 + 8);
  p_Var13 = param_1;
  if (p_Var11 == (_Rb_tree_node_base *)0x0) {
    p_Var11 = *(_Rb_tree_node_base **)(param_1 + 0xc);
  }
  else {
    p_Var10 = *(_Rb_tree_node_base **)(param_1 + 0xc);
    if (p_Var10 != (_Rb_tree_node_base *)0x0) {
      for (p_Var13 = p_Var10; *(_Rb_tree_node_base **)(p_Var13 + 8) != (_Rb_tree_node_base *)0x0;
          p_Var13 = *(_Rb_tree_node_base **)(p_Var13 + 8)) {
      }
      p_Var11 = *(_Rb_tree_node_base **)(p_Var13 + 0xc);
      if (p_Var13 != param_1) {
        iVar5 = *(int *)(param_1 + 8);
        *(_Rb_tree_node_base **)(iVar5 + 4) = p_Var13;
        *(int *)(p_Var13 + 8) = iVar5;
        p_Var12 = p_Var13;
        if (p_Var10 != p_Var13) {
          p_Var12 = *(_Rb_tree_node_base **)(p_Var13 + 4);
          p_Var6 = p_Var12;
          if (p_Var11 != (_Rb_tree_node_base *)0x0) {
            *(_Rb_tree_node_base **)(p_Var11 + 4) = p_Var12;
            p_Var6 = *(_Rb_tree_node_base **)(p_Var13 + 4);
          }
          *(_Rb_tree_node_base **)(p_Var13 + 0xc) = p_Var10;
          *(_Rb_tree_node_base **)(p_Var6 + 8) = p_Var11;
          *(_Rb_tree_node_base **)(*(int *)(param_1 + 0xc) + 4) = p_Var13;
        }
        if (*(_Rb_tree_node_base **)p_Var1 == param_1) {
          *(_Rb_tree_node_base **)p_Var1 = p_Var13;
          iVar5 = *(int *)(param_1 + 4);
        }
        else {
          iVar5 = *(int *)(param_1 + 4);
          if (*(_Rb_tree_node_base **)(iVar5 + 8) == param_1) {
            *(_Rb_tree_node_base **)(iVar5 + 8) = p_Var13;
          }
          else {
            *(_Rb_tree_node_base **)(iVar5 + 0xc) = p_Var13;
          }
        }
        *(int *)(p_Var13 + 4) = iVar5;
        uVar2 = *(undefined4 *)p_Var13;
        *(undefined4 *)p_Var13 = *(undefined4 *)param_1;
        *(undefined4 *)param_1 = uVar2;
        p_Var13 = param_1;
        goto LAB_00470cec;
      }
    }
  }
  p_Var12 = *(_Rb_tree_node_base **)(p_Var13 + 4);
  if (p_Var11 != (_Rb_tree_node_base *)0x0) {
    *(_Rb_tree_node_base **)(p_Var11 + 4) = p_Var12;
  }
  if (*(_Rb_tree_node_base **)p_Var1 == p_Var13) {
    *(_Rb_tree_node_base **)p_Var1 = p_Var11;
  }
  else {
    iVar5 = *(int *)(p_Var13 + 4);
    if (*(_Rb_tree_node_base **)(iVar5 + 8) == p_Var13) {
      *(_Rb_tree_node_base **)(iVar5 + 8) = p_Var11;
    }
    else {
      *(_Rb_tree_node_base **)(iVar5 + 0xc) = p_Var11;
    }
  }
  if (*(_Rb_tree_node_base **)p_Var6 == param_1) {
    if (*(int *)(param_1 + 0xc) == 0) {
      *(int *)p_Var6 = *(int *)(param_1 + 4);
    }
    else {
      p_Var10 = *(_Rb_tree_node_base **)(p_Var11 + 8);
      p_Var9 = p_Var11;
      while (p_Var7 = p_Var10, p_Var7 != (_Rb_tree_node_base *)0x0) {
        p_Var9 = p_Var7;
        p_Var10 = *(_Rb_tree_node_base **)(p_Var7 + 8);
      }
      *(_Rb_tree_node_base **)p_Var6 = p_Var9;
    }
  }
  if (*(_Rb_tree_node_base **)p_Var4 == param_1) {
    if (*(int *)(param_1 + 8) == 0) {
      *(int *)p_Var4 = *(int *)(param_1 + 4);
    }
    else {
      p_Var6 = *(_Rb_tree_node_base **)(p_Var11 + 0xc);
      p_Var10 = p_Var11;
      while (p_Var9 = p_Var6, p_Var9 != (_Rb_tree_node_base *)0x0) {
        p_Var10 = p_Var9;
        p_Var6 = *(_Rb_tree_node_base **)(p_Var9 + 0xc);
      }
      *(_Rb_tree_node_base **)p_Var4 = p_Var10;
    }
  }
LAB_00470cec:
  if (*(int *)p_Var13 != 0) {
    if ((*(_Rb_tree_node_base **)p_Var1 != p_Var11) &&
       ((p_Var11 == (_Rb_tree_node_base *)0x0 || (*(int *)p_Var11 == 1)))) {
LAB_00470d93:
      p_Var6 = *(_Rb_tree_node_base **)(p_Var12 + 8);
      if (p_Var6 == p_Var11) goto LAB_00470df6;
LAB_00470da0:
      if (*(int *)p_Var6 == 0) {
        *(undefined4 *)p_Var6 = 1;
        *(undefined4 *)p_Var12 = 0;
        _Rb_tree_rotate_right(p_Var12,(_Rb_tree_node_base **)p_Var1);
        p_Var6 = *(_Rb_tree_node_base **)(p_Var12 + 8);
      }
      piVar3 = *(int **)(p_Var6 + 0xc);
      if ((piVar3 == (int *)0x0) || (*piVar3 == 1)) {
        piVar8 = *(int **)(p_Var6 + 8);
        if ((piVar8 == (int *)0x0) || (*piVar8 == 1)) {
LAB_00470dcc:
          p_Var11 = p_Var12;
          *(undefined4 *)p_Var6 = 0;
          p_Var12 = *(_Rb_tree_node_base **)(p_Var11 + 4);
          if (*(_Rb_tree_node_base **)p_Var1 == p_Var11) goto LAB_00470d0a;
          if (p_Var11 == (_Rb_tree_node_base *)0x0) goto LAB_00470d93;
          if (*(int *)p_Var11 != 1) goto LAB_00470d0a;
          p_Var6 = *(_Rb_tree_node_base **)(p_Var12 + 8);
          if (p_Var6 == p_Var11) {
LAB_00470df6:
            p_Var6 = *(_Rb_tree_node_base **)(p_Var12 + 0xc);
            if (*(int *)p_Var6 == 0) {
              *(int *)p_Var6 = 1;
              *(undefined4 *)p_Var12 = 0;
              _Rb_tree_rotate_left(p_Var12,(_Rb_tree_node_base **)p_Var1);
              p_Var6 = *(_Rb_tree_node_base **)(p_Var12 + 0xc);
            }
            piVar3 = *(int **)(p_Var6 + 8);
            if ((piVar3 == (int *)0x0) || (*piVar3 == 1)) goto LAB_00470e0f;
            piVar8 = *(int **)(p_Var6 + 0xc);
            goto LAB_00470e1b;
          }
          goto LAB_00470da0;
        }
      }
      else {
        piVar8 = *(int **)(p_Var6 + 8);
      }
      if ((piVar8 == (int *)0x0) || (*piVar8 == 1)) {
        *piVar3 = 1;
        *(undefined4 *)p_Var6 = 0;
        _Rb_tree_rotate_left(p_Var6,(_Rb_tree_node_base **)p_Var1);
        p_Var6 = *(_Rb_tree_node_base **)(p_Var12 + 8);
        piVar8 = *(int **)(p_Var6 + 8);
      }
      *(undefined4 *)p_Var6 = *(undefined4 *)p_Var12;
      *(undefined4 *)p_Var12 = 1;
      if (piVar8 != (int *)0x0) {
        *piVar8 = 1;
      }
      _Rb_tree_rotate_right(p_Var12,(_Rb_tree_node_base **)p_Var1);
    }
LAB_00470d0a:
    if (p_Var11 != (_Rb_tree_node_base *)0x0) {
      *(undefined4 *)p_Var11 = 1;
    }
  }
  return p_Var13;
LAB_00470e0f:
  piVar8 = *(int **)(p_Var6 + 0xc);
  if ((piVar8 != (int *)0x0) && (*piVar8 != 1)) {
LAB_00470e1b:
    if ((piVar8 == (int *)0x0) || (*piVar8 == 1)) {
      *piVar3 = 1;
      *(undefined4 *)p_Var6 = 0;
      _Rb_tree_rotate_right(p_Var6,(_Rb_tree_node_base **)p_Var1);
      p_Var6 = *(_Rb_tree_node_base **)(p_Var12 + 0xc);
      piVar8 = *(int **)(p_Var6 + 0xc);
    }
    *(undefined4 *)p_Var6 = *(undefined4 *)p_Var12;
    *(undefined4 *)p_Var12 = 1;
    if (piVar8 != (int *)0x0) {
      *piVar8 = 1;
    }
    _Rb_tree_rotate_left(p_Var12,(_Rb_tree_node_base **)p_Var1);
    goto LAB_00470d0a;
  }
  goto LAB_00470dcc;
}


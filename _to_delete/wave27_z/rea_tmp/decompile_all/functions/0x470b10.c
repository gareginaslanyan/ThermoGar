// rea decompile_all
// name: std::_Rb_tree_insert_and_rebalance
// address: 0x470b10
// body: available
// range: 0x470b10-0x470bad inclusive
// range: 0x470bb0-0x470bbc inclusive
// range: 0x470bc0-0x470c55 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::_Rb_tree_insert_and_rebalance(bool, std::_Rb_tree_node_base*, std::_Rb_tree_node_base*,
   std::_Rb_tree_node_base&) */

void std::_Rb_tree_insert_and_rebalance
               (bool param_1,_Rb_tree_node_base *param_2,_Rb_tree_node_base *param_3,
               _Rb_tree_node_base *param_4)

{
  _Rb_tree_node_base *p_Var1;
  _Rb_tree_node_base *p_Var2;
  _Rb_tree_node_base *p_Var3;
  _Rb_tree_node_base *p_Var4;
  _Rb_tree_node_base *p_Var5;
  
  p_Var1 = param_4 + 4;
  *(_Rb_tree_node_base **)(param_2 + 4) = param_3;
  *(undefined4 *)(param_2 + 8) = 0;
  *(undefined4 *)(param_2 + 0xc) = 0;
  *(undefined4 *)param_2 = 0;
  if (param_1) {
    *(_Rb_tree_node_base **)(param_3 + 8) = param_2;
    if (param_3 == param_4) {
      *(_Rb_tree_node_base **)(param_3 + 4) = param_2;
      *(_Rb_tree_node_base **)(param_3 + 0xc) = param_2;
    }
    else if (*(_Rb_tree_node_base **)(param_4 + 8) == param_3) {
      *(_Rb_tree_node_base **)(param_4 + 8) = param_2;
    }
  }
  else {
    *(_Rb_tree_node_base **)(param_3 + 0xc) = param_2;
    if (*(_Rb_tree_node_base **)(param_4 + 0xc) == param_3) {
      *(_Rb_tree_node_base **)(param_4 + 0xc) = param_2;
    }
  }
LAB_00470b60:
  p_Var5 = *(_Rb_tree_node_base **)p_Var1;
  do {
    if ((p_Var5 == param_2) || (p_Var2 = *(_Rb_tree_node_base **)(param_2 + 4), *(int *)p_Var2 != 0)
       ) {
      *(undefined4 *)p_Var5 = 1;
      return;
    }
    p_Var3 = *(_Rb_tree_node_base **)(p_Var2 + 4);
    p_Var4 = *(_Rb_tree_node_base **)(p_Var3 + 8);
    if (p_Var2 == p_Var4) {
      p_Var4 = *(_Rb_tree_node_base **)(p_Var3 + 0xc);
      if ((p_Var4 == (_Rb_tree_node_base *)0x0) || (*(int *)p_Var4 != 0)) {
        p_Var5 = p_Var2;
        if (*(_Rb_tree_node_base **)(p_Var2 + 0xc) == param_2) {
          _Rb_tree_rotate_left(p_Var2,(_Rb_tree_node_base **)p_Var1);
          p_Var5 = *(_Rb_tree_node_base **)(p_Var2 + 4);
          param_2 = p_Var2;
        }
        *(undefined4 *)p_Var5 = 1;
        *(undefined4 *)p_Var3 = 0;
        _Rb_tree_rotate_right(p_Var3,(_Rb_tree_node_base **)p_Var1);
        goto LAB_00470b60;
      }
    }
    else if ((p_Var4 == (_Rb_tree_node_base *)0x0) || (*(int *)p_Var4 != 0)) break;
    *(undefined4 *)p_Var2 = 1;
    *(undefined4 *)p_Var4 = 1;
    *(undefined4 *)p_Var3 = 0;
    param_2 = p_Var3;
  } while( true );
  p_Var5 = p_Var2;
  if (*(_Rb_tree_node_base **)(p_Var2 + 8) == param_2) {
    _Rb_tree_rotate_right(p_Var2,(_Rb_tree_node_base **)p_Var1);
    p_Var5 = *(_Rb_tree_node_base **)(p_Var2 + 4);
    param_2 = p_Var2;
  }
  *(undefined4 *)p_Var5 = 1;
  *(undefined4 *)p_Var3 = 0;
  _Rb_tree_rotate_left(p_Var3,(_Rb_tree_node_base **)p_Var1);
  goto LAB_00470b60;
}


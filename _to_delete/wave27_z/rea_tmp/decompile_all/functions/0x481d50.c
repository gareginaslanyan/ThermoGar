// rea decompile_all
// name: std::__use_cache<std::__numpunct_cache<char>>::operator()
// address: 0x481d50
// body: available
// range: 0x481d50-0x481e96 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__use_cache<std::__numpunct_cache<char> >::TEMPNAMEPLACEHOLDERVALUE(std::locale const&)
   const */

undefined4 __thiscall
std::__use_cache<std::__numpunct_cache<char>>::operator()
          (__use_cache<std::__numpunct_cache<char>> *this,locale *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  locale *plVar5;
  id *this_00;
  __numpunct_cache<char> *in_stack_00000008;
  
  __Unwind_SjLj_Register();
  iVar4 = locale::id::_M_id(this_00);
  iVar1 = *(int *)(*(int *)in_stack_00000008 + 0xc);
  if (*(int *)(iVar1 + iVar4 * 4) == 0) {
    plVar5 = operator_new(0x68);
    plVar5[0x24] = (locale)0x0;
    plVar5[0x25] = (locale)0x0;
    *(undefined4 *)(plVar5 + 4) = 0;
    *(undefined ***)plVar5 = &PTR____numpunct_cache_004c6550;
    *(undefined4 *)(plVar5 + 8) = 0;
    *(undefined4 *)(plVar5 + 0xc) = 0;
    plVar5[0x10] = (locale)0x0;
    *(undefined4 *)(plVar5 + 0x14) = 0;
    *(undefined4 *)(plVar5 + 0x18) = 0;
    *(undefined4 *)(plVar5 + 0x1c) = 0;
    *(undefined4 *)(plVar5 + 0x20) = 0;
    plVar5[100] = (locale)0x0;
    __numpunct_cache<char>::_M_cache(in_stack_00000008,plVar5);
    iVar2 = *(int *)in_stack_00000008;
    __gnu_cxx::__atomic_add((int *)(plVar5 + 4),1);
    *(locale **)(*(int *)(iVar2 + 0xc) + iVar4 * 4) = plVar5;
  }
  uVar3 = *(undefined4 *)(iVar1 + iVar4 * 4);
  __Unwind_SjLj_Unregister();
  return uVar3;
}


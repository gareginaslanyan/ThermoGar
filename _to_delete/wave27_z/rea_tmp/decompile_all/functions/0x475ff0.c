// rea decompile_all
// name: std::locale::operator==
// address: 0x475ff0
// body: available
// range: 0x475ff0-0x4760e5 inclusive
// range: 0x476113-0x476144 inclusive
// range: 0x476187-0x476228 inclusive
// range: 0x476266-0x47629e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::locale::TEMPNAMEPLACEHOLDERVALUE(std::locale const&) const */

undefined1 __thiscall std::locale::operator==(locale *this,locale *param_1)

{
  int iVar1;
  int iVar2;
  string *this_00;
  uint *puVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  bool bVar7;
  bool bVar8;
  int *in_stack_00000008;
  undefined1 auStackY_14c [128];
  undefined1 local_91;
  uint local_88;
  uint local_84 [2];
  undefined4 local_7c;
  code *local_68;
  undefined **local_64;
  undefined1 *local_60;
  undefined *local_5c;
  undefined1 *local_58;
  byte *local_3c;
  byte *local_2c [4];
  undefined1 local_1c [12];
  
  local_58 = auStackY_14c + 0x80;
  local_60 = local_1c;
  local_68 = ___gxx_personality_sj0;
  local_64 = &PTR_DAT_004b9424;
  local_5c = &DAT_004760e6;
  __Unwind_SjLj_Register();
  local_91 = 0;
  if (*(int *)param_1 == *in_stack_00000008) {
    local_91 = 1;
  }
  else {
    local_7c = 5;
    name();
    local_7c = 4;
    iVar1 = std::string::compare(this_00,(char *)local_2c);
    if (iVar1 != 0) {
      name();
      puVar3 = &local_88;
      local_84[0] = *(uint *)(local_2c[0] + -0xc);
      local_88 = *(uint *)(local_3c + -0xc);
      if (local_84[0] <= local_88) {
        puVar3 = local_84;
      }
      uVar4 = *puVar3;
      bVar7 = false;
      bVar8 = true;
      pbVar5 = local_2c[0];
      pbVar6 = local_3c;
      do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        bVar7 = *pbVar5 < *pbVar6;
        bVar8 = *pbVar5 == *pbVar6;
        pbVar5 = pbVar5 + 1;
        pbVar6 = pbVar6 + 1;
      } while (bVar8);
      iVar1 = (int)(char)((!bVar7 && !bVar8) - bVar7);
      if (iVar1 == 0) {
        iVar1 = local_84[0] - local_88;
      }
      if ((allocator *)(local_3c + -0xc) != (allocator *)&std::string::_Rep::_S_empty_rep_storage) {
        local_7c = 3;
        iVar2 = __gnu_cxx::__exchange_and_add((int *)(local_3c + -4),-1);
        if (iVar2 < 1) {
          std::string::_Rep::_M_destroy((allocator *)(local_3c + -0xc));
        }
      }
      if (iVar1 == 0) {
        local_91 = 1;
      }
    }
    if ((allocator *)(local_2c[0] + -0xc) != (allocator *)&std::string::_Rep::_S_empty_rep_storage)
    {
      local_7c = 1;
      iVar1 = __gnu_cxx::__exchange_and_add((int *)(local_2c[0] + -4),-1);
      if (iVar1 < 1) {
        std::string::_Rep::_M_destroy((allocator *)(local_2c[0] + -0xc));
      }
    }
  }
  __Unwind_SjLj_Unregister();
  return local_91;
}


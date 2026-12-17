// rea decompile_all
// name: __gnu_cxx::__mt_alloc<wchar_t>::_S_initialize
// address: 0x47d9e0
// body: available
// range: 0x47d9e0-0x47dc38 inclusive
// range: 0x47dc40-0x47dc74 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::__mt_alloc<wchar_t>::_S_initialize() */

void __gnu_cxx::__mt_alloc<wchar_t>::_S_initialize(void)

{
  int *piVar1;
  short *psVar2;
  void *pvVar3;
  void *pvVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  short sVar10;
  bool bVar11;
  bool bVar12;
  uint local_14;
  
  if (_S_options == 0) {
    _S_options = 8;
    DAT_004bd4c8 = 0x80;
    DAT_004bd4cc = 8;
    DAT_004bd4d0 = 0xff0;
    DAT_004bd4d4 = 0x1000;
    DAT_004bd4d8 = 10;
    iVar7 = getenv("GLIBCXX_FORCE_NEW");
    DAT_004bd4dc = iVar7 != 0;
  }
  if (DAT_004bd4dc == '\0') {
    if (DAT_004bd4cc < DAT_004bd4c8) {
      uVar9 = DAT_004bd4cc;
      do {
        uVar9 = uVar9 * 2;
        _S_bin_size = _S_bin_size + 1;
      } while (uVar9 < DAT_004bd4c8);
    }
    psVar2 = operator_new(DAT_004bd4c8 * 2 + 2);
    uVar9 = DAT_004bd4c8;
    uVar6 = DAT_004bd4cc & 0xffff;
    uVar5 = 0;
    sVar10 = 0;
    _S_binmap = psVar2;
    do {
      if (uVar6 < uVar5) {
        uVar6 = uVar6 * 2 & 0xffff;
        sVar10 = sVar10 + 1;
      }
      *psVar2 = sVar10;
      uVar5 = uVar5 + 1 & 0xffff;
      psVar2 = psVar2 + 1;
    } while (uVar5 <= uVar9);
    _S_bin = operator_new(_S_bin_size << 4);
    if (__CRT_MT == 0) {
      if (_S_bin_size != 0) {
        uVar9 = 0;
        do {
          iVar7 = uVar9 * 0x10;
          uVar9 = uVar9 + 1;
          puVar8 = (undefined4 *)(iVar7 + (int)_S_bin);
          pvVar3 = operator_new(4);
          *puVar8 = pvVar3;
          *(undefined4 *)*puVar8 = 0;
        } while (uVar9 < _S_bin_size);
      }
    }
    else {
      uVar9 = 1;
      _S_thread_freelist_first = operator_new(DAT_004bd4d4 << 3);
      bVar11 = DAT_004bd4d4 == 0;
      bVar12 = DAT_004bd4d4 == 1;
      while (pvVar3 = _S_thread_freelist_first, !bVar11 && !bVar12) {
        iVar7 = uVar9 * 8;
        pvVar4 = (void *)(iVar7 + (int)_S_thread_freelist_first);
        *(uint *)((int)_S_thread_freelist_first + iVar7 + -4) = uVar9;
        uVar9 = uVar9 + 1;
        bVar11 = DAT_004bd4d4 < uVar9;
        bVar12 = DAT_004bd4d4 == uVar9;
        *(void **)((int)pvVar3 + iVar7 + -8) = pvVar4;
      }
      *(undefined4 *)((int)_S_thread_freelist_first + uVar9 * 8 + -8) = 0;
      *(uint *)((int)_S_thread_freelist_first + uVar9 * 8 + -4) = uVar9;
      ___gthr_win32_mutex_init_function(&_S_thread_freelist_mutex);
      ___gthr_win32_key_create(&_S_thread_key,_S_destroy_thread_key);
      local_14 = 0;
      uVar9 = DAT_004bd4d4 + 1;
      if (_S_bin_size != 0) {
        uVar5 = uVar9 * 4;
        do {
          piVar1 = (int *)(local_14 * 0x10 + (int)_S_bin);
          pvVar3 = operator_new(uVar5);
          *piVar1 = (int)pvVar3;
          pvVar3 = operator_new(uVar5);
          piVar1[1] = (int)pvVar3;
          pvVar3 = operator_new(uVar5);
          piVar1[2] = (int)pvVar3;
          pvVar3 = operator_new(8);
          piVar1[3] = (int)pvVar3;
          ___gthr_win32_mutex_init_function(pvVar3);
          for (uVar6 = 0; uVar6 < uVar9; uVar6 = uVar6 + 1) {
            *(undefined4 *)(*piVar1 + uVar6 * 4) = 0;
            *(undefined4 *)(piVar1[1] + uVar6 * 4) = 0;
            *(undefined4 *)(piVar1[2] + uVar6 * 4) = 0;
          }
          local_14 = local_14 + 1;
        } while (local_14 < _S_bin_size);
      }
    }
  }
  _S_init = 1;
  return;
}


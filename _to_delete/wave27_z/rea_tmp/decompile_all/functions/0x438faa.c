// rea decompile_all
// name: Rijndael::decrypt
// address: 0x438faa
// body: available
// range: 0x438faa-0x439425 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Rijndael::decrypt(unsigned char const*, unsigned char*) */

void __thiscall Rijndael::decrypt(Rijndael *this,uchar *param_1,uchar *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *in_stack_0000000c;
  int local_10;
  
  uVar1 = *(uint *)(param_1 + *(int *)(param_1 + 0x1c) * 0x10 + 0x20) ^ *(uint *)param_2;
  uVar2 = *(uint *)(param_1 + *(int *)(param_1 + 0x1c) * 0x10 + 0x24) ^ *(uint *)(param_2 + 4);
  uVar3 = *(uint *)(param_1 + *(int *)(param_1 + 0x1c) * 0x10 + 0x28) ^ *(uint *)(param_2 + 8);
  uVar4 = *(uint *)(param_1 + *(int *)(param_1 + 0x1c) * 0x10 + 0x2c) ^ *(uint *)(param_2 + 0xc);
  *in_stack_0000000c =
       *(uint *)(&_T8 + (uVar2 >> 0x18) * 4) ^
       *(uint *)(&_T5 + (uVar1 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar4 >> 8 & 0xff) * 4) ^
       *(uint *)(&_T7 + (uVar3 >> 0x10 & 0xff) * 4);
  in_stack_0000000c[1] =
       *(uint *)(&_T8 + (uVar3 >> 0x18) * 4) ^
       *(uint *)(&_T5 + (uVar2 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar1 >> 8 & 0xff) * 4) ^
       *(uint *)(&_T7 + (uVar4 >> 0x10 & 0xff) * 4);
  in_stack_0000000c[2] =
       *(uint *)(&_T8 + (uVar4 >> 0x18) * 4) ^
       *(uint *)(&_T5 + (uVar3 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar2 >> 8 & 0xff) * 4) ^
       *(uint *)(&_T7 + (uVar1 >> 0x10 & 0xff) * 4);
  in_stack_0000000c[3] =
       *(uint *)(&_T8 + (uVar1 >> 0x18) * 4) ^
       *(uint *)(&_T5 + (uVar4 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar3 >> 8 & 0xff) * 4) ^
       *(uint *)(&_T7 + (uVar2 >> 0x10 & 0xff) * 4);
  local_10 = *(int *)(param_1 + 0x1c);
  while (local_10 = local_10 + -1, 1 < local_10) {
    uVar1 = *(uint *)(param_1 + local_10 * 0x10 + 0x20) ^ *in_stack_0000000c;
    uVar2 = *(uint *)(param_1 + local_10 * 0x10 + 0x24) ^ in_stack_0000000c[1];
    uVar3 = *(uint *)(param_1 + local_10 * 0x10 + 0x28) ^ in_stack_0000000c[2];
    uVar4 = *(uint *)(param_1 + local_10 * 0x10 + 0x2c) ^ in_stack_0000000c[3];
    *in_stack_0000000c =
         *(uint *)(&_T8 + (uVar2 >> 0x18) * 4) ^
         *(uint *)(&_T5 + (uVar1 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar4 >> 8 & 0xff) * 4) ^
         *(uint *)(&_T7 + (uVar3 >> 0x10 & 0xff) * 4);
    in_stack_0000000c[1] =
         *(uint *)(&_T8 + (uVar3 >> 0x18) * 4) ^
         *(uint *)(&_T5 + (uVar2 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar1 >> 8 & 0xff) * 4) ^
         *(uint *)(&_T7 + (uVar4 >> 0x10 & 0xff) * 4);
    in_stack_0000000c[2] =
         *(uint *)(&_T8 + (uVar4 >> 0x18) * 4) ^
         *(uint *)(&_T5 + (uVar3 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar2 >> 8 & 0xff) * 4) ^
         *(uint *)(&_T7 + (uVar1 >> 0x10 & 0xff) * 4);
    in_stack_0000000c[3] =
         *(uint *)(&_T8 + (uVar1 >> 0x18) * 4) ^
         *(uint *)(&_T5 + (uVar4 & 0xff) * 4) ^ *(uint *)(&_T6 + (uVar3 >> 8 & 0xff) * 4) ^
         *(uint *)(&_T7 + (uVar2 >> 0x10 & 0xff) * 4);
  }
  uVar1 = *(uint *)(param_1 + 0x30) ^ *in_stack_0000000c;
  uVar2 = *(uint *)(param_1 + 0x34) ^ in_stack_0000000c[1];
  uVar3 = *(uint *)(param_1 + 0x38) ^ in_stack_0000000c[2];
  uVar4 = *(uint *)(param_1 + 0x3c) ^ in_stack_0000000c[3];
  *(undefined *)in_stack_0000000c = (&_S5)[uVar1 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 1) = (&_S5)[uVar4 >> 8 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 2) = (&_S5)[uVar3 >> 0x10 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 3) = (&_S5)[uVar2 >> 0x18];
  *(undefined *)(in_stack_0000000c + 1) = (&_S5)[uVar2 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 5) = (&_S5)[uVar1 >> 8 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 6) = (&_S5)[uVar4 >> 0x10 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 7) = (&_S5)[uVar3 >> 0x18];
  *(undefined *)(in_stack_0000000c + 2) = (&_S5)[uVar3 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 9) = (&_S5)[uVar2 >> 8 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 10) = (&_S5)[uVar1 >> 0x10 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 0xb) = (&_S5)[uVar4 >> 0x18];
  *(undefined *)(in_stack_0000000c + 3) = (&_S5)[uVar4 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 0xd) = (&_S5)[uVar3 >> 8 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 0xe) = (&_S5)[uVar2 >> 0x10 & 0xff];
  *(undefined *)((int)in_stack_0000000c + 0xf) = (&_S5)[uVar1 >> 0x18];
  *in_stack_0000000c = *(uint *)(param_1 + 0x20) ^ *in_stack_0000000c;
  in_stack_0000000c[1] = *(uint *)(param_1 + 0x24) ^ in_stack_0000000c[1];
  in_stack_0000000c[2] = *(uint *)(param_1 + 0x28) ^ in_stack_0000000c[2];
  in_stack_0000000c[3] = *(uint *)(param_1 + 0x2c) ^ in_stack_0000000c[3];
  return;
}


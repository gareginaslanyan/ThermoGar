// rea decompile_all
// name: getWHCoeff
// address: 0x406356
// body: available
// range: 0x406356-0x4063d0 inclusive
// range: 0x406401-0x406449 inclusive
// range: 0x406480-0x40651c inclusive
// range: 0x40657f-0x4065c7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* getWHCoeff(std::string, double, double) */

float10 __cdecl getWHCoeff(void)

{
  double dVar1;
  string *this;
  string *this_00;
  string *this_01;
  string *this_02;
  float10 fVar2;
  double in_stack_00000010;
  string local_3c [24];
  double local_24;
  
  __Unwind_SjLj_Register();
  local_24 = 0.0;
  std::operator+((char *)local_3c,(string *)"CoefD-");
  fVar2 = (float10)extractValue();
  __coefD = (double)fVar2;
  std::string::~string(this);
  std::operator+((char *)local_3c,(string *)"CoefE-");
  fVar2 = (float10)extractValue();
  __coefE = (double)fVar2;
  std::string::~string(this_00);
  local_24 = (in_stack_00000010 - 298.15) * (in_stack_00000010 - 298.15) * __coefE +
             (in_stack_00000010 - 298.15) * __coefD + 1.0;
  if (in_stack_00000010 < 298.15) {
    local_24 = 1.0;
  }
  std::string::string(this_01,local_3c);
  fVar2 = (float10)getWHCoeff();
  local_24 = (double)((float10)local_24 * fVar2);
  std::string::~string(this_02);
  if (local_24 < 0.0001) {
    local_24 = 0.0001;
  }
  dVar1 = local_24;
  __Unwind_SjLj_Unregister();
  return (float10)dVar1;
}


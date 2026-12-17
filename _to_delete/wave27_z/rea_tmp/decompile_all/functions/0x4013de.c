// rea decompile_all
// name: hp
// address: 0x4013de
// body: available
// range: 0x4013de-0x401762 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* hp(char const*) */

undefined4 __cdecl hp(char *param_1)

{
  float10 fVar1;
  undefined4 local_18;
  
  if (*param_1 == 'W') {
    if (param_1[3] == '5') {
      if (param_1[0xe] == ')') {
        if (param_1[0x14] == '|') {
          if (param_1[9] == 'W') {
            if (param_1[0x19] == 'x') {
              if (param_1[0x12] == '$') {
                if (param_1[6] == 'o') {
                  if (param_1[0xb] == '!') {
                    if (param_1[0x10] == 'e') {
                      if (param_1[4] == '#') {
                        if (param_1[0x17] == 'y') {
                          if (param_1[0xc] == 'y') {
                            if (param_1[8] == 'J') {
                              if (param_1[2] == '@') {
                                if (param_1[0x15] == 'c') {
                                  if (param_1[0xf] == 'h') {
                                    if (param_1[0x17] == 'y') {
                                      if (param_1[0x16] == ':') {
                                        if (param_1[1] == 'f') {
                                          if (param_1[0x11] == 'P') {
                                            if (param_1[7] == 'D') {
                                              if (param_1[0xd] == '_') {
                                                if (param_1[10] == 'k') {
                                                  if (param_1[5] == 'f') {
                                                    if (param_1[0x13] == 'q') {
                                                      if (param_1[0x18] == ';') {
                                                        fVar1 = (float10)atof(param_1 + 0x1a);
                                                        fVar1 = (float10)sqrt((double)fVar1 -
                                                                              28134.0);
                                                        fVar1 = (float10)std::abs((double)(fVar1 - (
                                                  float10)83747.0));
                                                  if ((float10)1e-06 < fVar1) {
                                                    local_18 = 0;
                                                  }
                                                  else {
                                                    local_18 = 1;
                                                  }
                                                  }
                                                  else {
                                                    local_18 = 0;
                                                  }
                                                  }
                                                  else {
                                                    local_18 = 0;
                                                  }
                                                  }
                                                  else {
                                                    local_18 = 0;
                                                  }
                                                }
                                                else {
                                                  local_18 = 0;
                                                }
                                              }
                                              else {
                                                local_18 = 0;
                                              }
                                            }
                                            else {
                                              local_18 = 0;
                                            }
                                          }
                                          else {
                                            local_18 = 0;
                                          }
                                        }
                                        else {
                                          local_18 = 0;
                                        }
                                      }
                                      else {
                                        local_18 = 0;
                                      }
                                    }
                                    else {
                                      local_18 = 0;
                                    }
                                  }
                                  else {
                                    local_18 = 0;
                                  }
                                }
                                else {
                                  local_18 = 0;
                                }
                              }
                              else {
                                local_18 = 0;
                              }
                            }
                            else {
                              local_18 = 0;
                            }
                          }
                          else {
                            local_18 = 0;
                          }
                        }
                        else {
                          local_18 = 0;
                        }
                      }
                      else {
                        local_18 = 0;
                      }
                    }
                    else {
                      local_18 = 0;
                    }
                  }
                  else {
                    local_18 = 0;
                  }
                }
                else {
                  local_18 = 0;
                }
              }
              else {
                local_18 = 0;
              }
            }
            else {
              local_18 = 0;
            }
          }
          else {
            local_18 = 0;
          }
        }
        else {
          local_18 = 0;
        }
      }
      else {
        local_18 = 0;
      }
    }
    else {
      local_18 = 0;
    }
  }
  else {
    local_18 = 0;
  }
  return local_18;
}


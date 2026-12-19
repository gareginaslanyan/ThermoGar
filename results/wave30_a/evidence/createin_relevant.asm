# reaus.exe createIN 0x426f9e: relevant disassembly (capstone 5.0.7, x86-32)
# Source: D:\JMatPro7\reaus.exe sha256 c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df
# Generated from PE bytes (.text RVA 0x1000 raw 0x400); exe not executed.

# ---- 0x00426fe8 .. 0x00427003 ----
00426fe8  fld      qword ptr [0x4c11e0]
00426fee  fstp     qword ptr [ebp - 0x20]
00426ff1  fld      qword ptr [0x4c11e8]
00426ff7  fstp     qword ptr [ebp - 0x28]
00426ffa  fld      qword ptr [0x4c11f0]
00427000  fstp     qword ptr [ebp - 0x30]
00427003  mov      eax, dword ptr [ebp + 8]

# ---- 0x0042a189 .. 0x0042a1d0 ----
0042a189  mov      ebx, dword ptr [ebp - 0x83c]
0042a18f  mov      dword ptr [ebp - 0x624], ebx
0042a195  mov      eax, dword ptr [ebp - 0x840]
0042a19b  mov      dword ptr [ebp - 0x628], eax
0042a1a1  mov      edx, dword ptr [ebp - 0x844]
0042a1a7  mov      dword ptr [ebp - 0x62c], edx
0042a1ad  mov      ecx, dword ptr [ebp - 0x848]
0042a1b3  mov      dword ptr [ebp - 0x630], ecx
0042a1b9  mov      ebx, dword ptr [ebp - 0x84c]
0042a1bf  mov      dword ptr [ebp - 0x634], ebx
0042a1c5  cmp      byte ptr [0x4c71a0], 0
0042a1cc  jne      0x42acf4

# ---- 0x0042a400 .. 0x0042a630 ----
0042a402  mov      dword ptr [esp + 0x34], 0
0042a40a  fld      qword ptr [ebp - 0x30]
0042a40d  fstp     qword ptr [esp + 0x2c]
0042a411  fld      qword ptr [ebp - 0x28]
0042a414  fstp     qword ptr [esp + 0x24]
0042a418  fld      qword ptr [ebp - 0x20]
0042a41b  fstp     qword ptr [esp + 0x1c]
0042a41f  mov      dword ptr [esp + 0x18], 0
0042a427  mov      dword ptr [esp + 0x14], 1
0042a42f  mov      edx, dword ptr [ebp - 0x85c]
0042a435  mov      dword ptr [esp + 0x10], edx
0042a439  mov      ecx, dword ptr [ebp - 0x860]
0042a43f  mov      dword ptr [esp + 0xc], ecx
0042a443  mov      ebx, dword ptr [ebp - 0x864]
0042a449  mov      dword ptr [esp + 8], ebx
0042a44d  mov      dword ptr [esp + 4], eax
0042a451  mov      eax, dword ptr [ebp + 8]
0042a454  mov      dword ptr [esp], eax
0042a457  mov      dword ptr [ebp - 0x688], 0x23
0042a461  call     0x423262
0042a466  jmp      0x42a49a
0042a468  mov      eax, dword ptr [ebp - 0x6a4]
0042a46e  mov      dword ptr [ebp - 0x868], eax
0042a474  lea      eax, [ebp - 0x608]
0042a47a  mov      dword ptr [esp], eax
0042a47d  mov      dword ptr [ebp - 0x688], 0
0042a487  call     0x49caf4
0042a48c  mov      edx, dword ptr [ebp - 0x868]
0042a492  mov      dword ptr [ebp - 0x6a4], edx
0042a498  jmp      0x42a4b4
0042a49a  lea      eax, [ebp - 0x608]
0042a4a0  mov      dword ptr [esp], eax
0042a4a3  mov      dword ptr [ebp - 0x688], 0x24
0042a4ad  call     0x49caf4
0042a4b2  jmp      0x42a4e6
0042a4b4  mov      ecx, dword ptr [ebp - 0x6a4]
0042a4ba  mov      dword ptr [ebp - 0x86c], ecx
0042a4c0  lea      eax, [ebp - 0x388]
0042a4c6  mov      dword ptr [esp], eax
0042a4c9  mov      dword ptr [ebp - 0x688], 0
0042a4d3  call     0x4aaf8c
0042a4d8  mov      ebx, dword ptr [ebp - 0x86c]
0042a4de  mov      dword ptr [ebp - 0x6a4], ebx
0042a4e4  jmp      0x42a500
0042a4e6  lea      eax, [ebp - 0x388]
0042a4ec  mov      dword ptr [esp], eax
0042a4ef  mov      dword ptr [ebp - 0x688], 0x25
0042a4f9  call     0x4aaf8c
0042a4fe  jmp      0x42a532
0042a500  mov      eax, dword ptr [ebp - 0x6a4]
0042a506  mov      dword ptr [ebp - 0x870], eax
0042a50c  lea      eax, [ebp - 0x378]
0042a512  mov      dword ptr [esp], eax
0042a515  mov      dword ptr [ebp - 0x688], 0
0042a51f  call     0x4ac060
0042a524  mov      edx, dword ptr [ebp - 0x870]
0042a52a  mov      dword ptr [ebp - 0x6a4], edx
0042a530  jmp      0x42a54c
0042a532  lea      eax, [ebp - 0x378]
0042a538  mov      dword ptr [esp], eax
0042a53b  mov      dword ptr [ebp - 0x688], 0x26
0042a545  call     0x4ac060
0042a54a  jmp      0x42a581
0042a54c  mov      ecx, dword ptr [ebp - 0x6a4]
0042a552  mov      dword ptr [ebp - 0x874], ecx
0042a558  lea      eax, [ebp - 0x368]
0042a55e  mov      dword ptr [esp], eax
0042a561  mov      dword ptr [ebp - 0x688], 0
0042a56b  call     0x4aaf8c
0042a570  mov      ebx, dword ptr [ebp - 0x874]
0042a576  mov      dword ptr [ebp - 0x6a4], ebx
0042a57c  jmp      0x42aca5
0042a581  lea      eax, [ebp - 0x368]
0042a587  mov      dword ptr [esp], eax
0042a58a  mov      dword ptr [ebp - 0x688], 0x29
0042a594  call     0x4aaf8c
0042a599  lea      eax, [ebp - 0x378]
0042a59f  mov      dword ptr [esp], eax
0042a5a2  call     0x492c38
0042a5a7  lea      eax, [ebp - 0x378]
0042a5ad  mov      dword ptr [esp + 8], eax
0042a5b1  mov      dword ptr [esp + 4], 0x4c11b3
0042a5b9  lea      eax, [ebp - 0x368]
0042a5bf  mov      dword ptr [esp], eax
0042a5c2  mov      dword ptr [ebp - 0x688], 0x22
0042a5cc  call     0x49c2d4
0042a5d1  lea      edx, [ebp - 0x368]
0042a5d7  mov      eax, dword ptr [ebp - 0x624]
0042a5dd  mov      dword ptr [esp + 0x10], eax
0042a5e1  mov      eax, dword ptr [ebp - 0x628]
0042a5e7  mov      dword ptr [esp + 0xc], eax
0042a5eb  mov      dword ptr [esp + 8], edx
0042a5ef  mov      dword ptr [esp + 4], 0x4c0f5c
0042a5f7  mov      eax, dword ptr [ebp + 8]
0042a5fa  mov      dword ptr [esp], eax
0042a5fd  mov      dword ptr [ebp - 0x688], 0x21
0042a607  call     0x4154be
0042a60c  fstp     st(0)
0042a60e  jmp      0x42a642
0042a610  mov      eax, dword ptr [ebp - 0x6a4]
0042a616  mov      dword ptr [ebp - 0x878], eax
0042a61c  lea      eax, [ebp - 0x368]
0042a622  mov      dword ptr [esp], eax
0042a625  mov      dword ptr [ebp - 0x688], 0
0042a62f  call     0x49caf4

# ---- 0x0042a7e0 .. 0x0042ab20 ----
0042a7e1  mov      dword ptr [esp], eax
0042a7e4  call     0x492c68
0042a7e9  mov      dword ptr [esp + 4], 0
0042a7f1  lea      eax, [ebp - 0x368]
0042a7f7  mov      dword ptr [esp], eax
0042a7fa  mov      dword ptr [ebp - 0x688], 0x1f
0042a804  call     0x4ab25c
0042a809  mov      dword ptr [esp + 4], 0x4c0ed6
0042a811  mov      dword ptr [esp], eax
0042a814  call     0x49cc54
0042a819  mov      dword ptr [esp + 4], 1
0042a821  lea      eax, [ebp - 0x368]
0042a827  mov      dword ptr [esp], eax
0042a82a  call     0x4ab25c
0042a82f  mov      dword ptr [esp + 4], 0x4c0ede
0042a837  mov      dword ptr [esp], eax
0042a83a  call     0x49cc54
0042a83f  lea      eax, [ebp - 0x368]
0042a845  mov      dword ptr [esp + 4], eax
0042a849  lea      eax, [ebp - 0x378]
0042a84f  mov      dword ptr [esp], eax
0042a852  call     0x4aabec
0042a857  lea      ecx, [ebp - 0x378]
0042a85d  mov      dword ptr [ebp - 0x88c], ecx
0042a863  lea      eax, [ebp - 0x558]
0042a869  add      eax, 0x1c
0042a86c  mov      dword ptr [esp + 4], eax
0042a870  lea      eax, [ebp - 0x388]
0042a876  mov      dword ptr [esp], eax
0042a879  mov      dword ptr [ebp - 0x688], 0x1c
0042a883  call     0x4abe30
0042a888  lea      ebx, [ebp - 0x388]
0042a88e  mov      dword ptr [ebp - 0x890], ebx
0042a894  lea      eax, [ebp - 0x558]
0042a89a  add      eax, 0x10
0042a89d  mov      dword ptr [esp + 4], eax
0042a8a1  lea      eax, [ebp - 0x608]
0042a8a7  mov      dword ptr [esp], eax
0042a8aa  mov      dword ptr [ebp - 0x688], 0x1b
0042a8b4  call     0x4aabec
0042a8b9  lea      eax, [ebp - 0x608]
0042a8bf  mov      dword ptr [ebp - 0x894], eax
0042a8c5  mov      dword ptr [esp + 4], 0x4c72b0
0042a8cd  lea      eax, [ebp - 0x648]
0042a8d3  mov      dword ptr [esp], eax
0042a8d6  mov      dword ptr [ebp - 0x688], 0x1a
0042a8e0  call     0x49c384
0042a8e5  lea      eax, [ebp - 0x648]
0042a8eb  mov      dword ptr [esp + 0x34], 0
0042a8f3  fld      qword ptr [ebp - 0x30]
0042a8f6  fstp     qword ptr [esp + 0x2c]
0042a8fa  fld      qword ptr [ebp - 0x28]
0042a8fd  fstp     qword ptr [esp + 0x24]
0042a901  fld      qword ptr [ebp - 0x20]
0042a904  fstp     qword ptr [esp + 0x1c]
0042a908  mov      dword ptr [esp + 0x18], 0
0042a910  mov      dword ptr [esp + 0x14], 1
0042a918  mov      edx, dword ptr [ebp - 0x88c]
0042a91e  mov      dword ptr [esp + 0x10], edx
0042a922  mov      ecx, dword ptr [ebp - 0x890]
0042a928  mov      dword ptr [esp + 0xc], ecx
0042a92c  mov      ebx, dword ptr [ebp - 0x894]
0042a932  mov      dword ptr [esp + 8], ebx
0042a936  mov      dword ptr [esp + 4], eax
0042a93a  mov      eax, dword ptr [ebp + 8]
0042a93d  mov      dword ptr [esp], eax
0042a940  mov      dword ptr [ebp - 0x688], 0x19
0042a94a  call     0x423262
0042a94f  jmp      0x42a983
0042a951  mov      eax, dword ptr [ebp - 0x6a4]
0042a957  mov      dword ptr [ebp - 0x898], eax
0042a95d  lea      eax, [ebp - 0x648]
0042a963  mov      dword ptr [esp], eax
0042a966  mov      dword ptr [ebp - 0x688], 0
0042a970  call     0x49caf4
0042a975  mov      edx, dword ptr [ebp - 0x898]
0042a97b  mov      dword ptr [ebp - 0x6a4], edx
0042a981  jmp      0x42a99d
0042a983  lea      eax, [ebp - 0x648]
0042a989  mov      dword ptr [esp], eax
0042a98c  mov      dword ptr [ebp - 0x688], 0x1a
0042a996  call     0x49caf4
0042a99b  jmp      0x42a9cf
0042a99d  mov      ecx, dword ptr [ebp - 0x6a4]
0042a9a3  mov      dword ptr [ebp - 0x89c], ecx
0042a9a9  lea      eax, [ebp - 0x608]
0042a9af  mov      dword ptr [esp], eax
0042a9b2  mov      dword ptr [ebp - 0x688], 0
0042a9bc  call     0x4aaf8c
0042a9c1  mov      ebx, dword ptr [ebp - 0x89c]
0042a9c7  mov      dword ptr [ebp - 0x6a4], ebx
0042a9cd  jmp      0x42a9e9
0042a9cf  lea      eax, [ebp - 0x608]
0042a9d5  mov      dword ptr [esp], eax
0042a9d8  mov      dword ptr [ebp - 0x688], 0x1b
0042a9e2  call     0x4aaf8c
0042a9e7  jmp      0x42aa1b
0042a9e9  mov      eax, dword ptr [ebp - 0x6a4]
0042a9ef  mov      dword ptr [ebp - 0x8a0], eax
0042a9f5  lea      eax, [ebp - 0x388]
0042a9fb  mov      dword ptr [esp], eax
0042a9fe  mov      dword ptr [ebp - 0x688], 0
0042aa08  call     0x4ac060
0042aa0d  mov      edx, dword ptr [ebp - 0x8a0]
0042aa13  mov      dword ptr [ebp - 0x6a4], edx
0042aa19  jmp      0x42aa35
0042aa1b  lea      eax, [ebp - 0x388]
0042aa21  mov      dword ptr [esp], eax
0042aa24  mov      dword ptr [ebp - 0x688], 0x1c
0042aa2e  call     0x4ac060
0042aa33  jmp      0x42aa6a
0042aa35  mov      ecx, dword ptr [ebp - 0x6a4]
0042aa3b  mov      dword ptr [ebp - 0x8a4], ecx
0042aa41  lea      eax, [ebp - 0x378]
0042aa47  mov      dword ptr [esp], eax
0042aa4a  mov      dword ptr [ebp - 0x688], 0
0042aa54  call     0x4aaf8c
0042aa59  mov      ebx, dword ptr [ebp - 0x8a4]
0042aa5f  mov      dword ptr [ebp - 0x6a4], ebx
0042aa65  jmp      0x42ac59
0042aa6a  lea      eax, [ebp - 0x378]
0042aa70  mov      dword ptr [esp], eax
0042aa73  mov      dword ptr [ebp - 0x688], 0x1f
0042aa7d  call     0x4aaf8c
0042aa82  lea      eax, [ebp - 0x388]
0042aa88  mov      dword ptr [esp], eax
0042aa8b  call     0x492c38
0042aa90  lea      eax, [ebp - 0x388]
0042aa96  mov      dword ptr [esp + 8], eax
0042aa9a  mov      dword ptr [esp + 4], 0x4c11b3
0042aaa2  lea      eax, [ebp - 0x378]
0042aaa8  mov      dword ptr [esp], eax
0042aaab  mov      dword ptr [ebp - 0x688], 0x18
0042aab5  call     0x49c2d4
0042aaba  lea      edx, [ebp - 0x378]
0042aac0  mov      eax, dword ptr [ebp - 0x624]
0042aac6  mov      dword ptr [esp + 0x10], eax
0042aaca  mov      eax, dword ptr [ebp - 0x62c]
0042aad0  mov      dword ptr [esp + 0xc], eax
0042aad4  mov      dword ptr [esp + 8], edx
0042aad8  mov      dword ptr [esp + 4], 0x4c0f5c
0042aae0  mov      eax, dword ptr [ebp + 8]
0042aae3  mov      dword ptr [esp], eax
0042aae6  mov      dword ptr [ebp - 0x688], 0x17
0042aaf0  call     0x4154be
0042aaf5  fstp     st(0)
0042aaf7  jmp      0x42ab2b
0042aaf9  mov      eax, dword ptr [ebp - 0x6a4]
0042aaff  mov      dword ptr [ebp - 0x8a8], eax
0042ab05  lea      eax, [ebp - 0x378]
0042ab0b  mov      dword ptr [esp], eax
0042ab0e  mov      dword ptr [ebp - 0x688], 0
0042ab18  call     0x49caf4
0042ab1d  mov      edx, dword ptr [ebp - 0x8a8]

# ---- 0x0042ab70 .. 0x0042ac90 ----
0042ab70  lea      eax, [ebp - 0x388]
0042ab76  mov      dword ptr [esp], eax
0042ab79  call     0x492c68
0042ab7e  mov      dword ptr [ebp - 0x64c], 0
0042ab88  mov      eax, dword ptr [ebp - 0x64c]
0042ab8e  cmp      eax, dword ptr [ebp - 0x5dc]
0042ab94  jge      0x42ac8b
0042ab9a  mov      eax, dword ptr [ebp - 0x64c]
0042aba0  mov      dword ptr [esp + 4], eax
0042aba4  mov      dword ptr [esp], 0x4c7160
0042abab  mov      dword ptr [ebp - 0x688], 0x1f
0042abb5  call     0x4ac330
0042abba  mov      edx, eax
0042abbc  mov      eax, dword ptr [ebp - 0x64c]
0042abc2  mov      ecx, dword ptr [ebp - 0x83c]
0042abc8  fld      qword ptr [ecx + eax*8]
0042abcb  fstp     qword ptr [edx]
0042abcd  mov      eax, dword ptr [ebp - 0x64c]
0042abd3  mov      dword ptr [esp + 4], eax
0042abd7  mov      dword ptr [esp], 0x4c7148
0042abde  call     0x4ac330
0042abe3  mov      ecx, eax
0042abe5  mov      eax, dword ptr [ebp - 0x64c]
0042abeb  mov      edx, dword ptr [ebp - 0x64c]
0042abf1  mov      ebx, dword ptr [ebp - 0x844]
0042abf7  fld      qword ptr [ebx + eax*8]
0042abfa  mov      eax, dword ptr [ebp - 0x840]
0042ac00  fsub     qword ptr [eax + edx*8]
0042ac03  fstp     qword ptr [ecx]
0042ac05  mov      eax, dword ptr [ebp - 0x64c]
0042ac0b  mov      dword ptr [esp + 4], eax
0042ac0f  mov      dword ptr [esp], 0x4c7148
0042ac16  call     0x4ac330
0042ac1b  fld      qword ptr [eax]
0042ac1d  fldz     
0042ac1f  fucompp  
0042ac21  fnstsw   ax
0042ac23  sahf     
0042ac24  ja       0x42ac28
0042ac26  jmp      0x42ac4c
0042ac28  mov      eax, dword ptr [ebp - 0x64c]
0042ac2e  mov      dword ptr [esp + 4], eax
0042ac32  mov      dword ptr [esp], 0x4c7148
0042ac39  mov      dword ptr [ebp - 0x688], 0x1f
0042ac43  call     0x4ac330
0042ac48  fldz     
0042ac4a  fstp     qword ptr [eax]
0042ac4c  lea      eax, [ebp - 0x64c]
0042ac52  inc      dword ptr [eax]
0042ac54  jmp      0x42ab88
0042ac59  mov      edx, dword ptr [ebp - 0x6a4]
0042ac5f  mov      dword ptr [ebp - 0x8b0], edx
0042ac65  lea      eax, [ebp - 0x368]
0042ac6b  mov      dword ptr [esp], eax
0042ac6e  mov      dword ptr [ebp - 0x688], 0
0042ac78  call     0x4aaf8c
0042ac7d  mov      ecx, dword ptr [ebp - 0x8b0]
0042ac83  mov      dword ptr [ebp - 0x6a4], ecx
0042ac89  jmp      0x42aca5
0042ac8b  lea      eax, [ebp - 0x368]

# ---- 0x0042af90 .. 0x0042b1b0 ----
0042af92  call     0x49c384
0042af97  lea      eax, [ebp - 0x648]
0042af9d  mov      dword ptr [esp + 0x34], 0
0042afa5  fld      qword ptr [ebp - 0x30]
0042afa8  fstp     qword ptr [esp + 0x2c]
0042afac  fld      qword ptr [ebp - 0x28]
0042afaf  fstp     qword ptr [esp + 0x24]
0042afb3  fld      qword ptr [ebp - 0x20]
0042afb6  fstp     qword ptr [esp + 0x1c]
0042afba  mov      dword ptr [esp + 0x18], 0
0042afc2  mov      dword ptr [esp + 0x14], 1
0042afca  mov      ecx, dword ptr [ebp - 0x8c4]
0042afd0  mov      dword ptr [esp + 0x10], ecx
0042afd4  mov      ebx, dword ptr [ebp - 0x8c8]
0042afda  mov      dword ptr [esp + 0xc], ebx
0042afde  mov      edx, dword ptr [ebp - 0x8cc]
0042afe4  mov      dword ptr [esp + 8], edx
0042afe8  mov      dword ptr [esp + 4], eax
0042afec  mov      eax, dword ptr [ebp + 8]
0042afef  mov      dword ptr [esp], eax
0042aff2  mov      dword ptr [ebp - 0x688], 0xf
0042affc  call     0x423262
0042b001  jmp      0x42b035
0042b003  mov      ecx, dword ptr [ebp - 0x6a4]
0042b009  mov      dword ptr [ebp - 0x8d0], ecx
0042b00f  lea      eax, [ebp - 0x648]
0042b015  mov      dword ptr [esp], eax
0042b018  mov      dword ptr [ebp - 0x688], 0
0042b022  call     0x49caf4
0042b027  mov      ebx, dword ptr [ebp - 0x8d0]
0042b02d  mov      dword ptr [ebp - 0x6a4], ebx
0042b033  jmp      0x42b04f
0042b035  lea      eax, [ebp - 0x648]
0042b03b  mov      dword ptr [esp], eax
0042b03e  mov      dword ptr [ebp - 0x688], 0x10
0042b048  call     0x49caf4
0042b04d  jmp      0x42b081
0042b04f  mov      eax, dword ptr [ebp - 0x6a4]
0042b055  mov      dword ptr [ebp - 0x8d4], eax
0042b05b  lea      eax, [ebp - 0x388]
0042b061  mov      dword ptr [esp], eax
0042b064  mov      dword ptr [ebp - 0x688], 0
0042b06e  call     0x4aaf8c
0042b073  mov      edx, dword ptr [ebp - 0x8d4]
0042b079  mov      dword ptr [ebp - 0x6a4], edx
0042b07f  jmp      0x42b09b
0042b081  lea      eax, [ebp - 0x388]
0042b087  mov      dword ptr [esp], eax
0042b08a  mov      dword ptr [ebp - 0x688], 0x11
0042b094  call     0x4aaf8c
0042b099  jmp      0x42b0cd
0042b09b  mov      ecx, dword ptr [ebp - 0x6a4]
0042b0a1  mov      dword ptr [ebp - 0x8d8], ecx
0042b0a7  lea      eax, [ebp - 0x378]
0042b0ad  mov      dword ptr [esp], eax
0042b0b0  mov      dword ptr [ebp - 0x688], 0
0042b0ba  call     0x4ac060
0042b0bf  mov      ebx, dword ptr [ebp - 0x8d8]
0042b0c5  mov      dword ptr [ebp - 0x6a4], ebx
0042b0cb  jmp      0x42b0e7
0042b0cd  lea      eax, [ebp - 0x378]
0042b0d3  mov      dword ptr [esp], eax
0042b0d6  mov      dword ptr [ebp - 0x688], 0x12
0042b0e0  call     0x4ac060
0042b0e5  jmp      0x42b11c
0042b0e7  mov      eax, dword ptr [ebp - 0x6a4]
0042b0ed  mov      dword ptr [ebp - 0x8dc], eax
0042b0f3  lea      eax, [ebp - 0x368]
0042b0f9  mov      dword ptr [esp], eax
0042b0fc  mov      dword ptr [ebp - 0x688], 0
0042b106  call     0x4aaf8c
0042b10b  mov      edx, dword ptr [ebp - 0x8dc]
0042b111  mov      dword ptr [ebp - 0x6a4], edx
0042b117  jmp      0x42be23
0042b11c  lea      eax, [ebp - 0x368]
0042b122  mov      dword ptr [esp], eax
0042b125  mov      dword ptr [ebp - 0x688], 0x15
0042b12f  call     0x4aaf8c
0042b134  lea      eax, [ebp - 0x378]
0042b13a  mov      dword ptr [esp], eax
0042b13d  call     0x492c38
0042b142  lea      eax, [ebp - 0x378]
0042b148  mov      dword ptr [esp + 8], eax
0042b14c  mov      dword ptr [esp + 4], 0x4c11b3
0042b154  lea      eax, [ebp - 0x368]
0042b15a  mov      dword ptr [esp], eax
0042b15d  mov      dword ptr [ebp - 0x688], 0xe
0042b167  call     0x49c2d4
0042b16c  lea      edx, [ebp - 0x368]
0042b172  mov      eax, dword ptr [ebp - 0x624]
0042b178  mov      dword ptr [esp + 0x10], eax
0042b17c  mov      eax, dword ptr [ebp - 0x630]
0042b182  mov      dword ptr [esp + 0xc], eax
0042b186  mov      dword ptr [esp + 8], edx
0042b18a  mov      dword ptr [esp + 4], 0x4c0f5c
0042b192  mov      eax, dword ptr [ebp + 8]
0042b195  mov      dword ptr [esp], eax
0042b198  mov      dword ptr [ebp - 0x688], 0xd
0042b1a2  call     0x4154be
0042b1a7  fstp     st(0)
0042b1a9  jmp      0x42b1dd
0042b1ab  mov      ecx, dword ptr [ebp - 0x6a4]

# ---- 0x0042b3a0 .. 0x0042b6a0 ----
0042b3a4  mov      dword ptr [esp + 4], 0x4c0ed6
0042b3ac  mov      dword ptr [esp], eax
0042b3af  call     0x49cc54
0042b3b4  mov      dword ptr [esp + 4], 1
0042b3bc  lea      eax, [ebp - 0x368]
0042b3c2  mov      dword ptr [esp], eax
0042b3c5  call     0x4ab25c
0042b3ca  mov      dword ptr [esp + 4], 0x4c0ecc
0042b3d2  mov      dword ptr [esp], eax
0042b3d5  call     0x49cc54
0042b3da  lea      eax, [ebp - 0x368]
0042b3e0  mov      dword ptr [esp + 4], eax
0042b3e4  lea      eax, [ebp - 0x378]
0042b3ea  mov      dword ptr [esp], eax
0042b3ed  call     0x4aabec
0042b3f2  lea      eax, [ebp - 0x378]
0042b3f8  mov      dword ptr [ebp - 0x8f4], eax
0042b3fe  mov      dword ptr [esp + 4], 0x4c7130
0042b406  lea      eax, [ebp - 0x388]
0042b40c  mov      dword ptr [esp], eax
0042b40f  mov      dword ptr [ebp - 0x688], 8
0042b419  call     0x4abe30
0042b41e  lea      edx, [ebp - 0x388]
0042b424  mov      dword ptr [ebp - 0x8f8], edx
0042b42a  mov      dword ptr [esp + 4], 0x4c72cc
0042b432  lea      eax, [ebp - 0x648]
0042b438  mov      dword ptr [esp], eax
0042b43b  mov      dword ptr [ebp - 0x688], 7
0042b445  call     0x4aabec
0042b44a  lea      ecx, [ebp - 0x648]
0042b450  mov      dword ptr [ebp - 0x8fc], ecx
0042b456  mov      dword ptr [esp + 4], 0x4c72b0
0042b45e  lea      eax, [ebp - 0x608]
0042b464  mov      dword ptr [esp], eax
0042b467  mov      dword ptr [ebp - 0x688], 6
0042b471  call     0x49c384
0042b476  lea      eax, [ebp - 0x608]
0042b47c  mov      dword ptr [esp + 0x34], 0
0042b484  fld      qword ptr [ebp - 0x30]
0042b487  fstp     qword ptr [esp + 0x2c]
0042b48b  fld      qword ptr [ebp - 0x28]
0042b48e  fstp     qword ptr [esp + 0x24]
0042b492  fld      qword ptr [ebp - 0x20]
0042b495  fstp     qword ptr [esp + 0x1c]
0042b499  mov      dword ptr [esp + 0x18], 0
0042b4a1  mov      dword ptr [esp + 0x14], 1
0042b4a9  mov      ebx, dword ptr [ebp - 0x8f4]
0042b4af  mov      dword ptr [esp + 0x10], ebx
0042b4b3  mov      edx, dword ptr [ebp - 0x8f8]
0042b4b9  mov      dword ptr [esp + 0xc], edx
0042b4bd  mov      ecx, dword ptr [ebp - 0x8fc]
0042b4c3  mov      dword ptr [esp + 8], ecx
0042b4c7  mov      dword ptr [esp + 4], eax
0042b4cb  mov      eax, dword ptr [ebp + 8]
0042b4ce  mov      dword ptr [esp], eax
0042b4d1  mov      dword ptr [ebp - 0x688], 5
0042b4db  call     0x423262
0042b4e0  jmp      0x42b514
0042b4e2  mov      ebx, dword ptr [ebp - 0x6a4]
0042b4e8  mov      dword ptr [ebp - 0x900], ebx
0042b4ee  lea      eax, [ebp - 0x608]
0042b4f4  mov      dword ptr [esp], eax
0042b4f7  mov      dword ptr [ebp - 0x688], 0
0042b501  call     0x49caf4
0042b506  mov      eax, dword ptr [ebp - 0x900]
0042b50c  mov      dword ptr [ebp - 0x6a4], eax
0042b512  jmp      0x42b52e
0042b514  lea      eax, [ebp - 0x608]
0042b51a  mov      dword ptr [esp], eax
0042b51d  mov      dword ptr [ebp - 0x688], 6
0042b527  call     0x49caf4
0042b52c  jmp      0x42b560
0042b52e  mov      edx, dword ptr [ebp - 0x6a4]
0042b534  mov      dword ptr [ebp - 0x904], edx
0042b53a  lea      eax, [ebp - 0x648]
0042b540  mov      dword ptr [esp], eax
0042b543  mov      dword ptr [ebp - 0x688], 0
0042b54d  call     0x4aaf8c
0042b552  mov      ecx, dword ptr [ebp - 0x904]
0042b558  mov      dword ptr [ebp - 0x6a4], ecx
0042b55e  jmp      0x42b57a
0042b560  lea      eax, [ebp - 0x648]
0042b566  mov      dword ptr [esp], eax
0042b569  mov      dword ptr [ebp - 0x688], 7
0042b573  call     0x4aaf8c
0042b578  jmp      0x42b5ac
0042b57a  mov      ebx, dword ptr [ebp - 0x6a4]
0042b580  mov      dword ptr [ebp - 0x908], ebx
0042b586  lea      eax, [ebp - 0x388]
0042b58c  mov      dword ptr [esp], eax
0042b58f  mov      dword ptr [ebp - 0x688], 0
0042b599  call     0x4ac060
0042b59e  mov      eax, dword ptr [ebp - 0x908]
0042b5a4  mov      dword ptr [ebp - 0x6a4], eax
0042b5aa  jmp      0x42b5c6
0042b5ac  lea      eax, [ebp - 0x388]
0042b5b2  mov      dword ptr [esp], eax
0042b5b5  mov      dword ptr [ebp - 0x688], 8
0042b5bf  call     0x4ac060
0042b5c4  jmp      0x42b5fb
0042b5c6  mov      edx, dword ptr [ebp - 0x6a4]
0042b5cc  mov      dword ptr [ebp - 0x90c], edx
0042b5d2  lea      eax, [ebp - 0x378]
0042b5d8  mov      dword ptr [esp], eax
0042b5db  mov      dword ptr [ebp - 0x688], 0
0042b5e5  call     0x4aaf8c
0042b5ea  mov      ecx, dword ptr [ebp - 0x90c]
0042b5f0  mov      dword ptr [ebp - 0x6a4], ecx
0042b5f6  jmp      0x42bdd7
0042b5fb  lea      eax, [ebp - 0x378]
0042b601  mov      dword ptr [esp], eax
0042b604  mov      dword ptr [ebp - 0x688], 0xb
0042b60e  call     0x4aaf8c
0042b613  lea      eax, [ebp - 0x388]
0042b619  mov      dword ptr [esp], eax
0042b61c  call     0x492c38
0042b621  lea      eax, [ebp - 0x388]
0042b627  mov      dword ptr [esp + 8], eax
0042b62b  mov      dword ptr [esp + 4], 0x4c11b3
0042b633  lea      eax, [ebp - 0x378]
0042b639  mov      dword ptr [esp], eax
0042b63c  mov      dword ptr [ebp - 0x688], 4
0042b646  call     0x49c2d4
0042b64b  lea      edx, [ebp - 0x378]
0042b651  mov      eax, dword ptr [ebp - 0x624]
0042b657  mov      dword ptr [esp + 0x10], eax
0042b65b  mov      eax, dword ptr [ebp - 0x634]
0042b661  mov      dword ptr [esp + 0xc], eax
0042b665  mov      dword ptr [esp + 8], edx
0042b669  mov      dword ptr [esp + 4], 0x4c0f5c
0042b671  mov      eax, dword ptr [ebp + 8]
0042b674  mov      dword ptr [esp], eax
0042b677  mov      dword ptr [ebp - 0x688], 3
0042b681  call     0x4154be
0042b686  fstp     st(0)
0042b688  jmp      0x42b6bc
0042b68a  mov      ebx, dword ptr [ebp - 0x6a4]
0042b690  mov      dword ptr [ebp - 0x910], ebx
0042b696  lea      eax, [ebp - 0x378]
0042b69c  mov      dword ptr [esp], eax
0042b69f  mov      dword ptr [ebp - 0x688], 0

# ---- 0x0042b7a0 .. 0x0042b88c ----
0042b7a0  mov      eax, dword ptr [ebp - 0x64c]
0042b7a6  cmp      eax, dword ptr [ebp - 0x5dc]
0042b7ac  jge      0x42bdbd
0042b7b2  mov      eax, dword ptr [ebp - 0x64c]
0042b7b8  mov      dword ptr [esp + 4], eax
0042b7bc  lea      eax, [ebp - 0x378]
0042b7c2  mov      dword ptr [esp], eax
0042b7c5  mov      dword ptr [ebp - 0x688], 1
0042b7cf  call     0x4ac330
0042b7d4  mov      edx, eax
0042b7d6  mov      eax, dword ptr [ebp - 0x64c]
0042b7dc  mov      ecx, dword ptr [ebp - 0x840]
0042b7e2  fld      qword ptr [ecx + eax*8]
0042b7e5  fmul     qword ptr [ebp - 0x550]
0042b7eb  mov      eax, dword ptr [ebp - 0x64c]
0042b7f1  mov      ebx, dword ptr [ebp - 0x848]
0042b7f7  fld      qword ptr [ebx + eax*8]
0042b7fa  fmul     qword ptr [ebp - 0x5c0]
0042b800  faddp    st(1)
0042b802  fld      qword ptr [ebp - 0x550]
0042b808  fadd     qword ptr [ebp - 0x5c0]
0042b80e  fdivp    st(1)
0042b810  fstp     qword ptr [edx]
0042b812  mov      eax, dword ptr [ebp - 0x64c]
0042b818  mov      dword ptr [esp + 4], eax
0042b81c  mov      dword ptr [esp], 0x4c7154
0042b823  call     0x4ac330
0042b828  mov      dword ptr [ebp - 0x91c], eax
0042b82e  mov      eax, dword ptr [ebp - 0x64c]
0042b834  mov      dword ptr [esp + 4], eax
0042b838  lea      eax, [ebp - 0x378]
0042b83e  mov      dword ptr [esp], eax
0042b841  call     0x4ac330
0042b846  mov      edx, dword ptr [ebp - 0x64c]
0042b84c  fld      qword ptr [eax]
0042b84e  mov      eax, dword ptr [ebp - 0x84c]
0042b854  fsub     qword ptr [eax + edx*8]
0042b857  mov      edx, dword ptr [ebp - 0x91c]
0042b85d  fstp     qword ptr [edx]
0042b85f  mov      eax, dword ptr [ebp - 0x64c]
0042b865  mov      dword ptr [esp + 4], eax
0042b869  mov      dword ptr [esp], 0x4c7154
0042b870  call     0x4ac330
0042b875  fld1     
0042b877  fsub     qword ptr [ebp - 0x550]
0042b87d  fld      qword ptr [eax]
0042b87f  fdivrp   st(1)
0042b881  fstp     qword ptr [eax]
0042b883  lea      eax, [ebp - 0x64c]
0042b889  inc      dword ptr [eax]
0042b88b  jmp      0x42b7a0

# ---- 0x0042be70 .. 0x0042bee0 ----
0042be70  jmp      0x42bede
0042be72  mov      dword ptr [ebp - 0x64c], 0
0042be7c  mov      eax, dword ptr [ebp - 0x64c]
0042be82  cmp      eax, dword ptr [ebp - 0x5dc]
0042be88  jge      0x42bede
0042be8a  mov      eax, dword ptr [ebp - 0x64c]
0042be90  mov      dword ptr [esp + 4], eax
0042be94  mov      dword ptr [esp], 0x4c7160
0042be9b  mov      dword ptr [ebp - 0x688], 0x40
0042bea5  call     0x4ac330
0042beaa  fild     dword ptr [ebp - 0x64c]
0042beb0  fmul     qword ptr [ebp - 0x30]
0042beb3  fld      qword ptr [ebp - 0x20]
0042beb6  fsubrp   st(1)
0042beb8  fstp     qword ptr [eax]
0042beba  mov      eax, dword ptr [ebp - 0x64c]
0042bec0  mov      dword ptr [esp + 4], eax
0042bec4  mov      dword ptr [esp], 0x4c7154
0042becb  call     0x4ac330
0042bed0  fldz     
0042bed2  fstp     qword ptr [eax]
0042bed4  lea      eax, [ebp - 0x64c]
0042beda  inc      dword ptr [eax]
0042bedc  jmp      0x42be7c
0042bede  cmp      byte ptr [0x4c71a0], 0

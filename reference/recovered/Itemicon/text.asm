; Recovered x86 instruction source for Itemicon.dll.
; Generated from the shipped binary; assembled bytes are verified exactly.
.386
.MODEL FLAT, STDCALL
OPTION CASEMAP:NONE
.CODE
recovered_text LABEL BYTE
    DB 0B8h,001h,000h,000h,000h ; 00001000 mov eax, 1
    DB 0C2h,00Ch,000h ; 00001005 ret 0xc
    DB 0CCh ; 00001008 int3
    DB 0CCh ; 00001009 int3
    DB 0CCh ; 0000100A int3
    DB 0CCh ; 0000100B int3
    DB 0CCh ; 0000100C int3
    DB 0CCh ; 0000100D int3
    DB 0CCh ; 0000100E int3
    DB 0CCh ; 0000100F int3
    DB 08Bh,044h,024h,008h ; 00001010 mov eax, dword ptr [esp + 8]
    DB 083h,0F8h,001h ; 00001014 cmp eax, 1
    DB 00Fh,085h,0FAh,000h,000h,000h ; 00001017 jne 0x1117
    DB 0FFh,015h,0E4h,080h,000h,010h ; 0000101D call dword ptr [0x100080e4]
    DB 083h,03Dh,044h,050h,000h,010h,000h ; 00001023 cmp dword ptr [0x10005044], 0
    DB 0A3h,04Ch,050h,000h,010h ; 0000102A mov dword ptr [0x1000504c], eax
    DB 075h,03Eh ; 0000102F jne 0x106f
    DB 03Ch,003h ; 00001031 cmp al, 3
    DB 075h,011h ; 00001033 jne 0x1046
    DB 0A9h,000h,000h,000h,080h ; 00001035 test eax, 0x80000000
    DB 074h,00Ah ; 0000103A je 0x1046
    DB 06Ah,002h ; 0000103C push 2
    DB 0E8h,02Dh,010h,000h,000h ; 0000103E call 0x2070
    DB 083h,0C4h,004h ; 00001043 add esp, 4
    DB 068h,008h,040h,000h,010h ; 00001046 push 0x10004008
    DB 0FFh,015h,0E0h,080h,000h,010h ; 0000104B call dword ptr [0x100080e0]
    DB 085h,0C0h ; 00001051 test eax, eax
    DB 074h,01Ah ; 00001053 je 0x106f
    DB 068h,000h,040h,000h,010h ; 00001055 push 0x10004000
    DB 050h ; 0000105A push eax
    DB 0FFh,015h,0DCh,080h,000h,010h ; 0000105B call dword ptr [0x100080dc]
    DB 085h,0C0h ; 00001061 test eax, eax
    DB 074h,00Ah ; 00001063 je 0x106f
    DB 06Ah,001h ; 00001065 push 1
    DB 0E8h,004h,010h,000h,000h ; 00001067 call 0x2070
    DB 083h,0C4h,004h ; 0000106C add esp, 4
    DB 0E8h,02Ch,005h,000h,000h ; 0000106F call 0x15a0
    DB 085h,0C0h ; 00001074 test eax, eax
    DB 075h,005h ; 00001076 jne 0x107d
    DB 033h,0C0h ; 00001078 xor eax, eax
    DB 0C2h,00Ch,000h ; 0000107A ret 0xc
    DB 033h,0D2h ; 0000107D xor edx, edx
    DB 08Bh,00Dh,04Ch,050h,000h,010h ; 0000107F mov ecx, dword ptr [0x1000504c]
    DB 08Ah,0D5h ; 00001085 mov dl, ch
    DB 08Bh,0C1h ; 00001087 mov eax, ecx
    DB 0C1h,0E9h,010h ; 00001089 shr ecx, 0x10
    DB 025h,0FFh,000h,000h,000h ; 0000108C and eax, 0xff
    DB 089h,015h,058h,050h,000h,010h ; 00001091 mov dword ptr [0x10005058], edx
    DB 0A3h,054h,050h,000h,010h ; 00001097 mov dword ptr [0x10005054], eax
    DB 0C1h,0E0h,008h ; 0000109C shl eax, 8
    DB 089h,00Dh,04Ch,050h,000h,010h ; 0000109F mov dword ptr [0x1000504c], ecx
    DB 003h,0C2h ; 000010A5 add eax, edx
    DB 0A3h,050h,050h,000h,010h ; 000010A7 mov dword ptr [0x10005050], eax
    DB 0E8h,01Fh,003h,000h,000h ; 000010AC call 0x13d0
    DB 085h,0C0h ; 000010B1 test eax, eax
    DB 075h,00Ah ; 000010B3 jne 0x10bf
    DB 0E8h,026h,005h,000h,000h ; 000010B5 call 0x15e0
    DB 033h,0C0h ; 000010BA xor eax, eax
    DB 0C2h,00Ch,000h ; 000010BC ret 0xc
    DB 0FFh,015h,034h,081h,000h,010h ; 000010BF call dword ptr [0x10008134]
    DB 0A3h,094h,073h,000h,010h ; 000010C5 mov dword ptr [0x10007394], eax
    DB 0E8h,011h,00Eh,000h,000h ; 000010CA call 0x1ee0
    DB 083h,03Dh,094h,073h,000h,010h,000h ; 000010CF cmp dword ptr [0x10007394], 0
    DB 0A3h,034h,050h,000h,010h ; 000010D6 mov dword ptr [0x10005034], eax
    DB 074h,02Bh ; 000010DB je 0x1108
    DB 085h,0C0h ; 000010DD test eax, eax
    DB 074h,027h ; 000010DF je 0x1108
    DB 0E8h,03Ah,005h,000h,000h ; 000010E1 call 0x1620
    DB 0E8h,0E5h,00Dh,000h,000h ; 000010E6 call 0x1ed0
    DB 0E8h,060h,008h,000h,000h ; 000010EB call 0x1950
    DB 0E8h,06Bh,007h,000h,000h ; 000010F0 call 0x1860
    DB 0E8h,076h,001h,000h,000h ; 000010F5 call 0x1270
    DB 0B8h,001h,000h,000h,000h ; 000010FA mov eax, 1
    DB 0FFh,005h,030h,050h,000h,010h ; 000010FF inc dword ptr [0x10005030]
    DB 0C2h,00Ch,000h ; 00001105 ret 0xc
    DB 0E8h,023h,003h,000h,000h ; 00001108 call 0x1430
    DB 0E8h,0CEh,004h,000h,000h ; 0000110D call 0x15e0
    DB 033h,0C0h ; 00001112 xor eax, eax
    DB 0C2h,00Ch,000h ; 00001114 ret 0xc
    DB 085h,0C0h ; 00001117 test eax, eax
    DB 075h,039h ; 00001119 jne 0x1154
    DB 0A1h,030h,050h,000h,010h ; 0000111B mov eax, dword ptr [0x10005030]
    DB 085h,0C0h ; 00001120 test eax, eax
    DB 07Eh,02Bh ; 00001122 jle 0x114f
    DB 048h ; 00001124 dec eax
    DB 083h,03Dh,084h,050h,000h,010h,000h ; 00001125 cmp dword ptr [0x10005084], 0
    DB 0A3h,030h,050h,000h,010h ; 0000112C mov dword ptr [0x10005030], eax
    DB 075h,005h ; 00001131 jne 0x1138
    DB 0E8h,088h,001h,000h,000h ; 00001133 call 0x12c0
    DB 0E8h,0C3h,006h,000h,000h ; 00001138 call 0x1800
    DB 0E8h,0EEh,002h,000h,000h ; 0000113D call 0x1430
    DB 0E8h,099h,004h,000h,000h ; 00001142 call 0x15e0
    DB 0B8h,001h,000h,000h,000h ; 00001147 mov eax, 1
    DB 0C2h,00Ch,000h ; 0000114C ret 0xc
    DB 033h,0C0h ; 0000114F xor eax, eax
    DB 0C2h,00Ch,000h ; 00001151 ret 0xc
    DB 083h,0F8h,003h ; 00001154 cmp eax, 3
    DB 075h,00Ah ; 00001157 jne 0x1163
    DB 06Ah,000h ; 00001159 push 0
    DB 0E8h,090h,003h,000h,000h ; 0000115B call 0x14f0
    DB 083h,0C4h,004h ; 00001160 add esp, 4
    DB 0B8h,001h,000h,000h,000h ; 00001163 mov eax, 1
    DB 0C2h,00Ch,000h ; 00001168 ret 0xc
    DB 0CCh ; 0000116B int3
    DB 0CCh ; 0000116C int3
    DB 0CCh ; 0000116D int3
    DB 0CCh ; 0000116E int3
    DB 0CCh ; 0000116F int3
    DB 053h ; 00001170 push ebx
    DB 0B8h,001h,000h,000h,000h ; 00001171 mov eax, 1
    DB 08Bh,05Ch,024h,00Ch ; 00001176 mov ebx, dword ptr [esp + 0xc]
    DB 056h ; 0000117A push esi
    DB 057h ; 0000117B push edi
    DB 085h,0DBh ; 0000117C test ebx, ebx
    DB 055h ; 0000117E push ebp
    DB 075h,012h ; 0000117F jne 0x1193
    DB 083h,03Dh,030h,050h,000h,010h,000h ; 00001181 cmp dword ptr [0x10005030], 0
    DB 075h,009h ; 00001188 jne 0x1193
    DB 033h,0C0h ; 0000118A xor eax, eax
    DB 05Dh ; 0000118C pop ebp
    DB 05Fh ; 0000118D pop edi
    DB 05Eh ; 0000118E pop esi
    DB 05Bh ; 0000118F pop ebx
    DB 0C2h,00Ch,000h ; 00001190 ret 0xc
    DB 083h,0FBh,001h ; 00001193 cmp ebx, 1
    DB 074h,005h ; 00001196 je 0x119d
    DB 083h,0FBh,002h ; 00001198 cmp ebx, 2
    DB 075h,03Ah ; 0000119B jne 0x11d7
    DB 08Bh,00Dh,098h,073h,000h,010h ; 0000119D mov ecx, dword ptr [0x10007398]
    DB 085h,0C9h ; 000011A3 test ecx, ecx
    DB 074h,00Fh ; 000011A5 je 0x11b6
    DB 08Bh,07Ch,024h,01Ch ; 000011A7 mov edi, dword ptr [esp + 0x1c]
    DB 08Bh,074h,024h,014h ; 000011AB mov esi, dword ptr [esp + 0x14]
    DB 057h ; 000011AF push edi
    DB 053h ; 000011B0 push ebx
    DB 056h ; 000011B1 push esi
    DB 0FFh,0D1h ; 000011B2 call ecx
    DB 0EBh,008h ; 000011B4 jmp 0x11be
    DB 08Bh,074h,024h,014h ; 000011B6 mov esi, dword ptr [esp + 0x14]
    DB 08Bh,07Ch,024h,01Ch ; 000011BA mov edi, dword ptr [esp + 0x1c]
    DB 085h,0C0h ; 000011BE test eax, eax
    DB 074h,00Ch ; 000011C0 je 0x11ce
    DB 057h ; 000011C2 push edi
    DB 053h ; 000011C3 push ebx
    DB 056h ; 000011C4 push esi
    DB 0E8h,046h,0FEh,0FFh,0FFh ; 000011C5 call 0x1010
    DB 085h,0C0h ; 000011CA test eax, eax
    DB 075h,011h ; 000011CC jne 0x11df
    DB 033h,0C0h ; 000011CE xor eax, eax
    DB 05Dh ; 000011D0 pop ebp
    DB 05Fh ; 000011D1 pop edi
    DB 05Eh ; 000011D2 pop esi
    DB 05Bh ; 000011D3 pop ebx
    DB 0C2h,00Ch,000h ; 000011D4 ret 0xc
    DB 08Bh,074h,024h,014h ; 000011D7 mov esi, dword ptr [esp + 0x14]
    DB 08Bh,07Ch,024h,01Ch ; 000011DB mov edi, dword ptr [esp + 0x1c]
    DB 057h ; 000011DF push edi
    DB 053h ; 000011E0 push ebx
    DB 056h ; 000011E1 push esi
    DB 0E8h,019h,0FEh,0FFh,0FFh ; 000011E2 call 0x1000
    DB 08Bh,0E8h ; 000011E7 mov ebp, eax
    DB 083h,0FBh,001h ; 000011E9 cmp ebx, 1
    DB 075h,00Dh ; 000011EC jne 0x11fb
    DB 085h,0EDh ; 000011EE test ebp, ebp
    DB 075h,009h ; 000011F0 jne 0x11fb
    DB 057h ; 000011F2 push edi
    DB 06Ah,000h ; 000011F3 push 0
    DB 056h ; 000011F5 push esi
    DB 0E8h,015h,0FEh,0FFh,0FFh ; 000011F6 call 0x1010
    DB 085h,0DBh ; 000011FB test ebx, ebx
    DB 074h,005h ; 000011FD je 0x1204
    DB 083h,0FBh,003h ; 000011FF cmp ebx, 3
    DB 075h,022h ; 00001202 jne 0x1226
    DB 057h ; 00001204 push edi
    DB 053h ; 00001205 push ebx
    DB 056h ; 00001206 push esi
    DB 0E8h,004h,0FEh,0FFh,0FFh ; 00001207 call 0x1010
    DB 085h,0C0h ; 0000120C test eax, eax
    DB 075h,002h ; 0000120E jne 0x1212
    DB 033h,0EDh ; 00001210 xor ebp, ebp
    DB 085h,0EDh ; 00001212 test ebp, ebp
    DB 074h,010h ; 00001214 je 0x1226
    DB 0A1h,098h,073h,000h,010h ; 00001216 mov eax, dword ptr [0x10007398]
    DB 085h,0C0h ; 0000121B test eax, eax
    DB 074h,007h ; 0000121D je 0x1226
    DB 057h ; 0000121F push edi
    DB 053h ; 00001220 push ebx
    DB 056h ; 00001221 push esi
    DB 0FFh,0D0h ; 00001222 call eax
    DB 08Bh,0E8h ; 00001224 mov ebp, eax
    DB 08Bh,0C5h ; 00001226 mov eax, ebp
    DB 05Dh ; 00001228 pop ebp
    DB 05Fh ; 00001229 pop edi
    DB 05Eh ; 0000122A pop esi
    DB 05Bh ; 0000122B pop ebx
    DB 0C2h,00Ch,000h ; 0000122C ret 0xc
    DB 0CCh ; 0000122F int3
    DB 0A1h,040h,050h,000h,010h ; 00001230 mov eax, dword ptr [0x10005040]
    DB 083h,0F8h,001h ; 00001235 cmp eax, 1
    DB 074h,00Dh ; 00001238 je 0x1247
    DB 085h,0C0h ; 0000123A test eax, eax
    DB 075h,00Eh ; 0000123C jne 0x124c
    DB 083h,03Dh,044h,050h,000h,010h,001h ; 0000123E cmp dword ptr [0x10005044], 1
    DB 075h,005h ; 00001245 jne 0x124c
    DB 0E8h,034h,00Eh,000h,000h ; 00001247 call 0x2080
    DB 08Bh,044h,024h,004h ; 0000124C mov eax, dword ptr [esp + 4]
    DB 050h ; 00001250 push eax
    DB 0E8h,06Ah,00Eh,000h,000h ; 00001251 call 0x20c0
    DB 083h,0C4h,004h ; 00001256 add esp, 4
    DB 068h,0FFh,000h,000h,000h ; 00001259 push 0xff
    DB 0FFh,015h,03Ch,050h,000h,010h ; 0000125E call dword ptr [0x1000503c]
    DB 083h,0C4h,004h ; 00001264 add esp, 4
    DB 0C3h ; 00001267 ret
    DB 0CCh ; 00001268 int3
    DB 0CCh ; 00001269 int3
    DB 0CCh ; 0000126A int3
    DB 0CCh ; 0000126B int3
    DB 0CCh ; 0000126C int3
    DB 0CCh ; 0000126D int3
    DB 0CCh ; 0000126E int3
    DB 0CCh ; 0000126F int3
    DB 0A1h,090h,073h,000h,010h ; 00001270 mov eax, dword ptr [0x10007390]
    DB 085h,0C0h ; 00001275 test eax, eax
    DB 074h,002h ; 00001277 je 0x127b
    DB 0FFh,0D0h ; 00001279 call eax
    DB 068h,010h,050h,000h,010h ; 0000127B push 0x10005010
    DB 068h,008h,050h,000h,010h ; 00001280 push 0x10005008
    DB 0E8h,026h,001h,000h,000h ; 00001285 call 0x13b0
    DB 083h,0C4h,008h ; 0000128A add esp, 8
    DB 068h,004h,050h,000h,010h ; 0000128D push 0x10005004
    DB 068h,000h,050h,000h,010h ; 00001292 push 0x10005000
    DB 0E8h,014h,001h,000h,000h ; 00001297 call 0x13b0
    DB 083h,0C4h,008h ; 0000129C add esp, 8
    DB 0C3h ; 0000129F ret
    DB 08Bh,044h,024h,004h ; 000012A0 mov eax, dword ptr [esp + 4]
    DB 06Ah,000h ; 000012A4 push 0
    DB 06Ah,001h ; 000012A6 push 1
    DB 050h ; 000012A8 push eax
    DB 0E8h,022h,000h,000h,000h ; 000012A9 call 0x12d0
    DB 083h,0C4h,00Ch ; 000012AE add esp, 0xc
    DB 0C3h ; 000012B1 ret
    DB 0CCh ; 000012B2 int3
    DB 0CCh ; 000012B3 int3
    DB 0CCh ; 000012B4 int3
    DB 0CCh ; 000012B5 int3
    DB 0CCh ; 000012B6 int3
    DB 0CCh ; 000012B7 int3
    DB 0CCh ; 000012B8 int3
    DB 0CCh ; 000012B9 int3
    DB 0CCh ; 000012BA int3
    DB 0CCh ; 000012BB int3
    DB 0CCh ; 000012BC int3
    DB 0CCh ; 000012BD int3
    DB 0CCh ; 000012BE int3
    DB 0CCh ; 000012BF int3
    DB 06Ah,001h ; 000012C0 push 1
    DB 06Ah,000h ; 000012C2 push 0
    DB 06Ah,000h ; 000012C4 push 0
    DB 0E8h,005h,000h,000h,000h ; 000012C6 call 0x12d0
    DB 083h,0C4h,00Ch ; 000012CB add esp, 0xc
    DB 0C3h ; 000012CE ret
    DB 0CCh ; 000012CF int3
    DB 053h ; 000012D0 push ebx
    DB 056h ; 000012D1 push esi
    DB 057h ; 000012D2 push edi
    DB 0E8h,0B8h,000h,000h,000h ; 000012D3 call 0x1390
    DB 083h,03Dh,088h,050h,000h,010h,001h ; 000012D8 cmp dword ptr [0x10005088], 1
    DB 08Bh,074h,024h,010h ; 000012DF mov esi, dword ptr [esp + 0x10]
    DB 075h,00Eh ; 000012E3 jne 0x12f3
    DB 056h ; 000012E5 push esi
    DB 0FFh,015h,0F0h,080h,000h,010h ; 000012E6 call dword ptr [0x100080f0]
    DB 050h ; 000012EC push eax
    DB 0FFh,015h,0ECh,080h,000h,010h ; 000012ED call dword ptr [0x100080ec]
    DB 0C7h,005h,084h,050h,000h,010h,001h,000h,000h,000h ; 000012F3 mov dword ptr [0x10005084], 1
    DB 083h,07Ch,024h,014h,000h ; 000012FD cmp dword ptr [esp + 0x14], 0
    DB 08Bh,05Ch,024h,018h ; 00001302 mov ebx, dword ptr [esp + 0x18]
    DB 088h,01Dh,080h,050h,000h,010h ; 00001306 mov byte ptr [0x10005080], bl
    DB 075h,03Fh ; 0000130C jne 0x134d
    DB 083h,03Dh,08Ch,073h,000h,010h,000h ; 0000130E cmp dword ptr [0x1000738c], 0
    DB 074h,024h ; 00001315 je 0x133b
    DB 08Bh,03Dh,088h,073h,000h,010h ; 00001317 mov edi, dword ptr [0x10007388]
    DB 083h,0EFh,004h ; 0000131D sub edi, 4
    DB 03Bh,03Dh,08Ch,073h,000h,010h ; 00001320 cmp edi, dword ptr [0x1000738c]
    DB 072h,013h ; 00001326 jb 0x133b
    DB 08Bh,007h ; 00001328 mov eax, dword ptr [edi]
    DB 085h,0C0h ; 0000132A test eax, eax
    DB 074h,002h ; 0000132C je 0x1330
    DB 0FFh,0D0h ; 0000132E call eax
    DB 083h,0EFh,004h ; 00001330 sub edi, 4
    DB 03Bh,03Dh,08Ch,073h,000h,010h ; 00001333 cmp edi, dword ptr [0x1000738c]
    DB 073h,0EDh ; 00001339 jae 0x1328
    DB 068h,01Ch,050h,000h,010h ; 0000133B push 0x1000501c
    DB 068h,014h,050h,000h,010h ; 00001340 push 0x10005014
    DB 0E8h,066h,000h,000h,000h ; 00001345 call 0x13b0
    DB 083h,0C4h,008h ; 0000134A add esp, 8
    DB 068h,024h,050h,000h,010h ; 0000134D push 0x10005024
    DB 068h,020h,050h,000h,010h ; 00001352 push 0x10005020
    DB 0E8h,054h,000h,000h,000h ; 00001357 call 0x13b0
    DB 083h,0C4h,008h ; 0000135C add esp, 8
    DB 085h,0DBh ; 0000135F test ebx, ebx
    DB 074h,009h ; 00001361 je 0x136c
    DB 0E8h,038h,000h,000h,000h ; 00001363 call 0x13a0
    DB 05Fh ; 00001368 pop edi
    DB 05Eh ; 00001369 pop esi
    DB 05Bh ; 0000136A pop ebx
    DB 0C3h ; 0000136B ret
    DB 0C7h,005h,088h,050h,000h,010h,001h,000h,000h,000h ; 0000136C mov dword ptr [0x10005088], 1
    DB 056h ; 00001376 push esi
    DB 0FFh,015h,0E8h,080h,000h,010h ; 00001377 call dword ptr [0x100080e8]
    DB 05Fh ; 0000137D pop edi
    DB 05Eh ; 0000137E pop esi
    DB 05Bh ; 0000137F pop ebx
    DB 0C3h ; 00001380 ret
    DB 0CCh ; 00001381 int3
    DB 0CCh ; 00001382 int3
    DB 0CCh ; 00001383 int3
    DB 0CCh ; 00001384 int3
    DB 0CCh ; 00001385 int3
    DB 0CCh ; 00001386 int3
    DB 0CCh ; 00001387 int3
    DB 0CCh ; 00001388 int3
    DB 0CCh ; 00001389 int3
    DB 0CCh ; 0000138A int3
    DB 0CCh ; 0000138B int3
    DB 0CCh ; 0000138C int3
    DB 0CCh ; 0000138D int3
    DB 0CCh ; 0000138E int3
    DB 0CCh ; 0000138F int3
    DB 06Ah,00Dh ; 00001390 push 0xd
    DB 0E8h,0C9h,00Fh,000h,000h ; 00001392 call 0x2360
    DB 083h,0C4h,004h ; 00001397 add esp, 4
    DB 0C3h ; 0000139A ret
    DB 0CCh ; 0000139B int3
    DB 0CCh ; 0000139C int3
    DB 0CCh ; 0000139D int3
    DB 0CCh ; 0000139E int3
    DB 0CCh ; 0000139F int3
    DB 06Ah,00Dh ; 000013A0 push 0xd
    DB 0E8h,029h,010h,000h,000h ; 000013A2 call 0x23d0
    DB 083h,0C4h,004h ; 000013A7 add esp, 4
    DB 0C3h ; 000013AA ret
    DB 0CCh ; 000013AB int3
    DB 0CCh ; 000013AC int3
    DB 0CCh ; 000013AD int3
    DB 0CCh ; 000013AE int3
    DB 0CCh ; 000013AF int3
    DB 056h ; 000013B0 push esi
    DB 057h ; 000013B1 push edi
    DB 08Bh,07Ch,024h,010h ; 000013B2 mov edi, dword ptr [esp + 0x10]
    DB 08Bh,074h,024h,00Ch ; 000013B6 mov esi, dword ptr [esp + 0xc]
    DB 03Bh,0FEh ; 000013BA cmp edi, esi
    DB 076h,00Fh ; 000013BC jbe 0x13cd
    DB 08Bh,006h ; 000013BE mov eax, dword ptr [esi]
    DB 085h,0C0h ; 000013C0 test eax, eax
    DB 074h,002h ; 000013C2 je 0x13c6
    DB 0FFh,0D0h ; 000013C4 call eax
    DB 083h,0C6h,004h ; 000013C6 add esi, 4
    DB 03Bh,0FEh ; 000013C9 cmp edi, esi
    DB 077h,0F1h ; 000013CB ja 0x13be
    DB 05Fh ; 000013CD pop edi
    DB 05Eh ; 000013CE pop esi
    DB 0C3h ; 000013CF ret
    DB 056h ; 000013D0 push esi
    DB 0E8h,0EAh,00Eh,000h,000h ; 000013D1 call 0x22c0
    DB 0FFh,015h,0FCh,080h,000h,010h ; 000013D6 call dword ptr [0x100080fc]
    DB 0A3h,08Ch,050h,000h,010h ; 000013DC mov dword ptr [0x1000508c], eax
    DB 083h,0F8h,0FFh ; 000013E1 cmp eax, -1
    DB 075h,004h ; 000013E4 jne 0x13ea
    DB 033h,0C0h ; 000013E6 xor eax, eax
    DB 05Eh ; 000013E8 pop esi
    DB 0C3h ; 000013E9 ret
    DB 06Ah,074h ; 000013EA push 0x74
    DB 06Ah,001h ; 000013EC push 1
    DB 0E8h,0DDh,010h,000h,000h ; 000013EE call 0x24d0
    DB 083h,0C4h,008h ; 000013F3 add esp, 8
    DB 08Bh,0F0h ; 000013F6 mov esi, eax
    DB 085h,0F6h ; 000013F8 test esi, esi
    DB 074h,030h ; 000013FA je 0x142c
    DB 056h ; 000013FC push esi
    DB 0A1h,08Ch,050h,000h,010h ; 000013FD mov eax, dword ptr [0x1000508c]
    DB 050h ; 00001402 push eax
    DB 0FFh,015h,0F8h,080h,000h,010h ; 00001403 call dword ptr [0x100080f8]
    DB 085h,0C0h ; 00001409 test eax, eax
    DB 074h,01Fh ; 0000140B je 0x142c
    DB 056h ; 0000140D push esi
    DB 0E8h,04Dh,000h,000h,000h ; 0000140E call 0x1460
    DB 083h,0C4h,004h ; 00001413 add esp, 4
    DB 0FFh,015h,0F4h,080h,000h,010h ; 00001416 call dword ptr [0x100080f4]
    DB 089h,006h ; 0000141C mov dword ptr [esi], eax
    DB 0B8h,001h,000h,000h,000h ; 0000141E mov eax, 1
    DB 0C7h,046h,004h,0FFh,0FFh,0FFh,0FFh ; 00001423 mov dword ptr [esi + 4], 0xffffffff
    DB 05Eh ; 0000142A pop esi
    DB 0C3h ; 0000142B ret
    DB 033h,0C0h ; 0000142C xor eax, eax
    DB 05Eh ; 0000142E pop esi
    DB 0C3h ; 0000142F ret
    DB 0E8h,0BBh,00Eh,000h,000h ; 00001430 call 0x22f0
    DB 0A1h,08Ch,050h,000h,010h ; 00001435 mov eax, dword ptr [0x1000508c]
    DB 083h,0F8h,0FFh ; 0000143A cmp eax, -1
    DB 074h,011h ; 0000143D je 0x1450
    DB 050h ; 0000143F push eax
    DB 0FFh,015h,000h,081h,000h,010h ; 00001440 call dword ptr [0x10008100]
    DB 0C7h,005h,08Ch,050h,000h,010h,0FFh,0FFh,0FFh,0FFh ; 00001446 mov dword ptr [0x1000508c], 0xffffffff
    DB 0C3h ; 00001450 ret
    DB 0CCh ; 00001451 int3
    DB 0CCh ; 00001452 int3
    DB 0CCh ; 00001453 int3
    DB 0CCh ; 00001454 int3
    DB 0CCh ; 00001455 int3
    DB 0CCh ; 00001456 int3
    DB 0CCh ; 00001457 int3
    DB 0CCh ; 00001458 int3
    DB 0CCh ; 00001459 int3
    DB 0CCh ; 0000145A int3
    DB 0CCh ; 0000145B int3
    DB 0CCh ; 0000145C int3
    DB 0CCh ; 0000145D int3
    DB 0CCh ; 0000145E int3
    DB 0CCh ; 0000145F int3
    DB 08Bh,044h,024h,004h ; 00001460 mov eax, dword ptr [esp + 4]
    DB 0C7h,040h,050h,038h,054h,000h,010h ; 00001464 mov dword ptr [eax + 0x50], 0x10005438
    DB 0C7h,040h,014h,001h,000h,000h,000h ; 0000146B mov dword ptr [eax + 0x14], 1
    DB 0C3h ; 00001472 ret
    DB 0CCh ; 00001473 int3
    DB 0CCh ; 00001474 int3
    DB 0CCh ; 00001475 int3
    DB 0CCh ; 00001476 int3
    DB 0CCh ; 00001477 int3
    DB 0CCh ; 00001478 int3
    DB 0CCh ; 00001479 int3
    DB 0CCh ; 0000147A int3
    DB 0CCh ; 0000147B int3
    DB 0CCh ; 0000147C int3
    DB 0CCh ; 0000147D int3
    DB 0CCh ; 0000147E int3
    DB 0CCh ; 0000147F int3
    DB 056h ; 00001480 push esi
    DB 057h ; 00001481 push edi
    DB 0FFh,015h,00Ch,081h,000h,010h ; 00001482 call dword ptr [0x1000810c]
    DB 08Bh,0F0h ; 00001488 mov esi, eax
    DB 0A1h,08Ch,050h,000h,010h ; 0000148A mov eax, dword ptr [0x1000508c]
    DB 050h ; 0000148F push eax
    DB 0FFh,015h,008h,081h,000h,010h ; 00001490 call dword ptr [0x10008108]
    DB 08Bh,0F8h ; 00001496 mov edi, eax
    DB 085h,0FFh ; 00001498 test edi, edi
    DB 075h,047h ; 0000149A jne 0x14e3
    DB 06Ah,074h ; 0000149C push 0x74
    DB 06Ah,001h ; 0000149E push 1
    DB 0E8h,02Bh,010h,000h,000h ; 000014A0 call 0x24d0
    DB 083h,0C4h,008h ; 000014A5 add esp, 8
    DB 08Bh,0F8h ; 000014A8 mov edi, eax
    DB 085h,0FFh ; 000014AA test edi, edi
    DB 074h,02Bh ; 000014AC je 0x14d9
    DB 057h ; 000014AE push edi
    DB 0A1h,08Ch,050h,000h,010h ; 000014AF mov eax, dword ptr [0x1000508c]
    DB 050h ; 000014B4 push eax
    DB 0FFh,015h,0F8h,080h,000h,010h ; 000014B5 call dword ptr [0x100080f8]
    DB 085h,0C0h ; 000014BB test eax, eax
    DB 074h,01Ah ; 000014BD je 0x14d9
    DB 057h ; 000014BF push edi
    DB 0E8h,09Bh,0FFh,0FFh,0FFh ; 000014C0 call 0x1460
    DB 083h,0C4h,004h ; 000014C5 add esp, 4
    DB 0FFh,015h,0F4h,080h,000h,010h ; 000014C8 call dword ptr [0x100080f4]
    DB 089h,007h ; 000014CE mov dword ptr [edi], eax
    DB 0C7h,047h,004h,0FFh,0FFh,0FFh,0FFh ; 000014D0 mov dword ptr [edi + 4], 0xffffffff
    DB 0EBh,00Ah ; 000014D7 jmp 0x14e3
    DB 06Ah,010h ; 000014D9 push 0x10
    DB 0E8h,050h,0FDh,0FFh,0FFh ; 000014DB call 0x1230
    DB 083h,0C4h,004h ; 000014E0 add esp, 4
    DB 056h ; 000014E3 push esi
    DB 0FFh,015h,004h,081h,000h,010h ; 000014E4 call dword ptr [0x10008104]
    DB 08Bh,0C7h ; 000014EA mov eax, edi
    DB 05Fh ; 000014EC pop edi
    DB 05Eh ; 000014ED pop esi
    DB 0C3h ; 000014EE ret
    DB 0CCh ; 000014EF int3
    DB 083h,03Dh,08Ch,050h,000h,010h,0FFh ; 000014F0 cmp dword ptr [0x1000508c], -1
    DB 056h ; 000014F7 push esi
    DB 00Fh,084h,091h,000h,000h,000h ; 000014F8 je 0x158f
    DB 08Bh,074h,024h,008h ; 000014FE mov esi, dword ptr [esp + 8]
    DB 085h,0F6h ; 00001502 test esi, esi
    DB 075h,012h ; 00001504 jne 0x1518
    DB 0A1h,08Ch,050h,000h,010h ; 00001506 mov eax, dword ptr [0x1000508c]
    DB 050h ; 0000150B push eax
    DB 0FFh,015h,008h,081h,000h,010h ; 0000150C call dword ptr [0x10008108]
    DB 08Bh,0F0h ; 00001512 mov esi, eax
    DB 085h,0F6h ; 00001514 test esi, esi
    DB 074h,069h ; 00001516 je 0x1581
    DB 08Bh,046h,024h ; 00001518 mov eax, dword ptr [esi + 0x24]
    DB 085h,0C0h ; 0000151B test eax, eax
    DB 074h,009h ; 0000151D je 0x1528
    DB 050h ; 0000151F push eax
    DB 0E8h,05Bh,010h,000h,000h ; 00001520 call 0x2580
    DB 083h,0C4h,004h ; 00001525 add esp, 4
    DB 08Bh,046h,028h ; 00001528 mov eax, dword ptr [esi + 0x28]
    DB 085h,0C0h ; 0000152B test eax, eax
    DB 074h,009h ; 0000152D je 0x1538
    DB 050h ; 0000152F push eax
    DB 0E8h,04Bh,010h,000h,000h ; 00001530 call 0x2580
    DB 083h,0C4h,004h ; 00001535 add esp, 4
    DB 08Bh,046h,030h ; 00001538 mov eax, dword ptr [esi + 0x30]
    DB 085h,0C0h ; 0000153B test eax, eax
    DB 074h,009h ; 0000153D je 0x1548
    DB 050h ; 0000153F push eax
    DB 0E8h,03Bh,010h,000h,000h ; 00001540 call 0x2580
    DB 083h,0C4h,004h ; 00001545 add esp, 4
    DB 08Bh,046h,038h ; 00001548 mov eax, dword ptr [esi + 0x38]
    DB 085h,0C0h ; 0000154B test eax, eax
    DB 074h,009h ; 0000154D je 0x1558
    DB 050h ; 0000154F push eax
    DB 0E8h,02Bh,010h,000h,000h ; 00001550 call 0x2580
    DB 083h,0C4h,004h ; 00001555 add esp, 4
    DB 08Bh,046h,040h ; 00001558 mov eax, dword ptr [esi + 0x40]
    DB 085h,0C0h ; 0000155B test eax, eax
    DB 074h,009h ; 0000155D je 0x1568
    DB 050h ; 0000155F push eax
    DB 0E8h,01Bh,010h,000h,000h ; 00001560 call 0x2580
    DB 083h,0C4h,004h ; 00001565 add esp, 4
    DB 08Bh,046h,044h ; 00001568 mov eax, dword ptr [esi + 0x44]
    DB 085h,0C0h ; 0000156B test eax, eax
    DB 074h,009h ; 0000156D je 0x1578
    DB 050h ; 0000156F push eax
    DB 0E8h,00Bh,010h,000h,000h ; 00001570 call 0x2580
    DB 083h,0C4h,004h ; 00001575 add esp, 4
    DB 056h ; 00001578 push esi
    DB 0E8h,002h,010h,000h,000h ; 00001579 call 0x2580
    DB 083h,0C4h,004h ; 0000157E add esp, 4
    DB 06Ah,000h ; 00001581 push 0
    DB 0A1h,08Ch,050h,000h,010h ; 00001583 mov eax, dword ptr [0x1000508c]
    DB 050h ; 00001588 push eax
    DB 0FFh,015h,0F8h,080h,000h,010h ; 00001589 call dword ptr [0x100080f8]
    DB 05Eh ; 0000158F pop esi
    DB 0C3h ; 00001590 ret
    DB 0CCh ; 00001591 int3
    DB 0CCh ; 00001592 int3
    DB 0CCh ; 00001593 int3
    DB 0CCh ; 00001594 int3
    DB 0CCh ; 00001595 int3
    DB 0CCh ; 00001596 int3
    DB 0CCh ; 00001597 int3
    DB 0CCh ; 00001598 int3
    DB 0CCh ; 00001599 int3
    DB 0CCh ; 0000159A int3
    DB 0CCh ; 0000159B int3
    DB 0CCh ; 0000159C int3
    DB 0CCh ; 0000159D int3
    DB 0CCh ; 0000159E int3
    DB 0CCh ; 0000159F int3
    DB 06Ah,000h ; 000015A0 push 0
    DB 068h,000h,010h,000h,000h ; 000015A2 push 0x1000
    DB 06Ah,000h ; 000015A7 push 0
    DB 0FFh,015h,014h,081h,000h,010h ; 000015A9 call dword ptr [0x10008114]
    DB 0A3h,084h,073h,000h,010h ; 000015AF mov dword ptr [0x10007384], eax
    DB 085h,0C0h ; 000015B4 test eax, eax
    DB 075h,003h ; 000015B6 jne 0x15bb
    DB 033h,0C0h ; 000015B8 xor eax, eax
    DB 0C3h ; 000015BA ret
    DB 0E8h,030h,010h,000h,000h ; 000015BB call 0x25f0
    DB 085h,0C0h ; 000015C0 test eax, eax
    DB 075h,00Fh ; 000015C2 jne 0x15d3
    DB 0A1h,084h,073h,000h,010h ; 000015C4 mov eax, dword ptr [0x10007384]
    DB 050h ; 000015C9 push eax
    DB 0FFh,015h,010h,081h,000h,010h ; 000015CA call dword ptr [0x10008110]
    DB 033h,0C0h ; 000015D0 xor eax, eax
    DB 0C3h ; 000015D2 ret
    DB 0B8h,001h,000h,000h,000h ; 000015D3 mov eax, 1
    DB 0C3h ; 000015D8 ret
    DB 0CCh ; 000015D9 int3
    DB 0CCh ; 000015DA int3
    DB 0CCh ; 000015DB int3
    DB 0CCh ; 000015DC int3
    DB 0CCh ; 000015DD int3
    DB 0CCh ; 000015DE int3
    DB 0CCh ; 000015DF int3
    DB 056h ; 000015E0 push esi
    DB 057h ; 000015E1 push edi
    DB 0BEh,0C0h,054h,000h,010h ; 000015E2 mov esi, 0x100054c0
    DB 08Bh,03Dh,018h,081h,000h,010h ; 000015E7 mov edi, dword ptr [0x10008118]
    DB 08Bh,086h,010h,008h,000h,000h ; 000015ED mov eax, dword ptr [esi + 0x810]
    DB 085h,0C0h ; 000015F3 test eax, eax
    DB 074h,00Ah ; 000015F5 je 0x1601
    DB 068h,000h,080h,000h,000h ; 000015F7 push 0x8000
    DB 06Ah,000h ; 000015FC push 0
    DB 050h ; 000015FE push eax
    DB 0FFh,0D7h ; 000015FF call edi
    DB 08Bh,036h ; 00001601 mov esi, dword ptr [esi]
    DB 081h,0FEh,0C0h,054h,000h,010h ; 00001603 cmp esi, 0x100054c0
    DB 075h,0E2h ; 00001609 jne 0x15ed
    DB 0A1h,084h,073h,000h,010h ; 0000160B mov eax, dword ptr [0x10007384]
    DB 050h ; 00001610 push eax
    DB 0FFh,015h,010h,081h,000h,010h ; 00001611 call dword ptr [0x10008110]
    DB 05Fh ; 00001617 pop edi
    DB 05Eh ; 00001618 pop esi
    DB 0C3h ; 00001619 ret
    DB 0CCh ; 0000161A int3
    DB 0CCh ; 0000161B int3
    DB 0CCh ; 0000161C int3
    DB 0CCh ; 0000161D int3
    DB 0CCh ; 0000161E int3
    DB 0CCh ; 0000161F int3
    DB 083h,0ECh,044h ; 00001620 sub esp, 0x44
    DB 053h ; 00001623 push ebx
    DB 056h ; 00001624 push esi
    DB 057h ; 00001625 push edi
    DB 055h ; 00001626 push ebp
    DB 068h,080h,004h,000h,000h ; 00001627 push 0x480
    DB 0E8h,01Fh,017h,000h,000h ; 0000162C call 0x2d50
    DB 083h,0C4h,004h ; 00001631 add esp, 4
    DB 08Bh,0F0h ; 00001634 mov esi, eax
    DB 085h,0F6h ; 00001636 test esi, esi
    DB 075h,00Ah ; 00001638 jne 0x1644
    DB 06Ah,01Bh ; 0000163A push 0x1b
    DB 0E8h,0EFh,0FBh,0FFh,0FFh ; 0000163C call 0x1230
    DB 083h,0C4h,004h ; 00001641 add esp, 4
    DB 08Dh,086h,080h,004h,000h,000h ; 00001644 lea eax, [esi + 0x480]
    DB 089h,035h,080h,072h,000h,010h ; 0000164A mov dword ptr [0x10007280], esi
    DB 0C7h,005h,080h,073h,000h,010h,020h,000h,000h,000h ; 00001650 mov dword ptr [0x10007380], 0x20
    DB 03Bh,0C6h ; 0000165A cmp eax, esi
    DB 076h,028h ; 0000165C jbe 0x1686
    DB 033h,0C9h ; 0000165E xor ecx, ecx
    DB 0BAh,00Ah,000h,000h,000h ; 00001660 mov edx, 0xa
    DB 088h,04Eh,004h ; 00001665 mov byte ptr [esi + 4], cl
    DB 083h,0C6h,024h ; 00001668 add esi, 0x24
    DB 0C7h,046h,0DCh,0FFh,0FFh,0FFh,0FFh ; 0000166B mov dword ptr [esi - 0x24], 0xffffffff
    DB 088h,056h,0E1h ; 00001672 mov byte ptr [esi - 0x1f], dl
    DB 089h,04Eh,0E4h ; 00001675 mov dword ptr [esi - 0x1c], ecx
    DB 0A1h,080h,072h,000h,010h ; 00001678 mov eax, dword ptr [0x10007280]
    DB 005h,080h,004h,000h,000h ; 0000167D add eax, 0x480
    DB 03Bh,0C6h ; 00001682 cmp eax, esi
    DB 077h,0DFh ; 00001684 ja 0x1665
    DB 08Dh,044h,024h,010h ; 00001686 lea eax, [esp + 0x10]
    DB 050h ; 0000168A push eax
    DB 0FFh,015h,028h,081h,000h,010h ; 0000168B call dword ptr [0x10008128]
    DB 066h,083h,07Ch,024h,042h,000h ; 00001691 cmp word ptr [esp + 0x42], 0
    DB 00Fh,084h,0DAh,000h,000h,000h ; 00001697 je 0x1777
    DB 083h,07Ch,024h,044h,000h ; 0000169D cmp dword ptr [esp + 0x44], 0
    DB 00Fh,084h,0CFh,000h,000h,000h ; 000016A2 je 0x1777
    DB 08Bh,044h,024h,044h ; 000016A8 mov eax, dword ptr [esp + 0x44]
    DB 08Bh,028h ; 000016AC mov ebp, dword ptr [eax]
    DB 08Dh,058h,004h ; 000016AE lea ebx, [eax + 4]
    DB 081h,0FDh,000h,008h,000h,000h ; 000016B1 cmp ebp, 0x800
    DB 08Dh,074h,01Dh,000h ; 000016B7 lea esi, [ebp + ebx]
    DB 07Ch,005h ; 000016BB jl 0x16c2
    DB 0BDh,000h,008h,000h,000h ; 000016BD mov ebp, 0x800
    DB 039h,02Dh,080h,073h,000h,010h ; 000016C2 cmp dword ptr [0x10007380], ebp
    DB 07Dh,05Eh ; 000016C8 jge 0x1728
    DB 0BFh,084h,072h,000h,010h ; 000016CA mov edi, 0x10007284
    DB 068h,080h,004h,000h,000h ; 000016CF push 0x480
    DB 0E8h,077h,016h,000h,000h ; 000016D4 call 0x2d50
    DB 083h,0C4h,004h ; 000016D9 add esp, 4
    DB 085h,0C0h ; 000016DC test eax, eax
    DB 074h,042h ; 000016DE je 0x1722
    DB 08Dh,088h,080h,004h,000h,000h ; 000016E0 lea ecx, [eax + 0x480]
    DB 089h,007h ; 000016E6 mov dword ptr [edi], eax
    DB 083h,005h,080h,073h,000h,010h,020h ; 000016E8 add dword ptr [0x10007380], 0x20
    DB 03Bh,0C8h ; 000016EF cmp ecx, eax
    DB 076h,022h ; 000016F1 jbe 0x1715
    DB 033h,0C9h ; 000016F3 xor ecx, ecx
    DB 088h,048h,004h ; 000016F5 mov byte ptr [eax + 4], cl
    DB 083h,0C0h,024h ; 000016F8 add eax, 0x24
    DB 0C7h,040h,0DCh,0FFh,0FFh,0FFh,0FFh ; 000016FB mov dword ptr [eax - 0x24], 0xffffffff
    DB 0C6h,040h,0E1h,00Ah ; 00001702 mov byte ptr [eax - 0x1f], 0xa
    DB 089h,048h,0E4h ; 00001706 mov dword ptr [eax - 0x1c], ecx
    DB 08Bh,017h ; 00001709 mov edx, dword ptr [edi]
    DB 081h,0C2h,080h,004h,000h,000h ; 0000170B add edx, 0x480
    DB 03Bh,0D0h ; 00001711 cmp edx, eax
    DB 077h,0E0h ; 00001713 ja 0x16f5
    DB 083h,0C7h,004h ; 00001715 add edi, 4
    DB 039h,02Dh,080h,073h,000h,010h ; 00001718 cmp dword ptr [0x10007380], ebp
    DB 07Ch,0AFh ; 0000171E jl 0x16cf
    DB 0EBh,006h ; 00001720 jmp 0x1728
    DB 08Bh,02Dh,080h,073h,000h,010h ; 00001722 mov ebp, dword ptr [0x10007380]
    DB 033h,0FFh ; 00001728 xor edi, edi
    DB 085h,0EDh ; 0000172A test ebp, ebp
    DB 07Eh,049h ; 0000172C jle 0x1777
    DB 08Bh,00Eh ; 0000172E mov ecx, dword ptr [esi]
    DB 083h,0F9h,0FFh ; 00001730 cmp ecx, -1
    DB 074h,039h ; 00001733 je 0x176e
    DB 08Ah,003h ; 00001735 mov al, byte ptr [ebx]
    DB 0A8h,001h ; 00001737 test al, 1
    DB 074h,033h ; 00001739 je 0x176e
    DB 0A8h,008h ; 0000173B test al, 8
    DB 075h,00Bh ; 0000173D jne 0x174a
    DB 051h ; 0000173F push ecx
    DB 0FFh,015h,020h,081h,000h,010h ; 00001740 call dword ptr [0x10008120]
    DB 085h,0C0h ; 00001746 test eax, eax
    DB 074h,024h ; 00001748 je 0x176e
    DB 08Bh,0C7h ; 0000174A mov eax, edi
    DB 08Bh,0CFh ; 0000174C mov ecx, edi
    DB 083h,0E0h,0E7h ; 0000174E and eax, 0xffffffe7
    DB 083h,0E1h,01Fh ; 00001751 and ecx, 0x1f
    DB 0C1h,0F8h,003h ; 00001754 sar eax, 3
    DB 0C1h,0E1h,002h ; 00001757 shl ecx, 2
    DB 08Bh,090h,080h,072h,000h,010h ; 0000175A mov edx, dword ptr [eax + 0x10007280]
    DB 08Bh,006h ; 00001760 mov eax, dword ptr [esi]
    DB 08Dh,00Ch,0C9h ; 00001762 lea ecx, [ecx + ecx*8]
    DB 003h,0CAh ; 00001765 add ecx, edx
    DB 089h,001h ; 00001767 mov dword ptr [ecx], eax
    DB 08Ah,013h ; 00001769 mov dl, byte ptr [ebx]
    DB 088h,051h,004h ; 0000176B mov byte ptr [ecx + 4], dl
    DB 047h ; 0000176E inc edi
    DB 043h ; 0000176F inc ebx
    DB 083h,0C6h,004h ; 00001770 add esi, 4
    DB 03Bh,0FDh ; 00001773 cmp edi, ebp
    DB 07Ch,0B7h ; 00001775 jl 0x172e
    DB 033h,0F6h ; 00001777 xor esi, esi
    DB 033h,0FFh ; 00001779 xor edi, edi
    DB 08Bh,01Dh,080h,072h,000h,010h ; 0000177B mov ebx, dword ptr [0x10007280]
    DB 003h,0DEh ; 00001781 add ebx, esi
    DB 083h,03Bh,0FFh ; 00001783 cmp dword ptr [ebx], -1
    DB 075h,057h ; 00001786 jne 0x17df
    DB 0B8h,0F6h,0FFh,0FFh,0FFh ; 00001788 mov eax, 0xfffffff6
    DB 085h,0F6h ; 0000178D test esi, esi
    DB 0C6h,043h,004h,081h ; 0000178F mov byte ptr [ebx + 4], 0x81
    DB 074h,00Eh ; 00001793 je 0x17a3
    DB 08Dh,047h,0FFh ; 00001795 lea eax, [edi - 1]
    DB 083h,0F8h,001h ; 00001798 cmp eax, 1
    DB 0B8h,0F5h,0FFh,0FFh,0FFh ; 0000179B mov eax, 0xfffffff5
    DB 083h,0D0h,0FFh ; 000017A0 adc eax, -1
    DB 050h ; 000017A3 push eax
    DB 0FFh,015h,024h,081h,000h,010h ; 000017A4 call dword ptr [0x10008124]
    DB 083h,0F8h,0FFh ; 000017AA cmp eax, -1
    DB 08Bh,0E8h ; 000017AD mov ebp, eax
    DB 074h,028h ; 000017AF je 0x17d9
    DB 055h ; 000017B1 push ebp
    DB 0FFh,015h,020h,081h,000h,010h ; 000017B2 call dword ptr [0x10008120]
    DB 085h,0C0h ; 000017B8 test eax, eax
    DB 074h,01Dh ; 000017BA je 0x17d9
    DB 025h,0FFh,000h,000h,000h ; 000017BC and eax, 0xff
    DB 089h,02Bh ; 000017C1 mov dword ptr [ebx], ebp
    DB 083h,0F8h,002h ; 000017C3 cmp eax, 2
    DB 075h,006h ; 000017C6 jne 0x17ce
    DB 080h,04Bh,004h,040h ; 000017C8 or byte ptr [ebx + 4], 0x40
    DB 0EBh,015h ; 000017CC jmp 0x17e3
    DB 083h,0F8h,003h ; 000017CE cmp eax, 3
    DB 075h,010h ; 000017D1 jne 0x17e3
    DB 080h,04Bh,004h,008h ; 000017D3 or byte ptr [ebx + 4], 8
    DB 0EBh,00Ah ; 000017D7 jmp 0x17e3
    DB 080h,04Bh,004h,040h ; 000017D9 or byte ptr [ebx + 4], 0x40
    DB 0EBh,004h ; 000017DD jmp 0x17e3
    DB 080h,04Bh,004h,080h ; 000017DF or byte ptr [ebx + 4], 0x80
    DB 083h,0C6h,024h ; 000017E3 add esi, 0x24
    DB 047h ; 000017E6 inc edi
    DB 083h,0FEh,06Ch ; 000017E7 cmp esi, 0x6c
    DB 07Ch,08Fh ; 000017EA jl 0x177b
    DB 0A1h,080h,073h,000h,010h ; 000017EC mov eax, dword ptr [0x10007380]
    DB 050h ; 000017F1 push eax
    DB 0FFh,015h,01Ch,081h,000h,010h ; 000017F2 call dword ptr [0x1000811c]
    DB 05Dh ; 000017F8 pop ebp
    DB 05Fh ; 000017F9 pop edi
    DB 05Eh ; 000017FA pop esi
    DB 05Bh ; 000017FB pop ebx
    DB 083h,0C4h,044h ; 000017FC add esp, 0x44
    DB 0C3h ; 000017FF ret
    DB 053h ; 00001800 push ebx
    DB 056h ; 00001801 push esi
    DB 057h ; 00001802 push edi
    DB 0BEh,080h,072h,000h,010h ; 00001803 mov esi, 0x10007280
    DB 055h ; 00001808 push ebp
    DB 08Bh,03Dh,02Ch,081h,000h,010h ; 00001809 mov edi, dword ptr [0x1000812c]
    DB 08Bh,01Eh ; 0000180F mov ebx, dword ptr [esi]
    DB 085h,0DBh ; 00001811 test ebx, ebx
    DB 074h,030h ; 00001813 je 0x1845
    DB 08Dh,083h,080h,004h,000h,000h ; 00001815 lea eax, [ebx + 0x480]
    DB 03Bh,0C3h ; 0000181B cmp eax, ebx
    DB 076h,01Bh ; 0000181D jbe 0x183a
    DB 033h,0EDh ; 0000181F xor ebp, ebp
    DB 039h,06Bh,008h ; 00001821 cmp dword ptr [ebx + 8], ebp
    DB 074h,006h ; 00001824 je 0x182c
    DB 08Dh,043h,00Ch ; 00001826 lea eax, [ebx + 0xc]
    DB 050h ; 00001829 push eax
    DB 0FFh,0D7h ; 0000182A call edi
    DB 083h,0C3h,024h ; 0000182C add ebx, 0x24
    DB 08Bh,006h ; 0000182F mov eax, dword ptr [esi]
    DB 005h,080h,004h,000h,000h ; 00001831 add eax, 0x480
    DB 03Bh,0C3h ; 00001836 cmp eax, ebx
    DB 077h,0E7h ; 00001838 ja 0x1821
    DB 08Bh,006h ; 0000183A mov eax, dword ptr [esi]
    DB 050h ; 0000183C push eax
    DB 0E8h,03Eh,00Dh,000h,000h ; 0000183D call 0x2580
    DB 083h,0C4h,004h ; 00001842 add esp, 4
    DB 083h,0C6h,004h ; 00001845 add esi, 4
    DB 081h,0FEh,080h,073h,000h,010h ; 00001848 cmp esi, 0x10007380
    DB 072h,0BFh ; 0000184E jb 0x180f
    DB 05Dh ; 00001850 pop ebp
    DB 05Fh ; 00001851 pop edi
    DB 05Eh ; 00001852 pop esi
    DB 05Bh ; 00001853 pop ebx
    DB 0C3h ; 00001854 ret
    DB 0CCh ; 00001855 int3
    DB 0CCh ; 00001856 int3
    DB 0CCh ; 00001857 int3
    DB 0CCh ; 00001858 int3
    DB 0CCh ; 00001859 int3
    DB 0CCh ; 0000185A int3
    DB 0CCh ; 0000185B int3
    DB 0CCh ; 0000185C int3
    DB 0CCh ; 0000185D int3
    DB 0CCh ; 0000185E int3
    DB 0CCh ; 0000185F int3
    DB 083h,0ECh,004h ; 00001860 sub esp, 4
    DB 08Bh,015h,034h,050h,000h,010h ; 00001863 mov edx, dword ptr [0x10005034]
    DB 053h ; 00001869 push ebx
    DB 056h ; 0000186A push esi
    DB 057h ; 0000186B push edi
    DB 033h,0F6h ; 0000186C xor esi, esi
    DB 055h ; 0000186E push ebp
    DB 080h,03Ah,000h ; 0000186F cmp byte ptr [edx], 0
    DB 074h,01Ah ; 00001872 je 0x188e
    DB 080h,03Ah,03Dh ; 00001874 cmp byte ptr [edx], 0x3d
    DB 074h,001h ; 00001877 je 0x187a
    DB 046h ; 00001879 inc esi
    DB 08Bh,0FAh ; 0000187A mov edi, edx
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 0000187C mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 00001881 sub eax, eax
    DB 0F2h,0AEh ; 00001883 repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 00001885 not ecx
    DB 003h,0D1h ; 00001887 add edx, ecx
    DB 080h,03Ah,000h ; 00001889 cmp byte ptr [edx], 0
    DB 075h,0E6h ; 0000188C jne 0x1874
    DB 08Dh,004h,0B5h,004h,000h,000h,000h ; 0000188E lea eax, [esi*4 + 4]
    DB 050h ; 00001895 push eax
    DB 0E8h,0B5h,014h,000h,000h ; 00001896 call 0x2d50
    DB 0A3h,068h,050h,000h,010h ; 0000189B mov dword ptr [0x10005068], eax
    DB 083h,0C4h,004h ; 000018A0 add esp, 4
    DB 08Bh,0D8h ; 000018A3 mov ebx, eax
    DB 085h,0DBh ; 000018A5 test ebx, ebx
    DB 075h,00Ah ; 000018A7 jne 0x18b3
    DB 06Ah,009h ; 000018A9 push 9
    DB 0E8h,080h,0F9h,0FFh,0FFh ; 000018AB call 0x1230
    DB 083h,0C4h,004h ; 000018B0 add esp, 4
    DB 08Bh,02Dh,034h,050h,000h,010h ; 000018B3 mov ebp, dword ptr [0x10005034]
    DB 08Bh,0C5h ; 000018B9 mov eax, ebp
    DB 080h,07Dh,000h,000h ; 000018BB cmp byte ptr [ebp], 0
    DB 074h,05Eh ; 000018BF je 0x191f
    DB 08Bh,0FDh ; 000018C1 mov edi, ebp
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 000018C3 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 000018C8 sub eax, eax
    DB 0F2h,0AEh ; 000018CA repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 000018CC not ecx
    DB 089h,04Ch,024h,010h ; 000018CE mov dword ptr [esp + 0x10], ecx
    DB 080h,07Dh,000h,03Dh ; 000018D2 cmp byte ptr [ebp], 0x3d
    DB 074h,03Dh ; 000018D6 je 0x1915
    DB 051h ; 000018D8 push ecx
    DB 0E8h,072h,014h,000h,000h ; 000018D9 call 0x2d50
    DB 083h,0C4h,004h ; 000018DE add esp, 4
    DB 089h,003h ; 000018E1 mov dword ptr [ebx], eax
    DB 085h,0C0h ; 000018E3 test eax, eax
    DB 075h,00Ah ; 000018E5 jne 0x18f1
    DB 06Ah,009h ; 000018E7 push 9
    DB 0E8h,042h,0F9h,0FFh,0FFh ; 000018E9 call 0x1230
    DB 083h,0C4h,004h ; 000018EE add esp, 4
    DB 08Bh,0FDh ; 000018F1 mov edi, ebp
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 000018F3 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 000018F8 sub eax, eax
    DB 0F2h,0AEh ; 000018FA repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 000018FC not ecx
    DB 02Bh,0F9h ; 000018FE sub edi, ecx
    DB 08Bh,0C1h ; 00001900 mov eax, ecx
    DB 0C1h,0E9h,002h ; 00001902 shr ecx, 2
    DB 08Bh,0F7h ; 00001905 mov esi, edi
    DB 08Bh,03Bh ; 00001907 mov edi, dword ptr [ebx]
    DB 083h,0C3h,004h ; 00001909 add ebx, 4
    DB 0F3h,0A5h ; 0000190C rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 08Bh,0C8h ; 0000190E mov ecx, eax
    DB 083h,0E1h,003h ; 00001910 and ecx, 3
    DB 0F3h,0A4h ; 00001913 rep movsb byte ptr es:[edi], byte ptr [esi]
    DB 003h,06Ch,024h,010h ; 00001915 add ebp, dword ptr [esp + 0x10]
    DB 080h,07Dh,000h,000h ; 00001919 cmp byte ptr [ebp], 0
    DB 075h,0A2h ; 0000191D jne 0x18c1
    DB 0A1h,034h,050h,000h,010h ; 0000191F mov eax, dword ptr [0x10005034]
    DB 050h ; 00001924 push eax
    DB 0E8h,056h,00Ch,000h,000h ; 00001925 call 0x2580
    DB 0C7h,005h,034h,050h,000h,010h,000h,000h,000h,000h ; 0000192A mov dword ptr [0x10005034], 0
    DB 083h,0C4h,004h ; 00001934 add esp, 4
    DB 0C7h,003h,000h,000h,000h,000h ; 00001937 mov dword ptr [ebx], 0
    DB 05Dh ; 0000193D pop ebp
    DB 05Fh ; 0000193E pop edi
    DB 05Eh ; 0000193F pop esi
    DB 05Bh ; 00001940 pop ebx
    DB 083h,0C4h,004h ; 00001941 add esp, 4
    DB 0C3h ; 00001944 ret
    DB 0CCh ; 00001945 int3
    DB 0CCh ; 00001946 int3
    DB 0CCh ; 00001947 int3
    DB 0CCh ; 00001948 int3
    DB 0CCh ; 00001949 int3
    DB 0CCh ; 0000194A int3
    DB 0CCh ; 0000194B int3
    DB 0CCh ; 0000194C int3
    DB 0CCh ; 0000194D int3
    DB 0CCh ; 0000194E int3
    DB 0CCh ; 0000194F int3
    DB 083h,0ECh,008h ; 00001950 sub esp, 8
    DB 056h ; 00001953 push esi
    DB 057h ; 00001954 push edi
    DB 068h,004h,001h,000h,000h ; 00001955 push 0x104
    DB 0BEh,000h,061h,000h,010h ; 0000195A mov esi, 0x10006100
    DB 056h ; 0000195F push esi
    DB 06Ah,000h ; 00001960 push 0
    DB 0FFh,015h,030h,081h,000h,010h ; 00001962 call dword ptr [0x10008130]
    DB 0A1h,094h,073h,000h,010h ; 00001968 mov eax, dword ptr [0x10007394]
    DB 089h,035h,078h,050h,000h,010h ; 0000196D mov dword ptr [0x10005078], esi
    DB 080h,038h,000h ; 00001973 cmp byte ptr [eax], 0
    DB 074h,006h ; 00001976 je 0x197e
    DB 08Bh,035h,094h,073h,000h,010h ; 00001978 mov esi, dword ptr [0x10007394]
    DB 08Dh,044h,024h,00Ch ; 0000197E lea eax, [esp + 0xc]
    DB 08Dh,04Ch,024h,008h ; 00001982 lea ecx, [esp + 8]
    DB 050h ; 00001986 push eax
    DB 051h ; 00001987 push ecx
    DB 06Ah,000h ; 00001988 push 0
    DB 06Ah,000h ; 0000198A push 0
    DB 056h ; 0000198C push esi
    DB 0E8h,05Eh,000h,000h,000h ; 0000198D call 0x19f0
    DB 08Bh,044h,024h,01Ch ; 00001992 mov eax, dword ptr [esp + 0x1c]
    DB 083h,0C4h,014h ; 00001996 add esp, 0x14
    DB 0C1h,0E0h,002h ; 00001999 shl eax, 2
    DB 003h,044h,024h,00Ch ; 0000199C add eax, dword ptr [esp + 0xc]
    DB 050h ; 000019A0 push eax
    DB 0E8h,0AAh,013h,000h,000h ; 000019A1 call 0x2d50
    DB 083h,0C4h,004h ; 000019A6 add esp, 4
    DB 08Bh,0F8h ; 000019A9 mov edi, eax
    DB 085h,0FFh ; 000019AB test edi, edi
    DB 075h,00Ah ; 000019AD jne 0x19b9
    DB 06Ah,008h ; 000019AF push 8
    DB 0E8h,07Ah,0F8h,0FFh,0FFh ; 000019B1 call 0x1230
    DB 083h,0C4h,004h ; 000019B6 add esp, 4
    DB 08Dh,044h,024h,00Ch ; 000019B9 lea eax, [esp + 0xc]
    DB 08Dh,04Ch,024h,008h ; 000019BD lea ecx, [esp + 8]
    DB 08Bh,054h,024h,008h ; 000019C1 mov edx, dword ptr [esp + 8]
    DB 050h ; 000019C5 push eax
    DB 051h ; 000019C6 push ecx
    DB 08Dh,004h,097h ; 000019C7 lea eax, [edi + edx*4]
    DB 050h ; 000019CA push eax
    DB 057h ; 000019CB push edi
    DB 056h ; 000019CC push esi
    DB 0E8h,01Eh,000h,000h,000h ; 000019CD call 0x19f0
    DB 08Bh,044h,024h,01Ch ; 000019D2 mov eax, dword ptr [esp + 0x1c]
    DB 083h,0C4h,014h ; 000019D6 add esp, 0x14
    DB 048h ; 000019D9 dec eax
    DB 089h,03Dh,060h,050h,000h,010h ; 000019DA mov dword ptr [0x10005060], edi
    DB 05Fh ; 000019E0 pop edi
    DB 0A3h,05Ch,050h,000h,010h ; 000019E1 mov dword ptr [0x1000505c], eax
    DB 05Eh ; 000019E6 pop esi
    DB 083h,0C4h,008h ; 000019E7 add esp, 8
    DB 0C3h ; 000019EA ret
    DB 0CCh ; 000019EB int3
    DB 0CCh ; 000019EC int3
    DB 0CCh ; 000019ED int3
    DB 0CCh ; 000019EE int3
    DB 0CCh ; 000019EF int3
    DB 08Bh,04Ch,024h,014h ; 000019F0 mov ecx, dword ptr [esp + 0x14]
    DB 053h ; 000019F4 push ebx
    DB 08Bh,054h,024h,014h ; 000019F5 mov edx, dword ptr [esp + 0x14]
    DB 056h ; 000019F9 push esi
    DB 08Bh,074h,024h,00Ch ; 000019FA mov esi, dword ptr [esp + 0xc]
    DB 057h ; 000019FE push edi
    DB 08Bh,044h,024h,018h ; 000019FF mov eax, dword ptr [esp + 0x18]
    DB 055h ; 00001A03 push ebp
    DB 083h,07Ch,024h,018h,000h ; 00001A04 cmp dword ptr [esp + 0x18], 0
    DB 0C7h,001h,000h,000h,000h,000h ; 00001A09 mov dword ptr [ecx], 0
    DB 0C7h,002h,001h,000h,000h,000h ; 00001A0F mov dword ptr [edx], 1
    DB 074h,00Bh ; 00001A15 je 0x1a22
    DB 08Bh,054h,024h,018h ; 00001A17 mov edx, dword ptr [esp + 0x18]
    DB 083h,044h,024h,018h,004h ; 00001A1B add dword ptr [esp + 0x18], 4
    DB 089h,002h ; 00001A20 mov dword ptr [edx], eax
    DB 080h,03Eh,022h ; 00001A22 cmp byte ptr [esi], 0x22
    DB 074h,046h ; 00001A25 je 0x1a6d
    DB 0FFh,001h ; 00001A27 inc dword ptr [ecx]
    DB 085h,0C0h ; 00001A29 test eax, eax
    DB 074h,005h ; 00001A2B je 0x1a32
    DB 08Ah,016h ; 00001A2D mov dl, byte ptr [esi]
    DB 088h,010h ; 00001A2F mov byte ptr [eax], dl
    DB 040h ; 00001A31 inc eax
    DB 08Ah,016h ; 00001A32 mov dl, byte ptr [esi]
    DB 046h ; 00001A34 inc esi
    DB 033h,0DBh ; 00001A35 xor ebx, ebx
    DB 08Ah,0DAh ; 00001A37 mov bl, dl
    DB 0F6h,083h,0C1h,050h,000h,010h,004h ; 00001A39 test byte ptr [ebx + 0x100050c1], 4
    DB 074h,00Ch ; 00001A40 je 0x1a4e
    DB 0FFh,001h ; 00001A42 inc dword ptr [ecx]
    DB 085h,0C0h ; 00001A44 test eax, eax
    DB 074h,005h ; 00001A46 je 0x1a4d
    DB 08Ah,01Eh ; 00001A48 mov bl, byte ptr [esi]
    DB 088h,018h ; 00001A4A mov byte ptr [eax], bl
    DB 040h ; 00001A4C inc eax
    DB 046h ; 00001A4D inc esi
    DB 080h,0FAh,020h ; 00001A4E cmp dl, 0x20
    DB 074h,009h ; 00001A51 je 0x1a5c
    DB 084h,0D2h ; 00001A53 test dl, dl
    DB 074h,009h ; 00001A55 je 0x1a60
    DB 080h,0FAh,009h ; 00001A57 cmp dl, 9
    DB 075h,0CBh ; 00001A5A jne 0x1a27
    DB 084h,0D2h ; 00001A5C test dl, dl
    DB 075h,003h ; 00001A5E jne 0x1a63
    DB 04Eh ; 00001A60 dec esi
    DB 0EBh,050h ; 00001A61 jmp 0x1ab3
    DB 085h,0C0h ; 00001A63 test eax, eax
    DB 074h,04Ch ; 00001A65 je 0x1ab3
    DB 0C6h,040h,0FFh,000h ; 00001A67 mov byte ptr [eax - 1], 0
    DB 0EBh,046h ; 00001A6B jmp 0x1ab3
    DB 046h ; 00001A6D inc esi
    DB 080h,03Eh,022h ; 00001A6E cmp byte ptr [esi], 0x22
    DB 074h,030h ; 00001A71 je 0x1aa3
    DB 08Ah,01Eh ; 00001A73 mov bl, byte ptr [esi]
    DB 084h,0DBh ; 00001A75 test bl, bl
    DB 074h,02Ah ; 00001A77 je 0x1aa3
    DB 033h,0D2h ; 00001A79 xor edx, edx
    DB 08Ah,0D3h ; 00001A7B mov dl, bl
    DB 0F6h,082h,0C1h,050h,000h,010h,004h ; 00001A7D test byte ptr [edx + 0x100050c1], 4
    DB 074h,00Ch ; 00001A84 je 0x1a92
    DB 0FFh,001h ; 00001A86 inc dword ptr [ecx]
    DB 085h,0C0h ; 00001A88 test eax, eax
    DB 074h,006h ; 00001A8A je 0x1a92
    DB 08Ah,016h ; 00001A8C mov dl, byte ptr [esi]
    DB 046h ; 00001A8E inc esi
    DB 088h,010h ; 00001A8F mov byte ptr [eax], dl
    DB 040h ; 00001A91 inc eax
    DB 0FFh,001h ; 00001A92 inc dword ptr [ecx]
    DB 085h,0C0h ; 00001A94 test eax, eax
    DB 074h,005h ; 00001A96 je 0x1a9d
    DB 08Ah,016h ; 00001A98 mov dl, byte ptr [esi]
    DB 088h,010h ; 00001A9A mov byte ptr [eax], dl
    DB 040h ; 00001A9C inc eax
    DB 046h ; 00001A9D inc esi
    DB 080h,03Eh,022h ; 00001A9E cmp byte ptr [esi], 0x22
    DB 075h,0D0h ; 00001AA1 jne 0x1a73
    DB 0FFh,001h ; 00001AA3 inc dword ptr [ecx]
    DB 085h,0C0h ; 00001AA5 test eax, eax
    DB 074h,004h ; 00001AA7 je 0x1aad
    DB 0C6h,000h,000h ; 00001AA9 mov byte ptr [eax], 0
    DB 040h ; 00001AAC inc eax
    DB 080h,03Eh,022h ; 00001AAD cmp byte ptr [esi], 0x22
    DB 075h,001h ; 00001AB0 jne 0x1ab3
    DB 046h ; 00001AB2 inc esi
    DB 033h,0FFh ; 00001AB3 xor edi, edi
    DB 080h,03Eh,000h ; 00001AB5 cmp byte ptr [esi], 0
    DB 00Fh,084h,0E6h,000h,000h,000h ; 00001AB8 je 0x1ba4
    DB 08Ah,016h ; 00001ABE mov dl, byte ptr [esi]
    DB 080h,0FAh,020h ; 00001AC0 cmp dl, 0x20
    DB 074h,005h ; 00001AC3 je 0x1aca
    DB 080h,0FAh,009h ; 00001AC5 cmp dl, 9
    DB 075h,003h ; 00001AC8 jne 0x1acd
    DB 046h ; 00001ACA inc esi
    DB 0EBh,0F1h ; 00001ACB jmp 0x1abe
    DB 080h,03Eh,000h ; 00001ACD cmp byte ptr [esi], 0
    DB 00Fh,084h,0CEh,000h,000h,000h ; 00001AD0 je 0x1ba4
    DB 083h,07Ch,024h,018h,000h ; 00001AD6 cmp dword ptr [esp + 0x18], 0
    DB 074h,00Bh ; 00001ADB je 0x1ae8
    DB 08Bh,054h,024h,018h ; 00001ADD mov edx, dword ptr [esp + 0x18]
    DB 083h,044h,024h,018h,004h ; 00001AE1 add dword ptr [esp + 0x18], 4
    DB 089h,002h ; 00001AE6 mov dword ptr [edx], eax
    DB 08Bh,054h,024h,020h ; 00001AE8 mov edx, dword ptr [esp + 0x20]
    DB 0FFh,002h ; 00001AEC inc dword ptr [edx]
    DB 0BBh,001h,000h,000h,000h ; 00001AEE mov ebx, 1
    DB 033h,0D2h ; 00001AF3 xor edx, edx
    DB 080h,03Eh,05Ch ; 00001AF5 cmp byte ptr [esi], 0x5c
    DB 075h,007h ; 00001AF8 jne 0x1b01
    DB 046h ; 00001AFA inc esi
    DB 042h ; 00001AFB inc edx
    DB 080h,03Eh,05Ch ; 00001AFC cmp byte ptr [esi], 0x5c
    DB 074h,0F9h ; 00001AFF je 0x1afa
    DB 080h,03Eh,022h ; 00001B01 cmp byte ptr [esi], 0x22
    DB 075h,022h ; 00001B04 jne 0x1b28
    DB 0F6h,0C2h,001h ; 00001B06 test dl, 1
    DB 075h,01Ah ; 00001B09 jne 0x1b25
    DB 085h,0FFh ; 00001B0B test edi, edi
    DB 074h,00Dh ; 00001B0D je 0x1b1c
    DB 08Dh,06Eh,001h ; 00001B0F lea ebp, [esi + 1]
    DB 080h,07Dh,000h,022h ; 00001B12 cmp byte ptr [ebp], 0x22
    DB 075h,004h ; 00001B16 jne 0x1b1c
    DB 08Bh,0F5h ; 00001B18 mov esi, ebp
    DB 0EBh,002h ; 00001B1A jmp 0x1b1e
    DB 033h,0DBh ; 00001B1C xor ebx, ebx
    DB 083h,0FFh,001h ; 00001B1E cmp edi, 1
    DB 01Bh,0FFh ; 00001B21 sbb edi, edi
    DB 0F7h,0DFh ; 00001B23 neg edi
    DB 0C1h,0EAh,001h ; 00001B25 shr edx, 1
    DB 08Bh,0EAh ; 00001B28 mov ebp, edx
    DB 04Ah ; 00001B2A dec edx
    DB 085h,0EDh ; 00001B2B test ebp, ebp
    DB 074h,011h ; 00001B2D je 0x1b40
    DB 085h,0C0h ; 00001B2F test eax, eax
    DB 074h,004h ; 00001B31 je 0x1b37
    DB 0C6h,000h,05Ch ; 00001B33 mov byte ptr [eax], 0x5c
    DB 040h ; 00001B36 inc eax
    DB 08Bh,0EAh ; 00001B37 mov ebp, edx
    DB 0FFh,001h ; 00001B39 inc dword ptr [ecx]
    DB 04Ah ; 00001B3B dec edx
    DB 085h,0EDh ; 00001B3C test ebp, ebp
    DB 075h,0EFh ; 00001B3E jne 0x1b2f
    DB 08Ah,016h ; 00001B40 mov dl, byte ptr [esi]
    DB 084h,0D2h ; 00001B42 test dl, dl
    DB 074h,04Fh ; 00001B44 je 0x1b95
    DB 085h,0FFh ; 00001B46 test edi, edi
    DB 075h,00Ah ; 00001B48 jne 0x1b54
    DB 080h,0FAh,020h ; 00001B4A cmp dl, 0x20
    DB 074h,046h ; 00001B4D je 0x1b95
    DB 080h,0FAh,009h ; 00001B4F cmp dl, 9
    DB 074h,041h ; 00001B52 je 0x1b95
    DB 085h,0DBh ; 00001B54 test ebx, ebx
    DB 074h,037h ; 00001B56 je 0x1b8f
    DB 085h,0C0h ; 00001B58 test eax, eax
    DB 074h,021h ; 00001B5A je 0x1b7d
    DB 033h,0DBh ; 00001B5C xor ebx, ebx
    DB 08Ah,0DAh ; 00001B5E mov bl, dl
    DB 0F6h,083h,0C1h,050h,000h,010h,004h ; 00001B60 test byte ptr [ebx + 0x100050c1], 4
    DB 074h,006h ; 00001B67 je 0x1b6f
    DB 088h,010h ; 00001B69 mov byte ptr [eax], dl
    DB 046h ; 00001B6B inc esi
    DB 040h ; 00001B6C inc eax
    DB 0FFh,001h ; 00001B6D inc dword ptr [ecx]
    DB 08Ah,016h ; 00001B6F mov dl, byte ptr [esi]
    DB 040h ; 00001B71 inc eax
    DB 046h ; 00001B72 inc esi
    DB 088h,050h,0FFh ; 00001B73 mov byte ptr [eax - 1], dl
    DB 0FFh,001h ; 00001B76 inc dword ptr [ecx]
    DB 0E9h,071h,0FFh,0FFh,0FFh ; 00001B78 jmp 0x1aee
    DB 033h,0DBh ; 00001B7D xor ebx, ebx
    DB 08Ah,0DAh ; 00001B7F mov bl, dl
    DB 0F6h,083h,0C1h,050h,000h,010h,004h ; 00001B81 test byte ptr [ebx + 0x100050c1], 4
    DB 074h,003h ; 00001B88 je 0x1b8d
    DB 046h ; 00001B8A inc esi
    DB 0FFh,001h ; 00001B8B inc dword ptr [ecx]
    DB 0FFh,001h ; 00001B8D inc dword ptr [ecx]
    DB 046h ; 00001B8F inc esi
    DB 0E9h,059h,0FFh,0FFh,0FFh ; 00001B90 jmp 0x1aee
    DB 085h,0C0h ; 00001B95 test eax, eax
    DB 074h,004h ; 00001B97 je 0x1b9d
    DB 0C6h,000h,000h ; 00001B99 mov byte ptr [eax], 0
    DB 040h ; 00001B9C inc eax
    DB 0FFh,001h ; 00001B9D inc dword ptr [ecx]
    DB 0E9h,011h,0FFh,0FFh,0FFh ; 00001B9F jmp 0x1ab5
    DB 083h,07Ch,024h,018h,000h ; 00001BA4 cmp dword ptr [esp + 0x18], 0
    DB 074h,00Ah ; 00001BA9 je 0x1bb5
    DB 08Bh,054h,024h,018h ; 00001BAB mov edx, dword ptr [esp + 0x18]
    DB 0C7h,002h,000h,000h,000h,000h ; 00001BAF mov dword ptr [edx], 0
    DB 08Bh,054h,024h,020h ; 00001BB5 mov edx, dword ptr [esp + 0x20]
    DB 05Dh ; 00001BB9 pop ebp
    DB 05Fh ; 00001BBA pop edi
    DB 05Eh ; 00001BBB pop esi
    DB 05Bh ; 00001BBC pop ebx
    DB 0FFh,002h ; 00001BBD inc dword ptr [edx]
    DB 0C3h ; 00001BBF ret
    DB 083h,0ECh,018h ; 00001BC0 sub esp, 0x18
    DB 053h ; 00001BC3 push ebx
    DB 056h ; 00001BC4 push esi
    DB 057h ; 00001BC5 push edi
    DB 055h ; 00001BC6 push ebp
    DB 06Ah,019h ; 00001BC7 push 0x19
    DB 0E8h,092h,007h,000h,000h ; 00001BC9 call 0x2360
    DB 08Bh,044h,024h,030h ; 00001BCE mov eax, dword ptr [esp + 0x30]
    DB 083h,0C4h,004h ; 00001BD2 add esp, 4
    DB 050h ; 00001BD5 push eax
    DB 0E8h,015h,002h,000h,000h ; 00001BD6 call 0x1df0
    DB 083h,0C4h,004h ; 00001BDB add esp, 4
    DB 08Bh,0E8h ; 00001BDE mov ebp, eax
    DB 039h,02Dh,0C4h,051h,000h,010h ; 00001BE0 cmp dword ptr [0x100051c4], ebp
    DB 075h,014h ; 00001BE6 jne 0x1bfc
    DB 06Ah,019h ; 00001BE8 push 0x19
    DB 0E8h,0E1h,007h,000h,000h ; 00001BEA call 0x23d0
    DB 083h,0C4h,004h ; 00001BEF add esp, 4
    DB 033h,0C0h ; 00001BF2 xor eax, eax
    DB 05Dh ; 00001BF4 pop ebp
    DB 05Fh ; 00001BF5 pop edi
    DB 05Eh ; 00001BF6 pop esi
    DB 05Bh ; 00001BF7 pop ebx
    DB 083h,0C4h,018h ; 00001BF8 add esp, 0x18
    DB 0C3h ; 00001BFB ret
    DB 085h,0EDh ; 00001BFC test ebp, ebp
    DB 075h,019h ; 00001BFE jne 0x1c19
    DB 0E8h,09Bh,002h,000h,000h ; 00001C00 call 0x1ea0
    DB 06Ah,019h ; 00001C05 push 0x19
    DB 0E8h,0C4h,007h,000h,000h ; 00001C07 call 0x23d0
    DB 083h,0C4h,004h ; 00001C0C add esp, 4
    DB 033h,0C0h ; 00001C0F xor eax, eax
    DB 05Dh ; 00001C11 pop ebp
    DB 05Fh ; 00001C12 pop edi
    DB 05Eh ; 00001C13 pop esi
    DB 05Bh ; 00001C14 pop ebx
    DB 083h,0C4h,018h ; 00001C15 add esp, 0x18
    DB 0C3h ; 00001C18 ret
    DB 0C7h,044h,024h,010h,000h,000h,000h,000h ; 00001C19 mov dword ptr [esp + 0x10], 0
    DB 0B8h,0E8h,051h,000h,010h ; 00001C21 mov eax, 0x100051e8
    DB 039h,028h ; 00001C26 cmp dword ptr [eax], ebp
    DB 00Fh,084h,09Bh,000h,000h,000h ; 00001C28 je 0x1cc9
    DB 083h,0C0h,030h ; 00001C2E add eax, 0x30
    DB 0FFh,044h,024h,010h ; 00001C31 inc dword ptr [esp + 0x10]
    DB 03Dh,0D8h,052h,000h,010h ; 00001C35 cmp eax, 0x100052d8
    DB 072h,0EAh ; 00001C3A jb 0x1c26
    DB 08Dh,044h,024h,014h ; 00001C3C lea eax, [esp + 0x14]
    DB 050h ; 00001C40 push eax
    DB 055h ; 00001C41 push ebp
    DB 0FFh,015h,0D8h,080h,000h,010h ; 00001C42 call dword ptr [0x100080d8]
    DB 083h,0F8h,001h ; 00001C48 cmp eax, 1
    DB 00Fh,085h,059h,001h,000h,000h ; 00001C4B jne 0x1daa
    DB 0BFh,0C0h,050h,000h,010h ; 00001C51 mov edi, 0x100050c0
    DB 033h,0C0h ; 00001C56 xor eax, eax
    DB 0B9h,040h,000h,000h,000h ; 00001C58 mov ecx, 0x40
    DB 0F3h,0ABh ; 00001C5D rep stosd dword ptr es:[edi], eax
    DB 0AAh ; 00001C5F stosb byte ptr es:[edi], al
    DB 083h,07Ch,024h,014h,001h ; 00001C60 cmp dword ptr [esp + 0x14], 1
    DB 00Fh,086h,010h,001h,000h,000h ; 00001C65 jbe 0x1d7b
    DB 08Dh,074h,024h,01Ah ; 00001C6B lea esi, [esp + 0x1a]
    DB 038h,044h,024h,01Ah ; 00001C6F cmp byte ptr [esp + 0x1a], al
    DB 074h,02Ch ; 00001C73 je 0x1ca1
    DB 08Ah,04Eh,001h ; 00001C75 mov cl, byte ptr [esi + 1]
    DB 084h,0C9h ; 00001C78 test cl, cl
    DB 074h,025h ; 00001C7A je 0x1ca1
    DB 033h,0C0h ; 00001C7C xor eax, eax
    DB 033h,0D2h ; 00001C7E xor edx, edx
    DB 08Ah,006h ; 00001C80 mov al, byte ptr [esi]
    DB 08Ah,0D1h ; 00001C82 mov dl, cl
    DB 03Bh,0D0h ; 00001C84 cmp edx, eax
    DB 072h,011h ; 00001C86 jb 0x1c99
    DB 080h,088h,0C1h,050h,000h,010h,004h ; 00001C88 or byte ptr [eax + 0x100050c1], 4
    DB 040h ; 00001C8F inc eax
    DB 033h,0C9h ; 00001C90 xor ecx, ecx
    DB 08Ah,04Eh,001h ; 00001C92 mov cl, byte ptr [esi + 1]
    DB 03Bh,0C8h ; 00001C95 cmp ecx, eax
    DB 073h,0EFh ; 00001C97 jae 0x1c88
    DB 083h,0C6h,002h ; 00001C99 add esi, 2
    DB 080h,03Eh,000h ; 00001C9C cmp byte ptr [esi], 0
    DB 075h,0D4h ; 00001C9F jne 0x1c75
    DB 0B8h,001h,000h,000h,000h ; 00001CA1 mov eax, 1
    DB 080h,088h,0C1h,050h,000h,010h,008h ; 00001CA6 or byte ptr [eax + 0x100050c1], 8
    DB 040h ; 00001CAD inc eax
    DB 03Dh,0FFh,000h,000h,000h ; 00001CAE cmp eax, 0xff
    DB 072h,0F1h ; 00001CB3 jb 0x1ca6
    DB 055h ; 00001CB5 push ebp
    DB 089h,02Dh,0C4h,051h,000h,010h ; 00001CB6 mov dword ptr [0x100051c4], ebp
    DB 0E8h,07Fh,001h,000h,000h ; 00001CBC call 0x1e40
    DB 083h,0C4h,004h ; 00001CC1 add esp, 4
    DB 0E9h,0B9h,000h,000h,000h ; 00001CC4 jmp 0x1d82
    DB 0BFh,0C0h,050h,000h,010h ; 00001CC9 mov edi, 0x100050c0
    DB 033h,0C0h ; 00001CCE xor eax, eax
    DB 0B9h,040h,000h,000h,000h ; 00001CD0 mov ecx, 0x40
    DB 0F3h,0ABh ; 00001CD5 rep stosd dword ptr es:[edi], eax
    DB 0AAh ; 00001CD7 stosb byte ptr es:[edi], al
    DB 08Bh,04Ch,024h,010h ; 00001CD8 mov ecx, dword ptr [esp + 0x10]
    DB 08Dh,014h,049h ; 00001CDC lea edx, [ecx + ecx*2]
    DB 08Dh,03Ch,055h,000h,000h,000h,000h ; 00001CDF lea edi, [edx*2]
    DB 08Dh,00Ch,007h ; 00001CE6 lea ecx, [edi + eax]
    DB 08Dh,034h,0CDh,0F8h,051h,000h,010h ; 00001CE9 lea esi, [ecx*8 + 0x100051f8]
    DB 080h,03Eh,000h ; 00001CF0 cmp byte ptr [esi], 0
    DB 074h,031h ; 00001CF3 je 0x1d26
    DB 08Ah,04Eh,001h ; 00001CF5 mov cl, byte ptr [esi + 1]
    DB 084h,0C9h ; 00001CF8 test cl, cl
    DB 074h,02Ah ; 00001CFA je 0x1d26
    DB 033h,0D2h ; 00001CFC xor edx, edx
    DB 033h,0DBh ; 00001CFE xor ebx, ebx
    DB 08Ah,016h ; 00001D00 mov dl, byte ptr [esi]
    DB 08Ah,0D9h ; 00001D02 mov bl, cl
    DB 03Bh,0DAh ; 00001D04 cmp ebx, edx
    DB 072h,016h ; 00001D06 jb 0x1d1e
    DB 08Ah,088h,0E0h,051h,000h,010h ; 00001D08 mov cl, byte ptr [eax + 0x100051e0]
    DB 008h,08Ah,0C1h,050h,000h,010h ; 00001D0E or byte ptr [edx + 0x100050c1], cl
    DB 042h ; 00001D14 inc edx
    DB 033h,0DBh ; 00001D15 xor ebx, ebx
    DB 08Ah,05Eh,001h ; 00001D17 mov bl, byte ptr [esi + 1]
    DB 03Bh,0DAh ; 00001D1A cmp ebx, edx
    DB 073h,0F0h ; 00001D1C jae 0x1d0e
    DB 083h,0C6h,002h ; 00001D1E add esi, 2
    DB 080h,03Eh,000h ; 00001D21 cmp byte ptr [esi], 0
    DB 075h,0CFh ; 00001D24 jne 0x1cf5
    DB 040h ; 00001D26 inc eax
    DB 083h,0F8h,004h ; 00001D27 cmp eax, 4
    DB 072h,0BAh ; 00001D2A jb 0x1ce6
    DB 055h ; 00001D2C push ebp
    DB 089h,02Dh,0C4h,051h,000h,010h ; 00001D2D mov dword ptr [0x100051c4], ebp
    DB 0E8h,008h,001h,000h,000h ; 00001D33 call 0x1e40
    DB 083h,0C4h,004h ; 00001D38 add esp, 4
    DB 0BAh,0D0h,051h,000h,010h ; 00001D3B mov edx, 0x100051d0
    DB 0A3h,0C8h,051h,000h,010h ; 00001D40 mov dword ptr [0x100051c8], eax
    DB 08Bh,044h,024h,010h ; 00001D45 mov eax, dword ptr [esp + 0x10]
    DB 0C1h,0E0h,004h ; 00001D49 shl eax, 4
    DB 08Bh,09Ch,040h,0F0h,051h,000h,010h ; 00001D4C mov ebx, dword ptr [eax + eax*2 + 0x100051f0]
    DB 06Ah,019h ; 00001D53 push 0x19
    DB 08Dh,08Ch,040h,0ECh,051h,000h,010h ; 00001D55 lea ecx, [eax + eax*2 + 0x100051ec]
    DB 08Bh,001h ; 00001D5C mov eax, dword ptr [ecx]
    DB 08Bh,049h,008h ; 00001D5E mov ecx, dword ptr [ecx + 8]
    DB 089h,002h ; 00001D61 mov dword ptr [edx], eax
    DB 089h,05Ah,004h ; 00001D63 mov dword ptr [edx + 4], ebx
    DB 089h,04Ah,008h ; 00001D66 mov dword ptr [edx + 8], ecx
    DB 0E8h,062h,006h,000h,000h ; 00001D69 call 0x23d0
    DB 083h,0C4h,004h ; 00001D6E add esp, 4
    DB 033h,0C0h ; 00001D71 xor eax, eax
    DB 05Dh ; 00001D73 pop ebp
    DB 05Fh ; 00001D74 pop edi
    DB 05Eh ; 00001D75 pop esi
    DB 05Bh ; 00001D76 pop ebx
    DB 083h,0C4h,018h ; 00001D77 add esp, 0x18
    DB 0C3h ; 00001D7A ret
    DB 033h,0C0h ; 00001D7B xor eax, eax
    DB 0A3h,0C4h,051h,000h,010h ; 00001D7D mov dword ptr [0x100051c4], eax
    DB 0B9h,0D0h,051h,000h,010h ; 00001D82 mov ecx, 0x100051d0
    DB 06Ah,019h ; 00001D87 push 0x19
    DB 0A3h,0C8h,051h,000h,010h ; 00001D89 mov dword ptr [0x100051c8], eax
    DB 033h,0C0h ; 00001D8E xor eax, eax
    DB 089h,001h ; 00001D90 mov dword ptr [ecx], eax
    DB 089h,041h,004h ; 00001D92 mov dword ptr [ecx + 4], eax
    DB 089h,041h,008h ; 00001D95 mov dword ptr [ecx + 8], eax
    DB 0E8h,033h,006h,000h,000h ; 00001D98 call 0x23d0
    DB 083h,0C4h,004h ; 00001D9D add esp, 4
    DB 033h,0C0h ; 00001DA0 xor eax, eax
    DB 05Dh ; 00001DA2 pop ebp
    DB 05Fh ; 00001DA3 pop edi
    DB 05Eh ; 00001DA4 pop esi
    DB 05Bh ; 00001DA5 pop ebx
    DB 083h,0C4h,018h ; 00001DA6 add esp, 0x18
    DB 0C3h ; 00001DA9 ret
    DB 083h,03Dh,0DCh,051h,000h,010h,000h ; 00001DAA cmp dword ptr [0x100051dc], 0
    DB 074h,019h ; 00001DB1 je 0x1dcc
    DB 0E8h,0E8h,000h,000h,000h ; 00001DB3 call 0x1ea0
    DB 06Ah,019h ; 00001DB8 push 0x19
    DB 0E8h,011h,006h,000h,000h ; 00001DBA call 0x23d0
    DB 083h,0C4h,004h ; 00001DBF add esp, 4
    DB 033h,0C0h ; 00001DC2 xor eax, eax
    DB 05Dh ; 00001DC4 pop ebp
    DB 05Fh ; 00001DC5 pop edi
    DB 05Eh ; 00001DC6 pop esi
    DB 05Bh ; 00001DC7 pop ebx
    DB 083h,0C4h,018h ; 00001DC8 add esp, 0x18
    DB 0C3h ; 00001DCB ret
    DB 06Ah,019h ; 00001DCC push 0x19
    DB 0E8h,0FDh,005h,000h,000h ; 00001DCE call 0x23d0
    DB 083h,0C4h,004h ; 00001DD3 add esp, 4
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 00001DD6 mov eax, 0xffffffff
    DB 05Dh ; 00001DDB pop ebp
    DB 05Fh ; 00001DDC pop edi
    DB 05Eh ; 00001DDD pop esi
    DB 05Bh ; 00001DDE pop ebx
    DB 083h,0C4h,018h ; 00001DDF add esp, 0x18
    DB 0C3h ; 00001DE2 ret
    DB 0CCh ; 00001DE3 int3
    DB 0CCh ; 00001DE4 int3
    DB 0CCh ; 00001DE5 int3
    DB 0CCh ; 00001DE6 int3
    DB 0CCh ; 00001DE7 int3
    DB 0CCh ; 00001DE8 int3
    DB 0CCh ; 00001DE9 int3
    DB 0CCh ; 00001DEA int3
    DB 0CCh ; 00001DEB int3
    DB 0CCh ; 00001DEC int3
    DB 0CCh ; 00001DED int3
    DB 0CCh ; 00001DEE int3
    DB 0CCh ; 00001DEF int3
    DB 0C7h,005h,0DCh,051h,000h,010h,000h,000h,000h,000h ; 00001DF0 mov dword ptr [0x100051dc], 0
    DB 08Bh,044h,024h,004h ; 00001DFA mov eax, dword ptr [esp + 4]
    DB 083h,0F8h,0FEh ; 00001DFE cmp eax, -2
    DB 075h,010h ; 00001E01 jne 0x1e13
    DB 0C7h,005h,0DCh,051h,000h,010h,001h,000h,000h,000h ; 00001E03 mov dword ptr [0x100051dc], 1
    DB 0FFh,025h,03Ch,081h,000h,010h ; 00001E0D jmp dword ptr [0x1000813c]
    DB 083h,0F8h,0FDh ; 00001E13 cmp eax, -3
    DB 075h,010h ; 00001E16 jne 0x1e28
    DB 0C7h,005h,0DCh,051h,000h,010h,001h,000h,000h,000h ; 00001E18 mov dword ptr [0x100051dc], 1
    DB 0FFh,025h,038h,081h,000h,010h ; 00001E22 jmp dword ptr [0x10008138]
    DB 083h,0F8h,0FCh ; 00001E28 cmp eax, -4
    DB 075h,00Fh ; 00001E2B jne 0x1e3c
    DB 0C7h,005h,0DCh,051h,000h,010h,001h,000h,000h,000h ; 00001E2D mov dword ptr [0x100051dc], 1
    DB 0A1h,0F8h,05Ch,000h,010h ; 00001E37 mov eax, dword ptr [0x10005cf8]
    DB 0C3h ; 00001E3C ret
    DB 0CCh ; 00001E3D int3
    DB 0CCh ; 00001E3E int3
    DB 0CCh ; 00001E3F int3
    DB 08Bh,044h,024h,004h ; 00001E40 mov eax, dword ptr [esp + 4]
    DB 02Dh,0A4h,003h,000h,000h ; 00001E44 sub eax, 0x3a4
    DB 083h,0F8h,012h ; 00001E49 cmp eax, 0x12
    DB 077h,00Fh ; 00001E4C ja 0x1e5d
    DB 033h,0C9h ; 00001E4E xor ecx, ecx
    DB 08Ah,088h,08Ch,01Eh,000h,010h ; 00001E50 mov cl, byte ptr [eax + 0x10001e8c]
    DB 0FFh,024h,08Dh,078h,01Eh,000h,010h ; 00001E56 jmp dword ptr [ecx*4 + 0x10001e78]
    DB 033h,0C0h ; 00001E5D xor eax, eax
    DB 0C3h ; 00001E5F ret
    DB 0B8h,011h,004h,000h,000h ; 00001E60 mov eax, 0x411
    DB 0C3h ; 00001E65 ret
    DB 0B8h,004h,008h,000h,000h ; 00001E66 mov eax, 0x804
    DB 0C3h ; 00001E6B ret
    DB 0B8h,012h,004h,000h,000h ; 00001E6C mov eax, 0x412
    DB 0C3h ; 00001E71 ret
    DB 0B8h,004h,004h,000h,000h ; 00001E72 mov eax, 0x404
    DB 0C3h ; 00001E77 ret
    DB 060h ; 00001E78 pushal
    DB 01Eh ; 00001E79 push ds
    DB 000h,010h ; 00001E7A add byte ptr [eax], dl
    DB 066h,01Eh ; 00001E7C push ds
    DB 000h,010h ; 00001E7E add byte ptr [eax], dl
    DB 06Ch ; 00001E80 insb byte ptr es:[edi], dx
    DB 01Eh ; 00001E81 push ds
    DB 000h,010h ; 00001E82 add byte ptr [eax], dl
    DB 072h,01Eh ; 00001E84 jb 0x1ea4
    DB 000h,010h ; 00001E86 add byte ptr [eax], dl
    DB 05Dh ; 00001E88 pop ebp
    DB 01Eh ; 00001E89 push ds
    DB 000h,010h ; 00001E8A add byte ptr [eax], dl
    DB 000h,004h,004h ; 00001E8C add byte ptr [esp + eax], al
    DB 004h,001h ; 00001E8F add al, 1
    DB 004h,004h ; 00001E91 add al, 4
    DB 004h,004h ; 00001E93 add al, 4
    DB 004h,004h ; 00001E95 add al, 4
    DB 004h,004h ; 00001E97 add al, 4
    DB 004h,004h ; 00001E99 add al, 4
    DB 004h,004h ; 00001E9B add al, 4
    DB 002h,003h ; 00001E9D add al, byte ptr [ebx]
    DB 0CCh ; 00001E9F int3
    DB 057h ; 00001EA0 push edi
    DB 033h,0C0h ; 00001EA1 xor eax, eax
    DB 0BFh,0C0h,050h,000h,010h ; 00001EA3 mov edi, 0x100050c0
    DB 0B9h,040h,000h,000h,000h ; 00001EA8 mov ecx, 0x40
    DB 0F3h,0ABh ; 00001EAD rep stosd dword ptr es:[edi], eax
    DB 0AAh ; 00001EAF stosb byte ptr es:[edi], al
    DB 0A3h,0D0h,051h,000h,010h ; 00001EB0 mov dword ptr [0x100051d0], eax
    DB 0B9h,0D0h,051h,000h,010h ; 00001EB5 mov ecx, 0x100051d0
    DB 05Fh ; 00001EBA pop edi
    DB 0A3h,0C4h,051h,000h,010h ; 00001EBB mov dword ptr [0x100051c4], eax
    DB 0A3h,0C8h,051h,000h,010h ; 00001EC0 mov dword ptr [0x100051c8], eax
    DB 089h,041h,004h ; 00001EC5 mov dword ptr [ecx + 4], eax
    DB 089h,041h,008h ; 00001EC8 mov dword ptr [ecx + 8], eax
    DB 0C3h ; 00001ECB ret
    DB 0CCh ; 00001ECC int3
    DB 0CCh ; 00001ECD int3
    DB 0CCh ; 00001ECE int3
    DB 0CCh ; 00001ECF int3
    DB 06Ah,0FDh ; 00001ED0 push -3
    DB 0E8h,0E9h,0FCh,0FFh,0FFh ; 00001ED2 call 0x1bc0
    DB 083h,0C4h,004h ; 00001ED7 add esp, 4
    DB 0C3h ; 00001EDA ret
    DB 0CCh ; 00001EDB int3
    DB 0CCh ; 00001EDC int3
    DB 0CCh ; 00001EDD int3
    DB 0CCh ; 00001EDE int3
    DB 0CCh ; 00001EDF int3
    DB 083h,0ECh,004h ; 00001EE0 sub esp, 4
    DB 053h ; 00001EE3 push ebx
    DB 056h ; 00001EE4 push esi
    DB 057h ; 00001EE5 push edi
    DB 033h,0DBh ; 00001EE6 xor ebx, ebx
    DB 055h ; 00001EE8 push ebp
    DB 033h,0FFh ; 00001EE9 xor edi, edi
    DB 08Bh,035h,04Ch,081h,000h,010h ; 00001EEB mov esi, dword ptr [0x1000814c]
    DB 039h,01Dh,0DCh,052h,000h,010h ; 00001EF1 cmp dword ptr [0x100052dc], ebx
    DB 075h,036h ; 00001EF7 jne 0x1f2f
    DB 0FFh,0D6h ; 00001EF9 call esi
    DB 03Bh,0C3h ; 00001EFB cmp eax, ebx
    DB 08Bh,0F8h ; 00001EFD mov edi, eax
    DB 074h,00Ch ; 00001EFF je 0x1f0d
    DB 0C7h,005h,0DCh,052h,000h,010h,001h,000h,000h,000h ; 00001F01 mov dword ptr [0x100052dc], 1
    DB 0EBh,022h ; 00001F0B jmp 0x1f2f
    DB 0FFh,015h,044h,081h,000h,010h ; 00001F0D call dword ptr [0x10008144]
    DB 08Bh,0D8h ; 00001F13 mov ebx, eax
    DB 085h,0DBh ; 00001F15 test ebx, ebx
    DB 074h,00Ch ; 00001F17 je 0x1f25
    DB 0C7h,005h,0DCh,052h,000h,010h,002h,000h,000h,000h ; 00001F19 mov dword ptr [0x100052dc], 2
    DB 0EBh,00Ah ; 00001F23 jmp 0x1f2f
    DB 033h,0C0h ; 00001F25 xor eax, eax
    DB 05Dh ; 00001F27 pop ebp
    DB 05Fh ; 00001F28 pop edi
    DB 05Eh ; 00001F29 pop esi
    DB 05Bh ; 00001F2A pop ebx
    DB 083h,0C4h,004h ; 00001F2B add esp, 4
    DB 0C3h ; 00001F2E ret
    DB 083h,03Dh,0DCh,052h,000h,010h,001h ; 00001F2F cmp dword ptr [0x100052dc], 1
    DB 00Fh,085h,0A2h,000h,000h,000h ; 00001F36 jne 0x1fde
    DB 085h,0FFh ; 00001F3C test edi, edi
    DB 075h,012h ; 00001F3E jne 0x1f52
    DB 0FFh,0D6h ; 00001F40 call esi
    DB 08Bh,0F8h ; 00001F42 mov edi, eax
    DB 085h,0FFh ; 00001F44 test edi, edi
    DB 075h,00Ah ; 00001F46 jne 0x1f52
    DB 033h,0C0h ; 00001F48 xor eax, eax
    DB 05Dh ; 00001F4A pop ebp
    DB 05Fh ; 00001F4B pop edi
    DB 05Eh ; 00001F4C pop esi
    DB 05Bh ; 00001F4D pop ebx
    DB 083h,0C4h,004h ; 00001F4E add esp, 4
    DB 0C3h ; 00001F51 ret
    DB 066h,083h,03Fh,000h ; 00001F52 cmp word ptr [edi], 0
    DB 08Bh,0F7h ; 00001F56 mov esi, edi
    DB 074h,012h ; 00001F58 je 0x1f6c
    DB 083h,0C6h,002h ; 00001F5A add esi, 2
    DB 066h,083h,03Eh,000h ; 00001F5D cmp word ptr [esi], 0
    DB 075h,0F7h ; 00001F61 jne 0x1f5a
    DB 083h,0C6h,002h ; 00001F63 add esi, 2
    DB 066h,083h,03Eh,000h ; 00001F66 cmp word ptr [esi], 0
    DB 075h,0EEh ; 00001F6A jne 0x1f5a
    DB 02Bh,0F7h ; 00001F6C sub esi, edi
    DB 06Ah,000h ; 00001F6E push 0
    DB 0C1h,0FEh,001h ; 00001F70 sar esi, 1
    DB 06Ah,000h ; 00001F73 push 0
    DB 046h ; 00001F75 inc esi
    DB 06Ah,000h ; 00001F76 push 0
    DB 06Ah,000h ; 00001F78 push 0
    DB 056h ; 00001F7A push esi
    DB 057h ; 00001F7B push edi
    DB 06Ah,000h ; 00001F7C push 0
    DB 06Ah,000h ; 00001F7E push 0
    DB 0FFh,015h,050h,081h,000h,010h ; 00001F80 call dword ptr [0x10008150]
    DB 08Bh,0E8h ; 00001F86 mov ebp, eax
    DB 085h,0EDh ; 00001F88 test ebp, ebp
    DB 074h,041h ; 00001F8A je 0x1fcd
    DB 055h ; 00001F8C push ebp
    DB 0E8h,0BEh,00Dh,000h,000h ; 00001F8D call 0x2d50
    DB 083h,0C4h,004h ; 00001F92 add esp, 4
    DB 08Bh,0D8h ; 00001F95 mov ebx, eax
    DB 085h,0DBh ; 00001F97 test ebx, ebx
    DB 074h,032h ; 00001F99 je 0x1fcd
    DB 06Ah,000h ; 00001F9B push 0
    DB 06Ah,000h ; 00001F9D push 0
    DB 055h ; 00001F9F push ebp
    DB 053h ; 00001FA0 push ebx
    DB 056h ; 00001FA1 push esi
    DB 057h ; 00001FA2 push edi
    DB 06Ah,000h ; 00001FA3 push 0
    DB 06Ah,000h ; 00001FA5 push 0
    DB 0FFh,015h,050h,081h,000h,010h ; 00001FA7 call dword ptr [0x10008150]
    DB 085h,0C0h ; 00001FAD test eax, eax
    DB 075h,00Bh ; 00001FAF jne 0x1fbc
    DB 053h ; 00001FB1 push ebx
    DB 0E8h,0C9h,005h,000h,000h ; 00001FB2 call 0x2580
    DB 083h,0C4h,004h ; 00001FB7 add esp, 4
    DB 033h,0DBh ; 00001FBA xor ebx, ebx
    DB 057h ; 00001FBC push edi
    DB 0FFh,015h,048h,081h,000h,010h ; 00001FBD call dword ptr [0x10008148]
    DB 08Bh,0C3h ; 00001FC3 mov eax, ebx
    DB 05Dh ; 00001FC5 pop ebp
    DB 05Fh ; 00001FC6 pop edi
    DB 05Eh ; 00001FC7 pop esi
    DB 05Bh ; 00001FC8 pop ebx
    DB 083h,0C4h,004h ; 00001FC9 add esp, 4
    DB 0C3h ; 00001FCC ret
    DB 057h ; 00001FCD push edi
    DB 0FFh,015h,048h,081h,000h,010h ; 00001FCE call dword ptr [0x10008148]
    DB 033h,0C0h ; 00001FD4 xor eax, eax
    DB 05Dh ; 00001FD6 pop ebp
    DB 05Fh ; 00001FD7 pop edi
    DB 05Eh ; 00001FD8 pop esi
    DB 05Bh ; 00001FD9 pop ebx
    DB 083h,0C4h,004h ; 00001FDA add esp, 4
    DB 0C3h ; 00001FDD ret
    DB 083h,03Dh,0DCh,052h,000h,010h,002h ; 00001FDE cmp dword ptr [0x100052dc], 2
    DB 075h,07Bh ; 00001FE5 jne 0x2062
    DB 085h,0DBh ; 00001FE7 test ebx, ebx
    DB 075h,016h ; 00001FE9 jne 0x2001
    DB 0FFh,015h,044h,081h,000h,010h ; 00001FEB call dword ptr [0x10008144]
    DB 08Bh,0D8h ; 00001FF1 mov ebx, eax
    DB 085h,0DBh ; 00001FF3 test ebx, ebx
    DB 075h,00Ah ; 00001FF5 jne 0x2001
    DB 033h,0C0h ; 00001FF7 xor eax, eax
    DB 05Dh ; 00001FF9 pop ebp
    DB 05Fh ; 00001FFA pop edi
    DB 05Eh ; 00001FFB pop esi
    DB 05Bh ; 00001FFC pop ebx
    DB 083h,0C4h,004h ; 00001FFD add esp, 4
    DB 0C3h ; 00002000 ret
    DB 08Bh,0EBh ; 00002001 mov ebp, ebx
    DB 080h,03Bh,000h ; 00002003 cmp byte ptr [ebx], 0
    DB 074h,00Eh ; 00002006 je 0x2016
    DB 045h ; 00002008 inc ebp
    DB 080h,07Dh,000h,000h ; 00002009 cmp byte ptr [ebp], 0
    DB 075h,0F9h ; 0000200D jne 0x2008
    DB 045h ; 0000200F inc ebp
    DB 080h,07Dh,000h,000h ; 00002010 cmp byte ptr [ebp], 0
    DB 075h,0F2h ; 00002014 jne 0x2008
    DB 02Bh,0EBh ; 00002016 sub ebp, ebx
    DB 045h ; 00002018 inc ebp
    DB 055h ; 00002019 push ebp
    DB 0E8h,031h,00Dh,000h,000h ; 0000201A call 0x2d50
    DB 089h,044h,024h,014h ; 0000201F mov dword ptr [esp + 0x14], eax
    DB 083h,0C4h,004h ; 00002023 add esp, 4
    DB 085h,0C0h ; 00002026 test eax, eax
    DB 075h,011h ; 00002028 jne 0x203b
    DB 053h ; 0000202A push ebx
    DB 0FFh,015h,040h,081h,000h,010h ; 0000202B call dword ptr [0x10008140]
    DB 033h,0C0h ; 00002031 xor eax, eax
    DB 05Dh ; 00002033 pop ebp
    DB 05Fh ; 00002034 pop edi
    DB 05Eh ; 00002035 pop esi
    DB 05Bh ; 00002036 pop ebx
    DB 083h,0C4h,004h ; 00002037 add esp, 4
    DB 0C3h ; 0000203A ret
    DB 08Bh,07Ch,024h,010h ; 0000203B mov edi, dword ptr [esp + 0x10]
    DB 08Bh,0F3h ; 0000203F mov esi, ebx
    DB 08Bh,0CDh ; 00002041 mov ecx, ebp
    DB 0C1h,0E9h,002h ; 00002043 shr ecx, 2
    DB 0F3h,0A5h ; 00002046 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 08Bh,0CDh ; 00002048 mov ecx, ebp
    DB 053h ; 0000204A push ebx
    DB 083h,0E1h,003h ; 0000204B and ecx, 3
    DB 0F3h,0A4h ; 0000204E rep movsb byte ptr es:[edi], byte ptr [esi]
    DB 0FFh,015h,040h,081h,000h,010h ; 00002050 call dword ptr [0x10008140]
    DB 08Bh,044h,024h,010h ; 00002056 mov eax, dword ptr [esp + 0x10]
    DB 05Dh ; 0000205A pop ebp
    DB 05Fh ; 0000205B pop edi
    DB 05Eh ; 0000205C pop esi
    DB 05Bh ; 0000205D pop ebx
    DB 083h,0C4h,004h ; 0000205E add esp, 4
    DB 0C3h ; 00002061 ret
    DB 033h,0C0h ; 00002062 xor eax, eax
    DB 05Dh ; 00002064 pop ebp
    DB 05Fh ; 00002065 pop edi
    DB 05Eh ; 00002066 pop esi
    DB 05Bh ; 00002067 pop ebx
    DB 083h,0C4h,004h ; 00002068 add esp, 4
    DB 0C3h ; 0000206B ret
    DB 0CCh ; 0000206C int3
    DB 0CCh ; 0000206D int3
    DB 0CCh ; 0000206E int3
    DB 0CCh ; 0000206F int3
    DB 08Bh,044h,024h,004h ; 00002070 mov eax, dword ptr [esp + 4]
    DB 0A3h,044h,050h,000h,010h ; 00002074 mov dword ptr [0x10005044], eax
    DB 0C3h ; 00002079 ret
    DB 0CCh ; 0000207A int3
    DB 0CCh ; 0000207B int3
    DB 0CCh ; 0000207C int3
    DB 0CCh ; 0000207D int3
    DB 0CCh ; 0000207E int3
    DB 0CCh ; 0000207F int3
    DB 0A1h,040h,050h,000h,010h ; 00002080 mov eax, dword ptr [0x10005040]
    DB 083h,0F8h,001h ; 00002085 cmp eax, 1
    DB 074h,00Dh ; 00002088 je 0x2097
    DB 085h,0C0h ; 0000208A test eax, eax
    DB 075h,02Eh ; 0000208C jne 0x20bc
    DB 083h,03Dh,044h,050h,000h,010h,001h ; 0000208E cmp dword ptr [0x10005044], 1
    DB 075h,025h ; 00002095 jne 0x20bc
    DB 068h,0FCh,000h,000h,000h ; 00002097 push 0xfc
    DB 0E8h,01Fh,000h,000h,000h ; 0000209C call 0x20c0
    DB 083h,0C4h,004h ; 000020A1 add esp, 4
    DB 0A1h,070h,053h,000h,010h ; 000020A4 mov eax, dword ptr [0x10005370]
    DB 085h,0C0h ; 000020A9 test eax, eax
    DB 074h,002h ; 000020AB je 0x20af
    DB 0FFh,0D0h ; 000020AD call eax
    DB 068h,0FFh,000h,000h,000h ; 000020AF push 0xff
    DB 0E8h,007h,000h,000h,000h ; 000020B4 call 0x20c0
    DB 083h,0C4h,004h ; 000020B9 add esp, 4
    DB 0C3h ; 000020BC ret
    DB 0CCh ; 000020BD int3
    DB 0CCh ; 000020BE int3
    DB 0CCh ; 000020BF int3
    DB 081h,0ECh,0A8h,001h,000h,000h ; 000020C0 sub esp, 0x1a8
    DB 033h,0C9h ; 000020C6 xor ecx, ecx
    DB 0B8h,0E0h,052h,000h,010h ; 000020C8 mov eax, 0x100052e0
    DB 053h ; 000020CD push ebx
    DB 08Bh,094h,024h,0B0h,001h,000h,000h ; 000020CE mov edx, dword ptr [esp + 0x1b0]
    DB 056h ; 000020D5 push esi
    DB 057h ; 000020D6 push edi
    DB 055h ; 000020D7 push ebp
    DB 039h,010h ; 000020D8 cmp dword ptr [eax], edx
    DB 074h,00Bh ; 000020DA je 0x20e7
    DB 083h,0C0h,008h ; 000020DC add eax, 8
    DB 041h ; 000020DF inc ecx
    DB 03Dh,070h,053h,000h,010h ; 000020E0 cmp eax, 0x10005370
    DB 072h,0F1h ; 000020E5 jb 0x20d8
    DB 039h,014h,0CDh,0E0h,052h,000h,010h ; 000020E7 cmp dword ptr [ecx*8 + 0x100052e0], edx
    DB 08Dh,01Ch,0CDh,000h,000h,000h,000h ; 000020EE lea ebx, [ecx*8]
    DB 00Fh,085h,0B0h,001h,000h,000h ; 000020F5 jne 0x22ab
    DB 083h,03Dh,040h,050h,000h,010h,001h ; 000020FB cmp dword ptr [0x10005040], 1
    DB 00Fh,084h,05Fh,001h,000h,000h ; 00002102 je 0x2267
    DB 083h,03Dh,040h,050h,000h,010h,000h ; 00002108 cmp dword ptr [0x10005040], 0
    DB 075h,00Dh ; 0000210F jne 0x211e
    DB 083h,03Dh,044h,050h,000h,010h,001h ; 00002111 cmp dword ptr [0x10005044], 1
    DB 00Fh,084h,049h,001h,000h,000h ; 00002118 je 0x2267
    DB 081h,0FAh,0FCh,000h,000h,000h ; 0000211E cmp edx, 0xfc
    DB 00Fh,084h,081h,001h,000h,000h ; 00002124 je 0x22ab
    DB 08Dh,084h,024h,0B4h,000h,000h,000h ; 0000212A lea eax, [esp + 0xb4]
    DB 068h,004h,001h,000h,000h ; 00002131 push 0x104
    DB 050h ; 00002136 push eax
    DB 08Bh,02Dh,030h,081h,000h,010h ; 00002137 mov ebp, dword ptr [0x10008130]
    DB 06Ah,000h ; 0000213D push 0
    DB 0FFh,0D5h ; 0000213F call ebp
    DB 085h,0C0h ; 00002141 test eax, eax
    DB 075h,016h ; 00002143 jne 0x215b
    DB 0BEh,0F0h,042h,000h,010h ; 00002145 mov esi, 0x100042f0
    DB 08Dh,0BCh,024h,0B4h,000h,000h,000h ; 0000214A lea edi, [esp + 0xb4]
    DB 0B9h,005h,000h,000h,000h ; 00002151 mov ecx, 5
    DB 0F3h,0A5h ; 00002156 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 066h,0A5h ; 00002158 movsw word ptr es:[edi], word ptr [esi]
    DB 0A4h ; 0000215A movsb byte ptr es:[edi], byte ptr [esi]
    DB 08Dh,0ACh,024h,0B4h,000h,000h,000h ; 0000215B lea ebp, [esp + 0xb4]
    DB 08Dh,0BCh,024h,0B4h,000h,000h,000h ; 00002162 lea edi, [esp + 0xb4]
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 00002169 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 0000216E sub eax, eax
    DB 0F2h,0AEh ; 00002170 repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 00002172 not ecx
    DB 083h,0F9h,03Ch ; 00002174 cmp ecx, 0x3c
    DB 076h,026h ; 00002177 jbe 0x219f
    DB 08Dh,0BCh,024h,0B4h,000h,000h,000h ; 00002179 lea edi, [esp + 0xb4]
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 00002180 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 00002185 sub eax, eax
    DB 06Ah,003h ; 00002187 push 3
    DB 0F2h,0AEh ; 00002189 repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 0000218B not ecx
    DB 08Dh,06Ch,00Ch,07Ch ; 0000218D lea ebp, [esp + ecx + 0x7c]
    DB 068h,0ECh,042h,000h,010h ; 00002191 push 0x100042ec
    DB 055h ; 00002196 push ebp
    DB 0E8h,024h,00Dh,000h,000h ; 00002197 call 0x2ec0
    DB 083h,0C4h,00Ch ; 0000219C add esp, 0xc
    DB 0BEh,0D0h,042h,000h,010h ; 0000219F mov esi, 0x100042d0
    DB 08Dh,07Ch,024h,014h ; 000021A4 lea edi, [esp + 0x14]
    DB 0B9h,006h,000h,000h,000h ; 000021A8 mov ecx, 6
    DB 0F3h,0A5h ; 000021AD rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 066h,0A5h ; 000021AF movsw word ptr es:[edi], word ptr [esi]
    DB 08Bh,0FDh ; 000021B1 mov edi, ebp
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 000021B3 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 000021B8 sub eax, eax
    DB 0F2h,0AEh ; 000021BA repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 000021BC not ecx
    DB 02Bh,0F9h ; 000021BE sub edi, ecx
    DB 08Bh,0D1h ; 000021C0 mov edx, ecx
    DB 08Bh,0F7h ; 000021C2 mov esi, edi
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 000021C4 mov ecx, 0xffffffff
    DB 08Dh,07Ch,024h,014h ; 000021C9 lea edi, [esp + 0x14]
    DB 02Bh,0C0h ; 000021CD sub eax, eax
    DB 0F2h,0AEh ; 000021CF repne scasb al, byte ptr es:[edi]
    DB 04Fh ; 000021D1 dec edi
    DB 08Bh,0CAh ; 000021D2 mov ecx, edx
    DB 0C1h,0E9h,002h ; 000021D4 shr ecx, 2
    DB 0F3h,0A5h ; 000021D7 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 08Bh,0CAh ; 000021D9 mov ecx, edx
    DB 083h,0E1h,003h ; 000021DB and ecx, 3
    DB 0F3h,0A4h ; 000021DE rep movsb byte ptr es:[edi], byte ptr [esi]
    DB 0BFh,0CCh,042h,000h,010h ; 000021E0 mov edi, 0x100042cc
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 000021E5 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 000021EA sub eax, eax
    DB 0F2h,0AEh ; 000021EC repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 000021EE not ecx
    DB 02Bh,0F9h ; 000021F0 sub edi, ecx
    DB 08Bh,0D1h ; 000021F2 mov edx, ecx
    DB 08Bh,0F7h ; 000021F4 mov esi, edi
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 000021F6 mov ecx, 0xffffffff
    DB 08Dh,07Ch,024h,014h ; 000021FB lea edi, [esp + 0x14]
    DB 02Bh,0C0h ; 000021FF sub eax, eax
    DB 0F2h,0AEh ; 00002201 repne scasb al, byte ptr es:[edi]
    DB 04Fh ; 00002203 dec edi
    DB 08Bh,0CAh ; 00002204 mov ecx, edx
    DB 0C1h,0E9h,002h ; 00002206 shr ecx, 2
    DB 0F3h,0A5h ; 00002209 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 08Bh,0CAh ; 0000220B mov ecx, edx
    DB 083h,0E1h,003h ; 0000220D and ecx, 3
    DB 0F3h,0A4h ; 00002210 rep movsb byte ptr es:[edi], byte ptr [esi]
    DB 08Bh,0BBh,0E4h,052h,000h,010h ; 00002212 mov edi, dword ptr [ebx + 0x100052e4]
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 00002218 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 0000221D sub eax, eax
    DB 0F2h,0AEh ; 0000221F repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 00002221 not ecx
    DB 02Bh,0F9h ; 00002223 sub edi, ecx
    DB 08Bh,0F7h ; 00002225 mov esi, edi
    DB 08Bh,0D1h ; 00002227 mov edx, ecx
    DB 08Dh,07Ch,024h,014h ; 00002229 lea edi, [esp + 0x14]
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 0000222D mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 00002232 sub eax, eax
    DB 0F2h,0AEh ; 00002234 repne scasb al, byte ptr es:[edi]
    DB 04Fh ; 00002236 dec edi
    DB 08Bh,0CAh ; 00002237 mov ecx, edx
    DB 0C1h,0E9h,002h ; 00002239 shr ecx, 2
    DB 0F3h,0A5h ; 0000223C rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 08Bh,0CAh ; 0000223E mov ecx, edx
    DB 068h,010h,020h,001h,000h ; 00002240 push 0x12010
    DB 083h,0E1h,003h ; 00002245 and ecx, 3
    DB 068h,0A4h,042h,000h,010h ; 00002248 push 0x100042a4
    DB 0F3h,0A4h ; 0000224D rep movsb byte ptr es:[edi], byte ptr [esi]
    DB 08Dh,044h,024h,01Ch ; 0000224F lea eax, [esp + 0x1c]
    DB 050h ; 00002253 push eax
    DB 0E8h,0C7h,00Bh,000h,000h ; 00002254 call 0x2e20
    DB 083h,0C4h,00Ch ; 00002259 add esp, 0xc
    DB 05Dh ; 0000225C pop ebp
    DB 05Fh ; 0000225D pop edi
    DB 05Eh ; 0000225E pop esi
    DB 05Bh ; 0000225F pop ebx
    DB 081h,0C4h,0A8h,001h,000h,000h ; 00002260 add esp, 0x1a8
    DB 0C3h ; 00002266 ret
    DB 083h,03Dh,080h,072h,000h,010h,000h ; 00002267 cmp dword ptr [0x10007280], 0
    DB 074h,00Dh ; 0000226E je 0x227d
    DB 0A1h,080h,072h,000h,010h ; 00002270 mov eax, dword ptr [0x10007280]
    DB 08Bh,070h,048h ; 00002275 mov esi, dword ptr [eax + 0x48]
    DB 083h,0FEh,0FFh ; 00002278 cmp esi, -1
    DB 075h,00Ah ; 0000227B jne 0x2287
    DB 06Ah,0F4h ; 0000227D push -0xc
    DB 0FFh,015h,024h,081h,000h,010h ; 0000227F call dword ptr [0x10008124]
    DB 08Bh,0F0h ; 00002285 mov esi, eax
    DB 08Bh,093h,0E4h,052h,000h,010h ; 00002287 mov edx, dword ptr [ebx + 0x100052e4]
    DB 06Ah,000h ; 0000228D push 0
    DB 08Dh,044h,024h,014h ; 0000228F lea eax, [esp + 0x14]
    DB 08Bh,0FAh ; 00002293 mov edi, edx
    DB 050h ; 00002295 push eax
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 00002296 mov ecx, 0xffffffff
    DB 02Bh,0C0h ; 0000229B sub eax, eax
    DB 0F2h,0AEh ; 0000229D repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D1h ; 0000229F not ecx
    DB 049h ; 000022A1 dec ecx
    DB 051h ; 000022A2 push ecx
    DB 052h ; 000022A3 push edx
    DB 056h ; 000022A4 push esi
    DB 0FFh,015h,054h,081h,000h,010h ; 000022A5 call dword ptr [0x10008154]
    DB 05Dh ; 000022AB pop ebp
    DB 05Fh ; 000022AC pop edi
    DB 05Eh ; 000022AD pop esi
    DB 05Bh ; 000022AE pop ebx
    DB 081h,0C4h,0A8h,001h,000h,000h ; 000022AF add esp, 0x1a8
    DB 0C3h ; 000022B5 ret
    DB 0CCh ; 000022B6 int3
    DB 0CCh ; 000022B7 int3
    DB 0CCh ; 000022B8 int3
    DB 0CCh ; 000022B9 int3
    DB 0CCh ; 000022BA int3
    DB 0CCh ; 000022BB int3
    DB 0CCh ; 000022BC int3
    DB 0CCh ; 000022BD int3
    DB 0CCh ; 000022BE int3
    DB 0CCh ; 000022BF int3
    DB 056h ; 000022C0 push esi
    DB 0A1h,0BCh,053h,000h,010h ; 000022C1 mov eax, dword ptr [0x100053bc]
    DB 050h ; 000022C6 push eax
    DB 08Bh,035h,058h,081h,000h,010h ; 000022C7 mov esi, dword ptr [0x10008158]
    DB 0FFh,0D6h ; 000022CD call esi
    DB 08Bh,00Dh,0ACh,053h,000h,010h ; 000022CF mov ecx, dword ptr [0x100053ac]
    DB 051h ; 000022D5 push ecx
    DB 0FFh,0D6h ; 000022D6 call esi
    DB 0A1h,09Ch,053h,000h,010h ; 000022D8 mov eax, dword ptr [0x1000539c]
    DB 050h ; 000022DD push eax
    DB 0FFh,0D6h ; 000022DE call esi
    DB 0A1h,07Ch,053h,000h,010h ; 000022E0 mov eax, dword ptr [0x1000537c]
    DB 050h ; 000022E5 push eax
    DB 0FFh,0D6h ; 000022E6 call esi
    DB 05Eh ; 000022E8 pop esi
    DB 0C3h ; 000022E9 ret
    DB 0CCh ; 000022EA int3
    DB 0CCh ; 000022EB int3
    DB 0CCh ; 000022EC int3
    DB 0CCh ; 000022ED int3
    DB 0CCh ; 000022EE int3
    DB 0CCh ; 000022EF int3
    DB 053h ; 000022F0 push ebx
    DB 056h ; 000022F1 push esi
    DB 057h ; 000022F2 push edi
    DB 08Bh,035h,02Ch,081h,000h,010h ; 000022F3 mov esi, dword ptr [0x1000812c]
    DB 033h,0FFh ; 000022F9 xor edi, edi
    DB 08Dh,01Ch,0BDh,078h,053h,000h,010h ; 000022FB lea ebx, [edi*4 + 0x10005378]
    DB 08Bh,003h ; 00002302 mov eax, dword ptr [ebx]
    DB 085h,0C0h ; 00002304 test eax, eax
    DB 074h,022h ; 00002306 je 0x232a
    DB 083h,0FFh,011h ; 00002308 cmp edi, 0x11
    DB 074h,01Dh ; 0000230B je 0x232a
    DB 083h,0FFh,00Dh ; 0000230D cmp edi, 0xd
    DB 074h,018h ; 00002310 je 0x232a
    DB 083h,0FFh,009h ; 00002312 cmp edi, 9
    DB 074h,013h ; 00002315 je 0x232a
    DB 083h,0FFh,001h ; 00002317 cmp edi, 1
    DB 074h,00Eh ; 0000231A je 0x232a
    DB 050h ; 0000231C push eax
    DB 0FFh,0D6h ; 0000231D call esi
    DB 08Bh,003h ; 0000231F mov eax, dword ptr [ebx]
    DB 050h ; 00002321 push eax
    DB 0E8h,059h,002h,000h,000h ; 00002322 call 0x2580
    DB 083h,0C4h,004h ; 00002327 add esp, 4
    DB 047h ; 0000232A inc edi
    DB 083h,0FFh,030h ; 0000232B cmp edi, 0x30
    DB 07Ch,0CBh ; 0000232E jl 0x22fb
    DB 0A1h,09Ch,053h,000h,010h ; 00002330 mov eax, dword ptr [0x1000539c]
    DB 050h ; 00002335 push eax
    DB 0FFh,0D6h ; 00002336 call esi
    DB 0A1h,0ACh,053h,000h,010h ; 00002338 mov eax, dword ptr [0x100053ac]
    DB 050h ; 0000233D push eax
    DB 0FFh,0D6h ; 0000233E call esi
    DB 0A1h,0BCh,053h,000h,010h ; 00002340 mov eax, dword ptr [0x100053bc]
    DB 050h ; 00002345 push eax
    DB 0FFh,0D6h ; 00002346 call esi
    DB 0A1h,07Ch,053h,000h,010h ; 00002348 mov eax, dword ptr [0x1000537c]
    DB 050h ; 0000234D push eax
    DB 0FFh,0D6h ; 0000234E call esi
    DB 05Fh ; 00002350 pop edi
    DB 05Eh ; 00002351 pop esi
    DB 05Bh ; 00002352 pop ebx
    DB 0C3h ; 00002353 ret
    DB 0CCh ; 00002354 int3
    DB 0CCh ; 00002355 int3
    DB 0CCh ; 00002356 int3
    DB 0CCh ; 00002357 int3
    DB 0CCh ; 00002358 int3
    DB 0CCh ; 00002359 int3
    DB 0CCh ; 0000235A int3
    DB 0CCh ; 0000235B int3
    DB 0CCh ; 0000235C int3
    DB 0CCh ; 0000235D int3
    DB 0CCh ; 0000235E int3
    DB 0CCh ; 0000235F int3
    DB 055h ; 00002360 push ebp
    DB 08Bh,044h,024h,008h ; 00002361 mov eax, dword ptr [esp + 8]
    DB 08Bh,0ECh ; 00002365 mov ebp, esp
    DB 056h ; 00002367 push esi
    DB 057h ; 00002368 push edi
    DB 08Dh,03Ch,085h,078h,053h,000h,010h ; 00002369 lea edi, [eax*4 + 0x10005378]
    DB 083h,03Fh,000h ; 00002370 cmp dword ptr [edi], 0
    DB 075h,046h ; 00002373 jne 0x23bb
    DB 06Ah,018h ; 00002375 push 0x18
    DB 0E8h,0D4h,009h,000h,000h ; 00002377 call 0x2d50
    DB 083h,0C4h,004h ; 0000237C add esp, 4
    DB 08Bh,0F0h ; 0000237F mov esi, eax
    DB 085h,0F6h ; 00002381 test esi, esi
    DB 075h,00Ah ; 00002383 jne 0x238f
    DB 06Ah,011h ; 00002385 push 0x11
    DB 0E8h,0A4h,0EEh,0FFh,0FFh ; 00002387 call 0x1230
    DB 083h,0C4h,004h ; 0000238C add esp, 4
    DB 06Ah,011h ; 0000238F push 0x11
    DB 0E8h,0CAh,0FFh,0FFh,0FFh ; 00002391 call 0x2360
    DB 083h,0C4h,004h ; 00002396 add esp, 4
    DB 083h,03Fh,000h ; 00002399 cmp dword ptr [edi], 0
    DB 056h ; 0000239C push esi
    DB 075h,00Ah ; 0000239D jne 0x23a9
    DB 0FFh,015h,058h,081h,000h,010h ; 0000239F call dword ptr [0x10008158]
    DB 089h,037h ; 000023A5 mov dword ptr [edi], esi
    DB 0EBh,008h ; 000023A7 jmp 0x23b1
    DB 0E8h,0D2h,001h,000h,000h ; 000023A9 call 0x2580
    DB 083h,0C4h,004h ; 000023AE add esp, 4
    DB 06Ah,011h ; 000023B1 push 0x11
    DB 0E8h,018h,000h,000h,000h ; 000023B3 call 0x23d0
    DB 083h,0C4h,004h ; 000023B8 add esp, 4
    DB 08Bh,007h ; 000023BB mov eax, dword ptr [edi]
    DB 050h ; 000023BD push eax
    DB 0FFh,015h,05Ch,081h,000h,010h ; 000023BE call dword ptr [0x1000815c]
    DB 05Fh ; 000023C4 pop edi
    DB 05Eh ; 000023C5 pop esi
    DB 05Dh ; 000023C6 pop ebp
    DB 0C3h ; 000023C7 ret
    DB 0CCh ; 000023C8 int3
    DB 0CCh ; 000023C9 int3
    DB 0CCh ; 000023CA int3
    DB 0CCh ; 000023CB int3
    DB 0CCh ; 000023CC int3
    DB 0CCh ; 000023CD int3
    DB 0CCh ; 000023CE int3
    DB 0CCh ; 000023CF int3
    DB 055h ; 000023D0 push ebp
    DB 08Bh,044h,024h,008h ; 000023D1 mov eax, dword ptr [esp + 8]
    DB 08Bh,0ECh ; 000023D5 mov ebp, esp
    DB 08Bh,00Ch,085h,078h,053h,000h,010h ; 000023D7 mov ecx, dword ptr [eax*4 + 0x10005378]
    DB 051h ; 000023DE push ecx
    DB 0FFh,015h,060h,081h,000h,010h ; 000023DF call dword ptr [0x10008160]
    DB 05Dh ; 000023E5 pop ebp
    DB 0C3h ; 000023E6 ret
    DB 0CCh ; 000023E7 int3
    DB 0CCh ; 000023E8 int3
    DB 0CCh ; 000023E9 int3
    DB 0CCh ; 000023EA int3
    DB 0CCh ; 000023EB int3
    DB 0CCh ; 000023EC int3
    DB 0CCh ; 000023ED int3
    DB 0CCh ; 000023EE int3
    DB 0CCh ; 000023EF int3
    DB 055h ; 000023F0 push ebp
    DB 08Bh,044h,024h,008h ; 000023F1 mov eax, dword ptr [esp + 8]
    DB 08Bh,0ECh ; 000023F5 mov ebp, esp
    DB 03Dh,010h,05Dh,000h,010h ; 000023F7 cmp eax, 0x10005d10
    DB 072h,01Ch ; 000023FC jb 0x241a
    DB 03Dh,070h,05Fh,000h,010h ; 000023FE cmp eax, 0x10005f70
    DB 077h,015h ; 00002403 ja 0x241a
    DB 02Dh,010h,05Dh,000h,010h ; 00002405 sub eax, 0x10005d10
    DB 0C1h,0F8h,005h ; 0000240A sar eax, 5
    DB 083h,0C0h,01Ch ; 0000240D add eax, 0x1c
    DB 050h ; 00002410 push eax
    DB 0E8h,04Ah,0FFh,0FFh,0FFh ; 00002411 call 0x2360
    DB 08Bh,0E5h ; 00002416 mov esp, ebp
    DB 05Dh ; 00002418 pop ebp
    DB 0C3h ; 00002419 ret
    DB 083h,0C0h,020h ; 0000241A add eax, 0x20
    DB 050h ; 0000241D push eax
    DB 0FFh,015h,05Ch,081h,000h,010h ; 0000241E call dword ptr [0x1000815c]
    DB 05Dh ; 00002424 pop ebp
    DB 0C3h ; 00002425 ret
    DB 0CCh ; 00002426 int3
    DB 0CCh ; 00002427 int3
    DB 0CCh ; 00002428 int3
    DB 0CCh ; 00002429 int3
    DB 0CCh ; 0000242A int3
    DB 0CCh ; 0000242B int3
    DB 0CCh ; 0000242C int3
    DB 0CCh ; 0000242D int3
    DB 0CCh ; 0000242E int3
    DB 0CCh ; 0000242F int3
    DB 055h ; 00002430 push ebp
    DB 08Bh,044h,024h,008h ; 00002431 mov eax, dword ptr [esp + 8]
    DB 08Bh,0ECh ; 00002435 mov ebp, esp
    DB 083h,0F8h,014h ; 00002437 cmp eax, 0x14
    DB 07Dh,00Dh ; 0000243A jge 0x2449
    DB 083h,0C0h,01Ch ; 0000243C add eax, 0x1c
    DB 050h ; 0000243F push eax
    DB 0E8h,01Bh,0FFh,0FFh,0FFh ; 00002440 call 0x2360
    DB 08Bh,0E5h ; 00002445 mov esp, ebp
    DB 05Dh ; 00002447 pop ebp
    DB 0C3h ; 00002448 ret
    DB 08Bh,045h,00Ch ; 00002449 mov eax, dword ptr [ebp + 0xc]
    DB 083h,0C0h,020h ; 0000244C add eax, 0x20
    DB 050h ; 0000244F push eax
    DB 0FFh,015h,05Ch,081h,000h,010h ; 00002450 call dword ptr [0x1000815c]
    DB 05Dh ; 00002456 pop ebp
    DB 0C3h ; 00002457 ret
    DB 0CCh ; 00002458 int3
    DB 0CCh ; 00002459 int3
    DB 0CCh ; 0000245A int3
    DB 0CCh ; 0000245B int3
    DB 0CCh ; 0000245C int3
    DB 0CCh ; 0000245D int3
    DB 0CCh ; 0000245E int3
    DB 0CCh ; 0000245F int3
    DB 055h ; 00002460 push ebp
    DB 08Bh,044h,024h,008h ; 00002461 mov eax, dword ptr [esp + 8]
    DB 08Bh,0ECh ; 00002465 mov ebp, esp
    DB 03Dh,010h,05Dh,000h,010h ; 00002467 cmp eax, 0x10005d10
    DB 072h,01Ch ; 0000246C jb 0x248a
    DB 03Dh,070h,05Fh,000h,010h ; 0000246E cmp eax, 0x10005f70
    DB 077h,015h ; 00002473 ja 0x248a
    DB 02Dh,010h,05Dh,000h,010h ; 00002475 sub eax, 0x10005d10
    DB 0C1h,0F8h,005h ; 0000247A sar eax, 5
    DB 083h,0C0h,01Ch ; 0000247D add eax, 0x1c
    DB 050h ; 00002480 push eax
    DB 0E8h,04Ah,0FFh,0FFh,0FFh ; 00002481 call 0x23d0
    DB 08Bh,0E5h ; 00002486 mov esp, ebp
    DB 05Dh ; 00002488 pop ebp
    DB 0C3h ; 00002489 ret
    DB 083h,0C0h,020h ; 0000248A add eax, 0x20
    DB 050h ; 0000248D push eax
    DB 0FFh,015h,060h,081h,000h,010h ; 0000248E call dword ptr [0x10008160]
    DB 05Dh ; 00002494 pop ebp
    DB 0C3h ; 00002495 ret
    DB 0CCh ; 00002496 int3
    DB 0CCh ; 00002497 int3
    DB 0CCh ; 00002498 int3
    DB 0CCh ; 00002499 int3
    DB 0CCh ; 0000249A int3
    DB 0CCh ; 0000249B int3
    DB 0CCh ; 0000249C int3
    DB 0CCh ; 0000249D int3
    DB 0CCh ; 0000249E int3
    DB 0CCh ; 0000249F int3
    DB 055h ; 000024A0 push ebp
    DB 08Bh,044h,024h,008h ; 000024A1 mov eax, dword ptr [esp + 8]
    DB 08Bh,0ECh ; 000024A5 mov ebp, esp
    DB 083h,0F8h,014h ; 000024A7 cmp eax, 0x14
    DB 07Dh,00Dh ; 000024AA jge 0x24b9
    DB 083h,0C0h,01Ch ; 000024AC add eax, 0x1c
    DB 050h ; 000024AF push eax
    DB 0E8h,01Bh,0FFh,0FFh,0FFh ; 000024B0 call 0x23d0
    DB 08Bh,0E5h ; 000024B5 mov esp, ebp
    DB 05Dh ; 000024B7 pop ebp
    DB 0C3h ; 000024B8 ret
    DB 08Bh,045h,00Ch ; 000024B9 mov eax, dword ptr [ebp + 0xc]
    DB 083h,0C0h,020h ; 000024BC add eax, 0x20
    DB 050h ; 000024BF push eax
    DB 0FFh,015h,060h,081h,000h,010h ; 000024C0 call dword ptr [0x10008160]
    DB 05Dh ; 000024C6 pop ebp
    DB 0C3h ; 000024C7 ret
    DB 0CCh ; 000024C8 int3
    DB 0CCh ; 000024C9 int3
    DB 0CCh ; 000024CA int3
    DB 0CCh ; 000024CB int3
    DB 0CCh ; 000024CC int3
    DB 0CCh ; 000024CD int3
    DB 0CCh ; 000024CE int3
    DB 0CCh ; 000024CF int3
    DB 053h ; 000024D0 push ebx
    DB 056h ; 000024D1 push esi
    DB 08Bh,074h,024h,010h ; 000024D2 mov esi, dword ptr [esp + 0x10]
    DB 057h ; 000024D6 push edi
    DB 00Fh,0AFh,074h,024h,010h ; 000024D7 imul esi, dword ptr [esp + 0x10]
    DB 055h ; 000024DC push ebp
    DB 083h,0FEh,0E0h ; 000024DD cmp esi, -0x20
    DB 077h,011h ; 000024E0 ja 0x24f3
    DB 085h,0F6h ; 000024E2 test esi, esi
    DB 074h,008h ; 000024E4 je 0x24ee
    DB 083h,0C6h,00Fh ; 000024E6 add esi, 0xf
    DB 083h,0E6h,0F0h ; 000024E9 and esi, 0xfffffff0
    DB 0EBh,005h ; 000024EC jmp 0x24f3
    DB 0BEh,010h,000h,000h,000h ; 000024EE mov esi, 0x10
    DB 08Bh,01Dh,064h,081h,000h,010h ; 000024F3 mov ebx, dword ptr [0x10008164]
    DB 033h,0EDh ; 000024F9 xor ebp, ebp
    DB 083h,0FEh,0E0h ; 000024FB cmp esi, -0x20
    DB 077h,053h ; 000024FE ja 0x2553
    DB 03Bh,035h,0DCh,05Ch,000h,010h ; 00002500 cmp esi, dword ptr [0x10005cdc]
    DB 077h,03Ah ; 00002506 ja 0x2542
    DB 06Ah,009h ; 00002508 push 9
    DB 0E8h,051h,0FEh,0FFh,0FFh ; 0000250A call 0x2360
    DB 083h,0C4h,004h ; 0000250F add esp, 4
    DB 08Bh,0C6h ; 00002512 mov eax, esi
    DB 0C1h,0E8h,004h ; 00002514 shr eax, 4
    DB 050h ; 00002517 push eax
    DB 0E8h,033h,004h,000h,000h ; 00002518 call 0x2950
    DB 083h,0C4h,004h ; 0000251D add esp, 4
    DB 08Bh,0E8h ; 00002520 mov ebp, eax
    DB 06Ah,009h ; 00002522 push 9
    DB 0E8h,0A7h,0FEh,0FFh,0FFh ; 00002524 call 0x23d0
    DB 083h,0C4h,004h ; 00002529 add esp, 4
    DB 085h,0EDh ; 0000252C test ebp, ebp
    DB 074h,016h ; 0000252E je 0x2546
    DB 08Bh,0FDh ; 00002530 mov edi, ebp
    DB 033h,0C0h ; 00002532 xor eax, eax
    DB 08Bh,0CEh ; 00002534 mov ecx, esi
    DB 0C1h,0E9h,002h ; 00002536 shr ecx, 2
    DB 0F3h,0ABh ; 00002539 rep stosd dword ptr es:[edi], eax
    DB 08Bh,0CEh ; 0000253B mov ecx, esi
    DB 083h,0E1h,003h ; 0000253D and ecx, 3
    DB 0F3h,0AAh ; 00002540 rep stosb byte ptr es:[edi], al
    DB 085h,0EDh ; 00002542 test ebp, ebp
    DB 075h,02Eh ; 00002544 jne 0x2574
    DB 056h ; 00002546 push esi
    DB 0A1h,084h,073h,000h,010h ; 00002547 mov eax, dword ptr [0x10007384]
    DB 06Ah,008h ; 0000254C push 8
    DB 050h ; 0000254E push eax
    DB 0FFh,0D3h ; 0000254F call ebx
    DB 08Bh,0E8h ; 00002551 mov ebp, eax
    DB 085h,0EDh ; 00002553 test ebp, ebp
    DB 075h,01Dh ; 00002555 jne 0x2574
    DB 083h,03Dh,094h,05Fh,000h,010h,000h ; 00002557 cmp dword ptr [0x10005f94], 0
    DB 074h,014h ; 0000255E je 0x2574
    DB 056h ; 00002560 push esi
    DB 0E8h,04Ah,00Bh,000h,000h ; 00002561 call 0x30b0
    DB 083h,0C4h,004h ; 00002566 add esp, 4
    DB 085h,0C0h ; 00002569 test eax, eax
    DB 075h,08Ch ; 0000256B jne 0x24f9
    DB 033h,0C0h ; 0000256D xor eax, eax
    DB 05Dh ; 0000256F pop ebp
    DB 05Fh ; 00002570 pop edi
    DB 05Eh ; 00002571 pop esi
    DB 05Bh ; 00002572 pop ebx
    DB 0C3h ; 00002573 ret
    DB 08Bh,0C5h ; 00002574 mov eax, ebp
    DB 05Dh ; 00002576 pop ebp
    DB 05Fh ; 00002577 pop edi
    DB 05Eh ; 00002578 pop esi
    DB 05Bh ; 00002579 pop ebx
    DB 0C3h ; 0000257A ret
    DB 0CCh ; 0000257B int3
    DB 0CCh ; 0000257C int3
    DB 0CCh ; 0000257D int3
    DB 0CCh ; 0000257E int3
    DB 0CCh ; 0000257F int3
    DB 083h,0ECh,008h ; 00002580 sub esp, 8
    DB 056h ; 00002583 push esi
    DB 08Bh,074h,024h,010h ; 00002584 mov esi, dword ptr [esp + 0x10]
    DB 085h,0F6h ; 00002588 test esi, esi
    DB 074h,05Ch ; 0000258A je 0x25e8
    DB 06Ah,009h ; 0000258C push 9
    DB 0E8h,0CDh,0FDh,0FFh,0FFh ; 0000258E call 0x2360
    DB 08Dh,044h,024h,008h ; 00002593 lea eax, [esp + 8]
    DB 08Dh,04Ch,024h,00Ch ; 00002597 lea ecx, [esp + 0xc]
    DB 083h,0C4h,004h ; 0000259B add esp, 4
    DB 050h ; 0000259E push eax
    DB 051h ; 0000259F push ecx
    DB 056h ; 000025A0 push esi
    DB 0E8h,0FAh,002h,000h,000h ; 000025A1 call 0x28a0
    DB 083h,0C4h,00Ch ; 000025A6 add esp, 0xc
    DB 085h,0C0h ; 000025A9 test eax, eax
    DB 074h,022h ; 000025AB je 0x25cf
    DB 08Bh,04Ch,024h,008h ; 000025AD mov ecx, dword ptr [esp + 8]
    DB 050h ; 000025B1 push eax
    DB 08Bh,044h,024h,008h ; 000025B2 mov eax, dword ptr [esp + 8]
    DB 050h ; 000025B6 push eax
    DB 051h ; 000025B7 push ecx
    DB 0E8h,043h,003h,000h,000h ; 000025B8 call 0x2900
    DB 083h,0C4h,00Ch ; 000025BD add esp, 0xc
    DB 06Ah,009h ; 000025C0 push 9
    DB 0E8h,009h,0FEh,0FFh,0FFh ; 000025C2 call 0x23d0
    DB 083h,0C4h,004h ; 000025C7 add esp, 4
    DB 05Eh ; 000025CA pop esi
    DB 083h,0C4h,008h ; 000025CB add esp, 8
    DB 0C3h ; 000025CE ret
    DB 06Ah,009h ; 000025CF push 9
    DB 0E8h,0FAh,0FDh,0FFh,0FFh ; 000025D1 call 0x23d0
    DB 083h,0C4h,004h ; 000025D6 add esp, 4
    DB 0A1h,084h,073h,000h,010h ; 000025D9 mov eax, dword ptr [0x10007384]
    DB 056h ; 000025DE push esi
    DB 06Ah,000h ; 000025DF push 0
    DB 050h ; 000025E1 push eax
    DB 0FFh,015h,068h,081h,000h,010h ; 000025E2 call dword ptr [0x10008168]
    DB 05Eh ; 000025E8 pop esi
    DB 083h,0C4h,008h ; 000025E9 add esp, 8
    DB 0C3h ; 000025EC ret
    DB 0CCh ; 000025ED int3
    DB 0CCh ; 000025EE int3
    DB 0CCh ; 000025EF int3
    DB 083h,03Dh,0D0h,05Ch,000h,010h,000h ; 000025F0 cmp dword ptr [0x10005cd0], 0
    DB 053h ; 000025F7 push ebx
    DB 056h ; 000025F8 push esi
    DB 057h ; 000025F9 push edi
    DB 055h ; 000025FA push ebp
    DB 075h,06Ch ; 000025FB jne 0x2669
    DB 0BEh,0C0h,054h,000h,010h ; 000025FD mov esi, 0x100054c0
    DB 06Ah,004h ; 00002602 push 4
    DB 08Bh,03Dh,06Ch,081h,000h,010h ; 00002604 mov edi, dword ptr [0x1000816c]
    DB 068h,000h,020h,000h,000h ; 0000260A push 0x2000
    DB 068h,000h,000h,040h,000h ; 0000260F push 0x400000
    DB 06Ah,000h ; 00002614 push 0
    DB 0FFh,0D7h ; 00002616 call edi
    DB 08Bh,0D8h ; 00002618 mov ebx, eax
    DB 085h,0DBh ; 0000261A test ebx, ebx
    DB 00Fh,084h,020h,001h,000h,000h ; 0000261C je 0x2742
    DB 06Ah,004h ; 00002622 push 4
    DB 068h,000h,010h,000h,000h ; 00002624 push 0x1000
    DB 068h,000h,000h,001h,000h ; 00002629 push 0x10000
    DB 053h ; 0000262E push ebx
    DB 0FFh,0D7h ; 0000262F call edi
    DB 085h,0C0h ; 00002631 test eax, eax
    DB 00Fh,084h,0FBh,000h,000h,000h ; 00002633 je 0x2734
    DB 081h,0FEh,0C0h,054h,000h,010h ; 00002639 cmp esi, 0x100054c0
    DB 075h,04Ch ; 0000263F jne 0x268d
    DB 083h,03Dh,0C0h,054h,000h,010h,000h ; 00002641 cmp dword ptr [0x100054c0], 0
    DB 075h,00Ah ; 00002648 jne 0x2654
    DB 0C7h,005h,0C0h,054h,000h,010h,0C0h,054h,000h,010h ; 0000264A mov dword ptr [0x100054c0], 0x100054c0
    DB 083h,03Dh,0C4h,054h,000h,010h,000h ; 00002654 cmp dword ptr [0x100054c4], 0
    DB 075h,049h ; 0000265B jne 0x26a6
    DB 0C7h,005h,0C4h,054h,000h,010h,0C0h,054h,000h,010h ; 0000265D mov dword ptr [0x100054c4], 0x100054c0
    DB 0EBh,03Dh ; 00002667 jmp 0x26a6
    DB 068h,014h,008h,000h,000h ; 00002669 push 0x814
    DB 0A1h,084h,073h,000h,010h ; 0000266E mov eax, dword ptr [0x10007384]
    DB 06Ah,000h ; 00002673 push 0
    DB 050h ; 00002675 push eax
    DB 0FFh,015h,064h,081h,000h,010h ; 00002676 call dword ptr [0x10008164]
    DB 08Bh,0F0h ; 0000267C mov esi, eax
    DB 085h,0F6h ; 0000267E test esi, esi
    DB 00Fh,085h,07Ch,0FFh,0FFh,0FFh ; 00002680 jne 0x2602
    DB 033h,0C0h ; 00002686 xor eax, eax
    DB 05Dh ; 00002688 pop ebp
    DB 05Fh ; 00002689 pop edi
    DB 05Eh ; 0000268A pop esi
    DB 05Bh ; 0000268B pop ebx
    DB 0C3h ; 0000268C ret
    DB 0C7h,006h,0C0h,054h,000h,010h ; 0000268D mov dword ptr [esi], 0x100054c0
    DB 0A1h,0C4h,054h,000h,010h ; 00002693 mov eax, dword ptr [0x100054c4]
    DB 089h,046h,004h ; 00002698 mov dword ptr [esi + 4], eax
    DB 089h,035h,0C4h,054h,000h,010h ; 0000269B mov dword ptr [0x100054c4], esi
    DB 08Bh,046h,004h ; 000026A1 mov eax, dword ptr [esi + 4]
    DB 089h,030h ; 000026A4 mov dword ptr [eax], esi
    DB 033h,0EDh ; 000026A6 xor ebp, ebp
    DB 0B8h,0F0h,000h,000h,000h ; 000026A8 mov eax, 0xf0
    DB 0B9h,0FFh,000h,000h,000h ; 000026AD mov ecx, 0xff
    DB 0BAh,0F1h,000h,000h,000h ; 000026B2 mov edx, 0xf1
    DB 089h,09Eh,010h,008h,000h,000h ; 000026B7 mov dword ptr [esi + 0x810], ebx
    DB 089h,06Eh,008h ; 000026BD mov dword ptr [esi + 8], ebp
    DB 0C7h,046h,00Ch,010h,000h,000h,000h ; 000026C0 mov dword ptr [esi + 0xc], 0x10
    DB 08Dh,03Ch,02Eh ; 000026C7 lea edi, [esi + ebp]
    DB 083h,0FDh,010h ; 000026CA cmp ebp, 0x10
    DB 07Dh,005h ; 000026CD jge 0x26d4
    DB 088h,047h,010h ; 000026CF mov byte ptr [edi + 0x10], al
    DB 0EBh,003h ; 000026D2 jmp 0x26d7
    DB 088h,04Fh,010h ; 000026D4 mov byte ptr [edi + 0x10], cl
    DB 045h ; 000026D7 inc ebp
    DB 088h,097h,010h,004h,000h,000h ; 000026D8 mov byte ptr [edi + 0x410], dl
    DB 081h,0FDh,000h,004h,000h,000h ; 000026DE cmp ebp, 0x400
    DB 07Ch,0E1h ; 000026E4 jl 0x26c7
    DB 08Bh,0FBh ; 000026E6 mov edi, ebx
    DB 033h,0C0h ; 000026E8 xor eax, eax
    DB 0B9h,000h,040h,000h,000h ; 000026EA mov ecx, 0x4000
    DB 0F3h,0ABh ; 000026EF rep stosd dword ptr es:[edi], eax
    DB 08Bh,086h,010h,008h,000h,000h ; 000026F1 mov eax, dword ptr [esi + 0x810]
    DB 005h,000h,000h,001h,000h ; 000026F7 add eax, 0x10000
    DB 03Bh,0C3h ; 000026FC cmp eax, ebx
    DB 076h,02Dh ; 000026FE jbe 0x272d
    DB 0BAh,0F0h,000h,000h,000h ; 00002700 mov edx, 0xf0
    DB 0B9h,0FFh,000h,000h,000h ; 00002705 mov ecx, 0xff
    DB 08Dh,043h,008h ; 0000270A lea eax, [ebx + 8]
    DB 089h,003h ; 0000270D mov dword ptr [ebx], eax
    DB 089h,053h,004h ; 0000270F mov dword ptr [ebx + 4], edx
    DB 088h,08Bh,0F8h,000h,000h,000h ; 00002712 mov byte ptr [ebx + 0xf8], cl
    DB 081h,0C3h,000h,010h,000h,000h ; 00002718 add ebx, 0x1000
    DB 08Bh,086h,010h,008h,000h,000h ; 0000271E mov eax, dword ptr [esi + 0x810]
    DB 005h,000h,000h,001h,000h ; 00002724 add eax, 0x10000
    DB 03Bh,0C3h ; 00002729 cmp eax, ebx
    DB 077h,0DDh ; 0000272B ja 0x270a
    DB 08Bh,0C6h ; 0000272D mov eax, esi
    DB 05Dh ; 0000272F pop ebp
    DB 05Fh ; 00002730 pop edi
    DB 05Eh ; 00002731 pop esi
    DB 05Bh ; 00002732 pop ebx
    DB 0C3h ; 00002733 ret
    DB 068h,000h,080h,000h,000h ; 00002734 push 0x8000
    DB 06Ah,000h ; 00002739 push 0
    DB 053h ; 0000273B push ebx
    DB 0FFh,015h,018h,081h,000h,010h ; 0000273C call dword ptr [0x10008118]
    DB 081h,0FEh,0C0h,054h,000h,010h ; 00002742 cmp esi, 0x100054c0
    DB 074h,00Fh ; 00002748 je 0x2759
    DB 056h ; 0000274A push esi
    DB 0A1h,084h,073h,000h,010h ; 0000274B mov eax, dword ptr [0x10007384]
    DB 06Ah,000h ; 00002750 push 0
    DB 050h ; 00002752 push eax
    DB 0FFh,015h,068h,081h,000h,010h ; 00002753 call dword ptr [0x10008168]
    DB 033h,0C0h ; 00002759 xor eax, eax
    DB 05Dh ; 0000275B pop ebp
    DB 05Fh ; 0000275C pop edi
    DB 05Eh ; 0000275D pop esi
    DB 05Bh ; 0000275E pop ebx
    DB 0C3h ; 0000275F ret
    DB 056h ; 00002760 push esi
    DB 068h,000h,080h,000h,000h ; 00002761 push 0x8000
    DB 08Bh,074h,024h,00Ch ; 00002766 mov esi, dword ptr [esp + 0xc]
    DB 06Ah,000h ; 0000276A push 0
    DB 08Bh,086h,010h,008h,000h,000h ; 0000276C mov eax, dword ptr [esi + 0x810]
    DB 050h ; 00002772 push eax
    DB 0FFh,015h,018h,081h,000h,010h ; 00002773 call dword ptr [0x10008118]
    DB 039h,035h,0D4h,05Ch,000h,010h ; 00002779 cmp dword ptr [0x10005cd4], esi
    DB 075h,008h ; 0000277F jne 0x2789
    DB 08Bh,046h,004h ; 00002781 mov eax, dword ptr [esi + 4]
    DB 0A3h,0D4h,05Ch,000h,010h ; 00002784 mov dword ptr [0x10005cd4], eax
    DB 081h,0FEh,0C0h,054h,000h,010h ; 00002789 cmp esi, 0x100054c0
    DB 074h,021h ; 0000278F je 0x27b2
    DB 08Bh,006h ; 00002791 mov eax, dword ptr [esi]
    DB 08Bh,04Eh,004h ; 00002793 mov ecx, dword ptr [esi + 4]
    DB 056h ; 00002796 push esi
    DB 06Ah,000h ; 00002797 push 0
    DB 089h,001h ; 00002799 mov dword ptr [ecx], eax
    DB 08Bh,006h ; 0000279B mov eax, dword ptr [esi]
    DB 08Bh,056h,004h ; 0000279D mov edx, dword ptr [esi + 4]
    DB 089h,050h,004h ; 000027A0 mov dword ptr [eax + 4], edx
    DB 08Bh,00Dh,084h,073h,000h,010h ; 000027A3 mov ecx, dword ptr [0x10007384]
    DB 051h ; 000027A9 push ecx
    DB 0FFh,015h,068h,081h,000h,010h ; 000027AA call dword ptr [0x10008168]
    DB 05Eh ; 000027B0 pop esi
    DB 0C3h ; 000027B1 ret
    DB 0C7h,005h,0D0h,05Ch,000h,010h,000h,000h,000h,000h ; 000027B2 mov dword ptr [0x10005cd0], 0
    DB 05Eh ; 000027BC pop esi
    DB 0C3h ; 000027BD ret
    DB 0CCh ; 000027BE int3
    DB 0CCh ; 000027BF int3
    DB 083h,0ECh,004h ; 000027C0 sub esp, 4
    DB 053h ; 000027C3 push ebx
    DB 056h ; 000027C4 push esi
    DB 057h ; 000027C5 push edi
    DB 08Bh,035h,0C4h,054h,000h,010h ; 000027C6 mov esi, dword ptr [0x100054c4]
    DB 055h ; 000027CC push ebp
    DB 083h,0BEh,010h,008h,000h,000h,000h ; 000027CD cmp dword ptr [esi + 0x810], 0
    DB 00Fh,084h,0A2h,000h,000h,000h ; 000027D4 je 0x287c
    DB 0BDh,0FFh,003h,000h,000h ; 000027DA mov ebp, 0x3ff
    DB 08Dh,09Eh,00Fh,004h,000h,000h ; 000027DF lea ebx, [esi + 0x40f]
    DB 0C7h,044h,024h,010h,000h,000h,000h,000h ; 000027E5 mov dword ptr [esp + 0x10], 0
    DB 0BFh,000h,0F0h,03Fh,000h ; 000027ED mov edi, 0x3ff000
    DB 080h,03Bh,0F0h ; 000027F2 cmp byte ptr [ebx], 0xf0
    DB 075h,03Fh ; 000027F5 jne 0x2836
    DB 068h,000h,040h,000h,000h ; 000027F7 push 0x4000
    DB 08Bh,086h,010h,008h,000h,000h ; 000027FC mov eax, dword ptr [esi + 0x810]
    DB 068h,000h,010h,000h,000h ; 00002802 push 0x1000
    DB 003h,0C7h ; 00002807 add eax, edi
    DB 050h ; 00002809 push eax
    DB 0FFh,015h,018h,081h,000h,010h ; 0000280A call dword ptr [0x10008118]
    DB 085h,0C0h ; 00002810 test eax, eax
    DB 074h,022h ; 00002812 je 0x2836
    DB 0C6h,003h,0FFh ; 00002814 mov byte ptr [ebx], 0xff
    DB 0FFh,00Dh,0D8h,05Ch,000h,010h ; 00002817 dec dword ptr [0x10005cd8]
    DB 08Bh,046h,00Ch ; 0000281D mov eax, dword ptr [esi + 0xc]
    DB 083h,0F8h,0FFh ; 00002820 cmp eax, -1
    DB 074h,004h ; 00002823 je 0x2829
    DB 03Bh,0E8h ; 00002825 cmp ebp, eax
    DB 07Dh,003h ; 00002827 jge 0x282c
    DB 089h,06Eh,00Ch ; 00002829 mov dword ptr [esi + 0xc], ebp
    DB 0FFh,044h,024h,010h ; 0000282C inc dword ptr [esp + 0x10]
    DB 0FFh,04Ch,024h,018h ; 00002830 dec dword ptr [esp + 0x18]
    DB 074h,00Ch ; 00002834 je 0x2842
    DB 081h,0EFh,000h,010h,000h,000h ; 00002836 sub edi, 0x1000
    DB 04Dh ; 0000283C dec ebp
    DB 04Bh ; 0000283D dec ebx
    DB 085h,0FFh ; 0000283E test edi, edi
    DB 07Dh,0B0h ; 00002840 jge 0x27f2
    DB 083h,07Ch,024h,010h,000h ; 00002842 cmp dword ptr [esp + 0x10], 0
    DB 08Bh,0C6h ; 00002847 mov eax, esi
    DB 08Bh,076h,004h ; 00002849 mov esi, dword ptr [esi + 4]
    DB 074h,02Eh ; 0000284C je 0x287c
    DB 080h,078h,010h,0FFh ; 0000284E cmp byte ptr [eax + 0x10], 0xff
    DB 075h,028h ; 00002852 jne 0x287c
    DB 0BAh,001h,000h,000h,000h ; 00002854 mov edx, 1
    DB 08Dh,048h,011h ; 00002859 lea ecx, [eax + 0x11]
    DB 080h,039h,0FFh ; 0000285C cmp byte ptr [ecx], 0xff
    DB 075h,00Ah ; 0000285F jne 0x286b
    DB 042h ; 00002861 inc edx
    DB 041h ; 00002862 inc ecx
    DB 081h,0FAh,000h,004h,000h,000h ; 00002863 cmp edx, 0x400
    DB 07Ch,0F1h ; 00002869 jl 0x285c
    DB 081h,0FAh,000h,004h,000h,000h ; 0000286B cmp edx, 0x400
    DB 075h,009h ; 00002871 jne 0x287c
    DB 050h ; 00002873 push eax
    DB 0E8h,0E7h,0FEh,0FFh,0FFh ; 00002874 call 0x2760
    DB 083h,0C4h,004h ; 00002879 add esp, 4
    DB 03Bh,035h,0C4h,054h,000h,010h ; 0000287C cmp esi, dword ptr [0x100054c4]
    DB 074h,00Bh ; 00002882 je 0x288f
    DB 083h,07Ch,024h,018h,000h ; 00002884 cmp dword ptr [esp + 0x18], 0
    DB 00Fh,08Fh,03Eh,0FFh,0FFh,0FFh ; 00002889 jg 0x27cd
    DB 05Dh ; 0000288F pop ebp
    DB 05Fh ; 00002890 pop edi
    DB 05Eh ; 00002891 pop esi
    DB 05Bh ; 00002892 pop ebx
    DB 083h,0C4h,004h ; 00002893 add esp, 4
    DB 0C3h ; 00002896 ret
    DB 0CCh ; 00002897 int3
    DB 0CCh ; 00002898 int3
    DB 0CCh ; 00002899 int3
    DB 0CCh ; 0000289A int3
    DB 0CCh ; 0000289B int3
    DB 0CCh ; 0000289C int3
    DB 0CCh ; 0000289D int3
    DB 0CCh ; 0000289E int3
    DB 0CCh ; 0000289F int3
    DB 0B9h,0C0h,054h,000h,010h ; 000028A0 mov ecx, 0x100054c0
    DB 08Bh,054h,024h,004h ; 000028A5 mov edx, dword ptr [esp + 4]
    DB 08Bh,081h,010h,008h,000h,000h ; 000028A9 mov eax, dword ptr [ecx + 0x810]
    DB 085h,0C0h ; 000028AF test eax, eax
    DB 074h,00Dh ; 000028B1 je 0x28c0
    DB 03Bh,0D0h ; 000028B3 cmp edx, eax
    DB 076h,009h ; 000028B5 jbe 0x28c0
    DB 005h,000h,000h,040h,000h ; 000028B7 add eax, 0x400000
    DB 03Bh,0C2h ; 000028BC cmp eax, edx
    DB 077h,00Dh ; 000028BE ja 0x28cd
    DB 08Bh,009h ; 000028C0 mov ecx, dword ptr [ecx]
    DB 081h,0F9h,0C0h,054h,000h,010h ; 000028C2 cmp ecx, 0x100054c0
    DB 075h,0DFh ; 000028C8 jne 0x28a9
    DB 033h,0C0h ; 000028CA xor eax, eax
    DB 0C3h ; 000028CC ret
    DB 08Bh,044h,024h,008h ; 000028CD mov eax, dword ptr [esp + 8]
    DB 089h,008h ; 000028D1 mov dword ptr [eax], ecx
    DB 08Bh,0CAh ; 000028D3 mov ecx, edx
    DB 081h,0E1h,000h,0F0h,0FFh,0FFh ; 000028D5 and ecx, 0xfffff000
    DB 08Bh,044h,024h,00Ch ; 000028DB mov eax, dword ptr [esp + 0xc]
    DB 02Bh,0D1h ; 000028DF sub edx, ecx
    DB 089h,008h ; 000028E1 mov dword ptr [eax], ecx
    DB 081h,0EAh,000h,001h,000h,000h ; 000028E3 sub edx, 0x100
    DB 0C1h,0FAh,004h ; 000028E9 sar edx, 4
    DB 08Dh,044h,00Ah,008h ; 000028EC lea eax, [edx + ecx + 8]
    DB 0C3h ; 000028F0 ret
    DB 0CCh ; 000028F1 int3
    DB 0CCh ; 000028F2 int3
    DB 0CCh ; 000028F3 int3
    DB 0CCh ; 000028F4 int3
    DB 0CCh ; 000028F5 int3
    DB 0CCh ; 000028F6 int3
    DB 0CCh ; 000028F7 int3
    DB 0CCh ; 000028F8 int3
    DB 0CCh ; 000028F9 int3
    DB 0CCh ; 000028FA int3
    DB 0CCh ; 000028FB int3
    DB 0CCh ; 000028FC int3
    DB 0CCh ; 000028FD int3
    DB 0CCh ; 000028FE int3
    DB 0CCh ; 000028FF int3
    DB 08Bh,04Ch,024h,008h ; 00002900 mov ecx, dword ptr [esp + 8]
    DB 08Bh,044h,024h,004h ; 00002904 mov eax, dword ptr [esp + 4]
    DB 02Bh,088h,010h,008h,000h,000h ; 00002908 sub ecx, dword ptr [eax + 0x810]
    DB 0C1h,0F9h,00Ch ; 0000290E sar ecx, 0xc
    DB 003h,0C1h ; 00002911 add eax, ecx
    DB 08Bh,04Ch,024h,00Ch ; 00002913 mov ecx, dword ptr [esp + 0xc]
    DB 08Ah,011h ; 00002917 mov dl, byte ptr [ecx]
    DB 000h,050h,010h ; 00002919 add byte ptr [eax + 0x10], dl
    DB 0C6h,001h,000h ; 0000291C mov byte ptr [ecx], 0
    DB 0C6h,080h,010h,004h,000h,000h,0F1h ; 0000291F mov byte ptr [eax + 0x410], 0xf1
    DB 080h,078h,010h,0F0h ; 00002926 cmp byte ptr [eax + 0x10], 0xf0
    DB 075h,019h ; 0000292A jne 0x2945
    DB 0FFh,005h,0D8h,05Ch,000h,010h ; 0000292C inc dword ptr [0x10005cd8]
    DB 083h,03Dh,0D8h,05Ch,000h,010h,020h ; 00002932 cmp dword ptr [0x10005cd8], 0x20
    DB 075h,00Ah ; 00002939 jne 0x2945
    DB 06Ah,010h ; 0000293B push 0x10
    DB 0E8h,07Eh,0FEh,0FFh,0FFh ; 0000293D call 0x27c0
    DB 083h,0C4h,004h ; 00002942 add esp, 4
    DB 0C3h ; 00002945 ret
    DB 0CCh ; 00002946 int3
    DB 0CCh ; 00002947 int3
    DB 0CCh ; 00002948 int3
    DB 0CCh ; 00002949 int3
    DB 0CCh ; 0000294A int3
    DB 0CCh ; 0000294B int3
    DB 0CCh ; 0000294C int3
    DB 0CCh ; 0000294D int3
    DB 0CCh ; 0000294E int3
    DB 0CCh ; 0000294F int3
    DB 053h ; 00002950 push ebx
    DB 056h ; 00002951 push esi
    DB 057h ; 00002952 push edi
    DB 08Bh,035h,0D4h,05Ch,000h,010h ; 00002953 mov esi, dword ptr [0x10005cd4]
    DB 08Bh,05Ch,024h,010h ; 00002959 mov ebx, dword ptr [esp + 0x10]
    DB 055h ; 0000295D push ebp
    DB 083h,0BEh,010h,008h,000h,000h,000h ; 0000295E cmp dword ptr [esi + 0x810], 0
    DB 00Fh,084h,0B4h,000h,000h,000h ; 00002965 je 0x2a1f
    DB 08Bh,07Eh,008h ; 0000296B mov edi, dword ptr [esi + 8]
    DB 081h,0FFh,000h,004h,000h,000h ; 0000296E cmp edi, 0x400
    DB 07Dh,054h ; 00002974 jge 0x29ca
    DB 08Bh,0EFh ; 00002976 mov ebp, edi
    DB 0C1h,0E5h,00Ch ; 00002978 shl ebp, 0xc
    DB 08Ah,04Ch,037h,010h ; 0000297B mov cl, byte ptr [edi + esi + 0x10]
    DB 033h,0C0h ; 0000297F xor eax, eax
    DB 08Ah,0C1h ; 00002981 mov al, cl
    DB 03Bh,0D8h ; 00002983 cmp ebx, eax
    DB 077h,034h ; 00002985 ja 0x29bb
    DB 080h,0F9h,0FFh ; 00002987 cmp cl, 0xff
    DB 074h,02Fh ; 0000298A je 0x29bb
    DB 033h,0C9h ; 0000298C xor ecx, ecx
    DB 08Ah,08Ch,037h,010h,004h,000h,000h ; 0000298E mov cl, byte ptr [edi + esi + 0x410]
    DB 03Bh,0CBh ; 00002995 cmp ecx, ebx
    DB 076h,022h ; 00002997 jbe 0x29bb
    DB 053h ; 00002999 push ebx
    DB 050h ; 0000299A push eax
    DB 08Bh,086h,010h,008h,000h,000h ; 0000299B mov eax, dword ptr [esi + 0x810]
    DB 003h,0C5h ; 000029A1 add eax, ebp
    DB 050h ; 000029A3 push eax
    DB 0E8h,027h,002h,000h,000h ; 000029A4 call 0x2bd0
    DB 083h,0C4h,00Ch ; 000029A9 add esp, 0xc
    DB 085h,0C0h ; 000029AC test eax, eax
    DB 00Fh,085h,0DCh,000h,000h,000h ; 000029AE jne 0x2a90
    DB 088h,09Ch,037h,010h,004h,000h,000h ; 000029B4 mov byte ptr [edi + esi + 0x410], bl
    DB 081h,0C5h,000h,010h,000h,000h ; 000029BB add ebp, 0x1000
    DB 047h ; 000029C1 inc edi
    DB 081h,0FDh,000h,000h,040h,000h ; 000029C2 cmp ebp, 0x400000
    DB 07Ch,0B1h ; 000029C8 jl 0x297b
    DB 033h,0EDh ; 000029CA xor ebp, ebp
    DB 033h,0FFh ; 000029CC xor edi, edi
    DB 039h,06Eh,008h ; 000029CE cmp dword ptr [esi + 8], ebp
    DB 07Eh,04Ch ; 000029D1 jle 0x2a1f
    DB 08Ah,04Ch,037h,010h ; 000029D3 mov cl, byte ptr [edi + esi + 0x10]
    DB 033h,0C0h ; 000029D7 xor eax, eax
    DB 08Ah,0C1h ; 000029D9 mov al, cl
    DB 03Bh,0D8h ; 000029DB cmp ebx, eax
    DB 077h,034h ; 000029DD ja 0x2a13
    DB 080h,0F9h,0FFh ; 000029DF cmp cl, 0xff
    DB 074h,02Fh ; 000029E2 je 0x2a13
    DB 033h,0C9h ; 000029E4 xor ecx, ecx
    DB 08Ah,08Ch,037h,010h,004h,000h,000h ; 000029E6 mov cl, byte ptr [edi + esi + 0x410]
    DB 03Bh,0CBh ; 000029ED cmp ecx, ebx
    DB 076h,022h ; 000029EF jbe 0x2a13
    DB 053h ; 000029F1 push ebx
    DB 050h ; 000029F2 push eax
    DB 08Bh,086h,010h,008h,000h,000h ; 000029F3 mov eax, dword ptr [esi + 0x810]
    DB 003h,0C5h ; 000029F9 add eax, ebp
    DB 050h ; 000029FB push eax
    DB 0E8h,0CFh,001h,000h,000h ; 000029FC call 0x2bd0
    DB 083h,0C4h,00Ch ; 00002A01 add esp, 0xc
    DB 085h,0C0h ; 00002A04 test eax, eax
    DB 00Fh,085h,096h,000h,000h,000h ; 00002A06 jne 0x2aa2
    DB 088h,09Ch,037h,010h,004h,000h,000h ; 00002A0C mov byte ptr [edi + esi + 0x410], bl
    DB 081h,0C5h,000h,010h,000h,000h ; 00002A13 add ebp, 0x1000
    DB 047h ; 00002A19 inc edi
    DB 039h,07Eh,008h ; 00002A1A cmp dword ptr [esi + 8], edi
    DB 07Fh,0B4h ; 00002A1D jg 0x29d3
    DB 08Bh,036h ; 00002A1F mov esi, dword ptr [esi]
    DB 03Bh,035h,0D4h,05Ch,000h,010h ; 00002A21 cmp esi, dword ptr [0x10005cd4]
    DB 00Fh,085h,031h,0FFh,0FFh,0FFh ; 00002A27 jne 0x295e
    DB 0BEh,0C0h,054h,000h,010h ; 00002A2D mov esi, 0x100054c0
    DB 033h,0C0h ; 00002A32 xor eax, eax
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 00002A34 mov ecx, 0xffffffff
    DB 039h,086h,010h,008h,000h,000h ; 00002A39 cmp dword ptr [esi + 0x810], eax
    DB 074h,005h ; 00002A3F je 0x2a46
    DB 039h,04Eh,00Ch ; 00002A41 cmp dword ptr [esi + 0xc], ecx
    DB 075h,06Eh ; 00002A44 jne 0x2ab4
    DB 08Bh,036h ; 00002A46 mov esi, dword ptr [esi]
    DB 081h,0FEh,0C0h,054h,000h,010h ; 00002A48 cmp esi, 0x100054c0
    DB 075h,0E9h ; 00002A4E jne 0x2a39
    DB 0E8h,09Bh,0FBh,0FFh,0FFh ; 00002A50 call 0x25f0
    DB 085h,0C0h ; 00002A55 test eax, eax
    DB 00Fh,084h,066h,001h,000h,000h ; 00002A57 je 0x2bc3
    DB 08Bh,090h,010h,008h,000h,000h ; 00002A5D mov edx, dword ptr [eax + 0x810]
    DB 08Dh,00Ch,013h ; 00002A63 lea ecx, [ebx + edx]
    DB 088h,05Ah,008h ; 00002A66 mov byte ptr [edx + 8], bl
    DB 083h,0C1h,008h ; 00002A69 add ecx, 8
    DB 0A3h,0D4h,05Ch,000h,010h ; 00002A6C mov dword ptr [0x10005cd4], eax
    DB 089h,00Ah ; 00002A71 mov dword ptr [edx], ecx
    DB 0B9h,0F0h,000h,000h,000h ; 00002A73 mov ecx, 0xf0
    DB 02Bh,0CBh ; 00002A78 sub ecx, ebx
    DB 05Dh ; 00002A7A pop ebp
    DB 05Fh ; 00002A7B pop edi
    DB 089h,04Ah,004h ; 00002A7C mov dword ptr [edx + 4], ecx
    DB 05Eh ; 00002A7F pop esi
    DB 028h,058h,010h ; 00002A80 sub byte ptr [eax + 0x10], bl
    DB 08Bh,080h,010h,008h,000h,000h ; 00002A83 mov eax, dword ptr [eax + 0x810]
    DB 05Bh ; 00002A89 pop ebx
    DB 005h,000h,001h,000h,000h ; 00002A8A add eax, 0x100
    DB 0C3h ; 00002A8F ret
    DB 05Dh ; 00002A90 pop ebp
    DB 089h,035h,0D4h,05Ch,000h,010h ; 00002A91 mov dword ptr [0x10005cd4], esi
    DB 028h,05Ch,037h,010h ; 00002A97 sub byte ptr [edi + esi + 0x10], bl
    DB 089h,07Eh,008h ; 00002A9B mov dword ptr [esi + 8], edi
    DB 05Fh ; 00002A9E pop edi
    DB 05Eh ; 00002A9F pop esi
    DB 05Bh ; 00002AA0 pop ebx
    DB 0C3h ; 00002AA1 ret
    DB 05Dh ; 00002AA2 pop ebp
    DB 089h,035h,0D4h,05Ch,000h,010h ; 00002AA3 mov dword ptr [0x10005cd4], esi
    DB 028h,05Ch,037h,010h ; 00002AA9 sub byte ptr [edi + esi + 0x10], bl
    DB 089h,07Eh,008h ; 00002AAD mov dword ptr [esi + 8], edi
    DB 05Fh ; 00002AB0 pop edi
    DB 05Eh ; 00002AB1 pop esi
    DB 05Bh ; 00002AB2 pop ebx
    DB 0C3h ; 00002AB3 ret
    DB 08Bh,056h,00Ch ; 00002AB4 mov edx, dword ptr [esi + 0xc]
    DB 08Bh,0FAh ; 00002AB7 mov edi, edx
    DB 08Dh,04Ah,010h ; 00002AB9 lea ecx, [edx + 0x10]
    DB 081h,0F9h,000h,004h,000h,000h ; 00002ABC cmp ecx, 0x400
    DB 07Ch,005h ; 00002AC2 jl 0x2ac9
    DB 0B9h,000h,004h,000h,000h ; 00002AC4 mov ecx, 0x400
    DB 047h ; 00002AC9 inc edi
    DB 03Bh,0CFh ; 00002ACA cmp ecx, edi
    DB 07Eh,010h ; 00002ACC jle 0x2ade
    DB 0B8h,0FFh,000h,000h,000h ; 00002ACE mov eax, 0xff
    DB 038h,044h,037h,010h ; 00002AD3 cmp byte ptr [edi + esi + 0x10], al
    DB 075h,005h ; 00002AD7 jne 0x2ade
    DB 047h ; 00002AD9 inc edi
    DB 03Bh,0CFh ; 00002ADA cmp ecx, edi
    DB 07Fh,0F5h ; 00002ADC jg 0x2ad3
    DB 08Bh,0EAh ; 00002ADE mov ebp, edx
    DB 06Ah,004h ; 00002AE0 push 4
    DB 0C1h,0E5h,00Ch ; 00002AE2 shl ebp, 0xc
    DB 068h,000h,010h,000h,000h ; 00002AE5 push 0x1000
    DB 08Bh,0C7h ; 00002AEA mov eax, edi
    DB 02Bh,0C2h ; 00002AEC sub eax, edx
    DB 0C1h,0E0h,00Ch ; 00002AEE shl eax, 0xc
    DB 050h ; 00002AF1 push eax
    DB 08Bh,086h,010h,008h,000h,000h ; 00002AF2 mov eax, dword ptr [esi + 0x810]
    DB 003h,0C5h ; 00002AF8 add eax, ebp
    DB 050h ; 00002AFA push eax
    DB 0FFh,015h,06Ch,081h,000h,010h ; 00002AFB call dword ptr [0x1000816c]
    DB 003h,0AEh,010h,008h,000h,000h ; 00002B01 add ebp, dword ptr [esi + 0x810]
    DB 03Bh,0C5h ; 00002B07 cmp eax, ebp
    DB 00Fh,085h,0ADh,000h,000h,000h ; 00002B09 jne 0x2bbc
    DB 08Bh,06Eh,00Ch ; 00002B0F mov ebp, dword ptr [esi + 0xc]
    DB 08Bh,0D5h ; 00002B12 mov edx, ebp
    DB 0C1h,0E2h,00Ch ; 00002B14 shl edx, 0xc
    DB 003h,096h,010h,008h,000h,000h ; 00002B17 add edx, dword ptr [esi + 0x810]
    DB 03Bh,0EFh ; 00002B1D cmp ebp, edi
    DB 07Dh,030h ; 00002B1F jge 0x2b51
    DB 0B8h,0F0h,000h,000h,000h ; 00002B21 mov eax, 0xf0
    DB 08Dh,04Ah,008h ; 00002B26 lea ecx, [edx + 8]
    DB 045h ; 00002B29 inc ebp
    DB 089h,00Ah ; 00002B2A mov dword ptr [edx], ecx
    DB 081h,0C2h,000h,010h,000h,000h ; 00002B2C add edx, 0x1000
    DB 08Dh,04Ch,035h,0FFh ; 00002B32 lea ecx, [ebp + esi - 1]
    DB 03Bh,0EFh ; 00002B36 cmp ebp, edi
    DB 089h,082h,004h,0F0h,0FFh,0FFh ; 00002B38 mov dword ptr [edx - 0xffc], eax
    DB 0C6h,082h,0F8h,0F0h,0FFh,0FFh,0FFh ; 00002B3E mov byte ptr [edx - 0xf08], 0xff
    DB 088h,041h,010h ; 00002B45 mov byte ptr [ecx + 0x10], al
    DB 0C6h,081h,010h,004h,000h,000h,0F1h ; 00002B48 mov byte ptr [ecx + 0x410], 0xf1
    DB 07Ch,0D5h ; 00002B4F jl 0x2b26
    DB 089h,035h,0D4h,05Ch,000h,010h ; 00002B51 mov dword ptr [0x10005cd4], esi
    DB 081h,0FFh,000h,004h,000h,000h ; 00002B57 cmp edi, 0x400
    DB 07Dh,014h ; 00002B5D jge 0x2b73
    DB 0B8h,0FFh,000h,000h,000h ; 00002B5F mov eax, 0xff
    DB 038h,044h,037h,010h ; 00002B64 cmp byte ptr [edi + esi + 0x10], al
    DB 074h,009h ; 00002B68 je 0x2b73
    DB 047h ; 00002B6A inc edi
    DB 081h,0FFh,000h,004h,000h,000h ; 00002B6B cmp edi, 0x400
    DB 07Ch,0F1h ; 00002B71 jl 0x2b64
    DB 08Bh,04Eh,00Ch ; 00002B73 mov ecx, dword ptr [esi + 0xc]
    DB 081h,0FFh,000h,004h,000h,000h ; 00002B76 cmp edi, 0x400
    DB 0C7h,046h,00Ch,0FFh,0FFh,0FFh,0FFh ; 00002B7C mov dword ptr [esi + 0xc], 0xffffffff
    DB 07Dh,003h ; 00002B83 jge 0x2b88
    DB 089h,07Eh,00Ch ; 00002B85 mov dword ptr [esi + 0xc], edi
    DB 08Bh,0D1h ; 00002B88 mov edx, ecx
    DB 08Bh,086h,010h,008h,000h,000h ; 00002B8A mov eax, dword ptr [esi + 0x810]
    DB 0C1h,0E2h,00Ch ; 00002B90 shl edx, 0xc
    DB 003h,0C2h ; 00002B93 add eax, edx
    DB 088h,058h,008h ; 00002B95 mov byte ptr [eax + 8], bl
    DB 089h,04Eh,008h ; 00002B98 mov dword ptr [esi + 8], ecx
    DB 028h,05Ch,031h,010h ; 00002B9B sub byte ptr [ecx + esi + 0x10], bl
    DB 08Dh,00Ch,003h ; 00002B9F lea ecx, [ebx + eax]
    DB 083h,0C1h,008h ; 00002BA2 add ecx, 8
    DB 05Dh ; 00002BA5 pop ebp
    DB 05Fh ; 00002BA6 pop edi
    DB 089h,008h ; 00002BA7 mov dword ptr [eax], ecx
    DB 029h,058h,004h ; 00002BA9 sub dword ptr [eax + 4], ebx
    DB 08Bh,086h,010h,008h,000h,000h ; 00002BAC mov eax, dword ptr [esi + 0x810]
    DB 05Eh ; 00002BB2 pop esi
    DB 05Bh ; 00002BB3 pop ebx
    DB 08Dh,084h,010h,000h,001h,000h,000h ; 00002BB4 lea eax, [eax + edx + 0x100]
    DB 0C3h ; 00002BBB ret
    DB 033h,0C0h ; 00002BBC xor eax, eax
    DB 05Dh ; 00002BBE pop ebp
    DB 05Fh ; 00002BBF pop edi
    DB 05Eh ; 00002BC0 pop esi
    DB 05Bh ; 00002BC1 pop ebx
    DB 0C3h ; 00002BC2 ret
    DB 033h,0C0h ; 00002BC3 xor eax, eax
    DB 05Dh ; 00002BC5 pop ebp
    DB 05Fh ; 00002BC6 pop edi
    DB 05Eh ; 00002BC7 pop esi
    DB 05Bh ; 00002BC8 pop ebx
    DB 0C3h ; 00002BC9 ret
    DB 0CCh ; 00002BCA int3
    DB 0CCh ; 00002BCB int3
    DB 0CCh ; 00002BCC int3
    DB 0CCh ; 00002BCD int3
    DB 0CCh ; 00002BCE int3
    DB 0CCh ; 00002BCF int3
    DB 08Bh,044h,024h,004h ; 00002BD0 mov eax, dword ptr [esp + 4]
    DB 053h ; 00002BD4 push ebx
    DB 08Bh,054h,024h,010h ; 00002BD5 mov edx, dword ptr [esp + 0x10]
    DB 056h ; 00002BD9 push esi
    DB 057h ; 00002BDA push edi
    DB 08Bh,048h,004h ; 00002BDB mov ecx, dword ptr [eax + 4]
    DB 055h ; 00002BDE push ebp
    DB 08Bh,038h ; 00002BDF mov edi, dword ptr [eax]
    DB 08Bh,0EFh ; 00002BE1 mov ebp, edi
    DB 03Bh,0CAh ; 00002BE3 cmp ecx, edx
    DB 072h,033h ; 00002BE5 jb 0x2c1a
    DB 08Dh,088h,0F8h,000h,000h,000h ; 00002BE7 lea ecx, [eax + 0xf8]
    DB 08Dh,034h,03Ah ; 00002BED lea esi, [edx + edi]
    DB 088h,017h ; 00002BF0 mov byte ptr [edi], dl
    DB 03Bh,0F1h ; 00002BF2 cmp esi, ecx
    DB 073h,007h ; 00002BF4 jae 0x2bfd
    DB 001h,010h ; 00002BF6 add dword ptr [eax], edx
    DB 029h,050h,004h ; 00002BF8 sub dword ptr [eax + 4], edx
    DB 0EBh,00Ch ; 00002BFB jmp 0x2c09
    DB 0C7h,040h,004h,000h,000h,000h,000h ; 00002BFD mov dword ptr [eax + 4], 0
    DB 08Dh,048h,008h ; 00002C04 lea ecx, [eax + 8]
    DB 089h,008h ; 00002C07 mov dword ptr [eax], ecx
    DB 02Bh,0F8h ; 00002C09 sub edi, eax
    DB 05Dh ; 00002C0B pop ebp
    DB 0C1h,0E7h,004h ; 00002C0C shl edi, 4
    DB 08Dh,084h,007h,080h,000h,000h,000h ; 00002C0F lea eax, [edi + eax + 0x80]
    DB 05Fh ; 00002C16 pop edi
    DB 05Eh ; 00002C17 pop esi
    DB 05Bh ; 00002C18 pop ebx
    DB 0C3h ; 00002C19 ret
    DB 003h,0CFh ; 00002C1A add ecx, edi
    DB 080h,039h,000h ; 00002C1C cmp byte ptr [ecx], 0
    DB 074h,002h ; 00002C1F je 0x2c23
    DB 08Bh,0E9h ; 00002C21 mov ebp, ecx
    DB 08Dh,034h,02Ah ; 00002C23 lea esi, [edx + ebp]
    DB 08Dh,088h,0F8h,000h,000h,000h ; 00002C26 lea ecx, [eax + 0xf8]
    DB 03Bh,0F1h ; 00002C2C cmp esi, ecx
    DB 08Bh,074h,024h,018h ; 00002C2E mov esi, dword ptr [esp + 0x18]
    DB 00Fh,083h,086h,000h,000h,000h ; 00002C32 jae 0x2cbe
    DB 08Ah,04Dh,000h ; 00002C38 mov cl, byte ptr [ebp]
    DB 084h,0C9h ; 00002C3B test cl, cl
    DB 075h,02Dh ; 00002C3D jne 0x2c6c
    DB 08Dh,04Dh,001h ; 00002C3F lea ecx, [ebp + 1]
    DB 0BBh,001h,000h,000h,000h ; 00002C42 mov ebx, 1
    DB 080h,039h,000h ; 00002C47 cmp byte ptr [ecx], 0
    DB 075h,007h ; 00002C4A jne 0x2c53
    DB 041h ; 00002C4C inc ecx
    DB 043h ; 00002C4D inc ebx
    DB 080h,039h,000h ; 00002C4E cmp byte ptr [ecx], 0
    DB 074h,0F9h ; 00002C51 je 0x2c4c
    DB 03Bh,0DAh ; 00002C53 cmp ebx, edx
    DB 073h,031h ; 00002C55 jae 0x2c88
    DB 03Bh,0FDh ; 00002C57 cmp edi, ebp
    DB 075h,007h ; 00002C59 jne 0x2c62
    DB 08Bh,0E9h ; 00002C5B mov ebp, ecx
    DB 089h,058h,004h ; 00002C5D mov dword ptr [eax + 4], ebx
    DB 0EBh,010h ; 00002C60 jmp 0x2c72
    DB 02Bh,0F3h ; 00002C62 sub esi, ebx
    DB 03Bh,0D6h ; 00002C64 cmp edx, esi
    DB 077h,019h ; 00002C66 ja 0x2c81
    DB 08Bh,0E9h ; 00002C68 mov ebp, ecx
    DB 0EBh,006h ; 00002C6A jmp 0x2c72
    DB 033h,0DBh ; 00002C6C xor ebx, ebx
    DB 08Ah,0D9h ; 00002C6E mov bl, cl
    DB 003h,0EBh ; 00002C70 add ebp, ebx
    DB 08Dh,01Ch,02Ah ; 00002C72 lea ebx, [edx + ebp]
    DB 08Dh,088h,0F8h,000h,000h,000h ; 00002C75 lea ecx, [eax + 0xf8]
    DB 03Bh,0D9h ; 00002C7B cmp ebx, ecx
    DB 072h,0B9h ; 00002C7D jb 0x2c38
    DB 0EBh,03Dh ; 00002C7F jmp 0x2cbe
    DB 033h,0C0h ; 00002C81 xor eax, eax
    DB 05Dh ; 00002C83 pop ebp
    DB 05Fh ; 00002C84 pop edi
    DB 05Eh ; 00002C85 pop esi
    DB 05Bh ; 00002C86 pop ebx
    DB 0C3h ; 00002C87 ret
    DB 08Dh,034h,02Ah ; 00002C88 lea esi, [edx + ebp]
    DB 08Dh,088h,0F8h,000h,000h,000h ; 00002C8B lea ecx, [eax + 0xf8]
    DB 03Bh,0F1h ; 00002C91 cmp esi, ecx
    DB 073h,009h ; 00002C93 jae 0x2c9e
    DB 02Bh,0DAh ; 00002C95 sub ebx, edx
    DB 089h,030h ; 00002C97 mov dword ptr [eax], esi
    DB 089h,058h,004h ; 00002C99 mov dword ptr [eax + 4], ebx
    DB 0EBh,00Ch ; 00002C9C jmp 0x2caa
    DB 0C7h,040h,004h,000h,000h,000h,000h ; 00002C9E mov dword ptr [eax + 4], 0
    DB 08Dh,048h,008h ; 00002CA5 lea ecx, [eax + 8]
    DB 089h,008h ; 00002CA8 mov dword ptr [eax], ecx
    DB 088h,055h,000h ; 00002CAA mov byte ptr [ebp], dl
    DB 02Bh,0E8h ; 00002CAD sub ebp, eax
    DB 0C1h,0E5h,004h ; 00002CAF shl ebp, 4
    DB 08Dh,084h,005h,080h,000h,000h,000h ; 00002CB2 lea eax, [ebp + eax + 0x80]
    DB 05Dh ; 00002CB9 pop ebp
    DB 05Fh ; 00002CBA pop edi
    DB 05Eh ; 00002CBB pop esi
    DB 05Bh ; 00002CBC pop ebx
    DB 0C3h ; 00002CBD ret
    DB 08Dh,068h,008h ; 00002CBE lea ebp, [eax + 8]
    DB 08Dh,058h,008h ; 00002CC1 lea ebx, [eax + 8]
    DB 03Bh,0FBh ; 00002CC4 cmp edi, ebx
    DB 076h,040h ; 00002CC6 jbe 0x2d08
    DB 08Dh,01Ch,02Ah ; 00002CC8 lea ebx, [edx + ebp]
    DB 08Dh,088h,0F7h,000h,000h,000h ; 00002CCB lea ecx, [eax + 0xf7]
    DB 03Bh,0D9h ; 00002CD1 cmp ebx, ecx
    DB 077h,033h ; 00002CD3 ja 0x2d08
    DB 08Ah,04Dh,000h ; 00002CD5 mov cl, byte ptr [ebp]
    DB 084h,0C9h ; 00002CD8 test cl, cl
    DB 075h,022h ; 00002CDA jne 0x2cfe
    DB 08Dh,04Dh,001h ; 00002CDC lea ecx, [ebp + 1]
    DB 0BBh,001h,000h,000h,000h ; 00002CDF mov ebx, 1
    DB 080h,039h,000h ; 00002CE4 cmp byte ptr [ecx], 0
    DB 075h,007h ; 00002CE7 jne 0x2cf0
    DB 041h ; 00002CE9 inc ecx
    DB 043h ; 00002CEA inc ebx
    DB 080h,039h,000h ; 00002CEB cmp byte ptr [ecx], 0
    DB 074h,0F9h ; 00002CEE je 0x2ce9
    DB 03Bh,0DAh ; 00002CF0 cmp ebx, edx
    DB 073h,022h ; 00002CF2 jae 0x2d16
    DB 02Bh,0F3h ; 00002CF4 sub esi, ebx
    DB 03Bh,0D6h ; 00002CF6 cmp edx, esi
    DB 077h,015h ; 00002CF8 ja 0x2d0f
    DB 08Bh,0E9h ; 00002CFA mov ebp, ecx
    DB 0EBh,006h ; 00002CFC jmp 0x2d04
    DB 033h,0DBh ; 00002CFE xor ebx, ebx
    DB 08Ah,0D9h ; 00002D00 mov bl, cl
    DB 003h,0EBh ; 00002D02 add ebp, ebx
    DB 03Bh,0FDh ; 00002D04 cmp edi, ebp
    DB 077h,0C0h ; 00002D06 ja 0x2cc8
    DB 033h,0C0h ; 00002D08 xor eax, eax
    DB 05Dh ; 00002D0A pop ebp
    DB 05Fh ; 00002D0B pop edi
    DB 05Eh ; 00002D0C pop esi
    DB 05Bh ; 00002D0D pop ebx
    DB 0C3h ; 00002D0E ret
    DB 033h,0C0h ; 00002D0F xor eax, eax
    DB 05Dh ; 00002D11 pop ebp
    DB 05Fh ; 00002D12 pop edi
    DB 05Eh ; 00002D13 pop esi
    DB 05Bh ; 00002D14 pop ebx
    DB 0C3h ; 00002D15 ret
    DB 08Dh,034h,02Ah ; 00002D16 lea esi, [edx + ebp]
    DB 08Dh,088h,0F8h,000h,000h,000h ; 00002D19 lea ecx, [eax + 0xf8]
    DB 03Bh,0F1h ; 00002D1F cmp esi, ecx
    DB 073h,009h ; 00002D21 jae 0x2d2c
    DB 02Bh,0DAh ; 00002D23 sub ebx, edx
    DB 089h,030h ; 00002D25 mov dword ptr [eax], esi
    DB 089h,058h,004h ; 00002D27 mov dword ptr [eax + 4], ebx
    DB 0EBh,00Ch ; 00002D2A jmp 0x2d38
    DB 0C7h,040h,004h,000h,000h,000h,000h ; 00002D2C mov dword ptr [eax + 4], 0
    DB 08Dh,048h,008h ; 00002D33 lea ecx, [eax + 8]
    DB 089h,008h ; 00002D36 mov dword ptr [eax], ecx
    DB 088h,055h,000h ; 00002D38 mov byte ptr [ebp], dl
    DB 02Bh,0E8h ; 00002D3B sub ebp, eax
    DB 0C1h,0E5h,004h ; 00002D3D shl ebp, 4
    DB 08Dh,084h,005h,080h,000h,000h,000h ; 00002D40 lea eax, [ebp + eax + 0x80]
    DB 05Dh ; 00002D47 pop ebp
    DB 05Fh ; 00002D48 pop edi
    DB 05Eh ; 00002D49 pop esi
    DB 05Bh ; 00002D4A pop ebx
    DB 0C3h ; 00002D4B ret
    DB 0CCh ; 00002D4C int3
    DB 0CCh ; 00002D4D int3
    DB 0CCh ; 00002D4E int3
    DB 0CCh ; 00002D4F int3
    DB 0A1h,094h,05Fh,000h,010h ; 00002D50 mov eax, dword ptr [0x10005f94]
    DB 08Bh,04Ch,024h,004h ; 00002D55 mov ecx, dword ptr [esp + 4]
    DB 050h ; 00002D59 push eax
    DB 051h ; 00002D5A push ecx
    DB 0E8h,010h,000h,000h,000h ; 00002D5B call 0x2d70
    DB 083h,0C4h,008h ; 00002D60 add esp, 8
    DB 0C3h ; 00002D63 ret
    DB 0CCh ; 00002D64 int3
    DB 0CCh ; 00002D65 int3
    DB 0CCh ; 00002D66 int3
    DB 0CCh ; 00002D67 int3
    DB 0CCh ; 00002D68 int3
    DB 0CCh ; 00002D69 int3
    DB 0CCh ; 00002D6A int3
    DB 0CCh ; 00002D6B int3
    DB 0CCh ; 00002D6C int3
    DB 0CCh ; 00002D6D int3
    DB 0CCh ; 00002D6E int3
    DB 0CCh ; 00002D6F int3
    DB 056h ; 00002D70 push esi
    DB 057h ; 00002D71 push edi
    DB 08Bh,074h,024h,00Ch ; 00002D72 mov esi, dword ptr [esp + 0xc]
    DB 083h,0FEh,0E0h ; 00002D76 cmp esi, -0x20
    DB 076h,005h ; 00002D79 jbe 0x2d80
    DB 033h,0C0h ; 00002D7B xor eax, eax
    DB 05Fh ; 00002D7D pop edi
    DB 05Eh ; 00002D7E pop esi
    DB 0C3h ; 00002D7F ret
    DB 085h,0F6h ; 00002D80 test esi, esi
    DB 075h,005h ; 00002D82 jne 0x2d89
    DB 0BEh,001h,000h,000h,000h ; 00002D84 mov esi, 1
    DB 08Bh,07Ch,024h,010h ; 00002D89 mov edi, dword ptr [esp + 0x10]
    DB 0B8h,000h,000h,000h,000h ; 00002D8D mov eax, 0
    DB 083h,0FEh,0E0h ; 00002D92 cmp esi, -0x20
    DB 077h,009h ; 00002D95 ja 0x2da0
    DB 056h ; 00002D97 push esi
    DB 0E8h,023h,000h,000h,000h ; 00002D98 call 0x2dc0
    DB 083h,0C4h,004h ; 00002D9D add esp, 4
    DB 085h,0C0h ; 00002DA0 test eax, eax
    DB 075h,013h ; 00002DA2 jne 0x2db7
    DB 085h,0FFh ; 00002DA4 test edi, edi
    DB 074h,00Fh ; 00002DA6 je 0x2db7
    DB 056h ; 00002DA8 push esi
    DB 0E8h,002h,003h,000h,000h ; 00002DA9 call 0x30b0
    DB 083h,0C4h,004h ; 00002DAE add esp, 4
    DB 085h,0C0h ; 00002DB1 test eax, eax
    DB 075h,0D8h ; 00002DB3 jne 0x2d8d
    DB 033h,0C0h ; 00002DB5 xor eax, eax
    DB 05Fh ; 00002DB7 pop edi
    DB 05Eh ; 00002DB8 pop esi
    DB 0C3h ; 00002DB9 ret
    DB 0CCh ; 00002DBA int3
    DB 0CCh ; 00002DBB int3
    DB 0CCh ; 00002DBC int3
    DB 0CCh ; 00002DBD int3
    DB 0CCh ; 00002DBE int3
    DB 0CCh ; 00002DBF int3
    DB 056h ; 00002DC0 push esi
    DB 057h ; 00002DC1 push edi
    DB 08Bh,07Ch,024h,00Ch ; 00002DC2 mov edi, dword ptr [esp + 0xc]
    DB 083h,0C7h,00Fh ; 00002DC6 add edi, 0xf
    DB 083h,0E7h,0F0h ; 00002DC9 and edi, 0xfffffff0
    DB 039h,03Dh,0DCh,05Ch,000h,010h ; 00002DCC cmp dword ptr [0x10005cdc], edi
    DB 072h,02Dh ; 00002DD2 jb 0x2e01
    DB 06Ah,009h ; 00002DD4 push 9
    DB 0E8h,085h,0F5h,0FFh,0FFh ; 00002DD6 call 0x2360
    DB 083h,0C4h,004h ; 00002DDB add esp, 4
    DB 08Bh,0C7h ; 00002DDE mov eax, edi
    DB 0C1h,0E8h,004h ; 00002DE0 shr eax, 4
    DB 050h ; 00002DE3 push eax
    DB 0E8h,067h,0FBh,0FFh,0FFh ; 00002DE4 call 0x2950
    DB 083h,0C4h,004h ; 00002DE9 add esp, 4
    DB 08Bh,0F0h ; 00002DEC mov esi, eax
    DB 06Ah,009h ; 00002DEE push 9
    DB 0E8h,0DBh,0F5h,0FFh,0FFh ; 00002DF0 call 0x23d0
    DB 083h,0C4h,004h ; 00002DF5 add esp, 4
    DB 085h,0F6h ; 00002DF8 test esi, esi
    DB 074h,005h ; 00002DFA je 0x2e01
    DB 08Bh,0C6h ; 00002DFC mov eax, esi
    DB 05Fh ; 00002DFE pop edi
    DB 05Eh ; 00002DFF pop esi
    DB 0C3h ; 00002E00 ret
    DB 057h ; 00002E01 push edi
    DB 0A1h,084h,073h,000h,010h ; 00002E02 mov eax, dword ptr [0x10007384]
    DB 06Ah,000h ; 00002E07 push 0
    DB 050h ; 00002E09 push eax
    DB 0FFh,015h,064h,081h,000h,010h ; 00002E0A call dword ptr [0x10008164]
    DB 05Fh ; 00002E10 pop edi
    DB 05Eh ; 00002E11 pop esi
    DB 0C3h ; 00002E12 ret
    DB 0CCh ; 00002E13 int3
    DB 0CCh ; 00002E14 int3
    DB 0CCh ; 00002E15 int3
    DB 0CCh ; 00002E16 int3
    DB 0CCh ; 00002E17 int3
    DB 0CCh ; 00002E18 int3
    DB 0CCh ; 00002E19 int3
    DB 0CCh ; 00002E1A int3
    DB 0CCh ; 00002E1B int3
    DB 0CCh ; 00002E1C int3
    DB 0CCh ; 00002E1D int3
    DB 0CCh ; 00002E1E int3
    DB 0CCh ; 00002E1F int3
    DB 053h ; 00002E20 push ebx
    DB 056h ; 00002E21 push esi
    DB 057h ; 00002E22 push edi
    DB 033h,0F6h ; 00002E23 xor esi, esi
    DB 039h,035h,0FCh,05Ch,000h,010h ; 00002E25 cmp dword ptr [0x10005cfc], esi
    DB 075h,042h ; 00002E2B jne 0x2e6f
    DB 068h,038h,043h,000h,010h ; 00002E2D push 0x10004338
    DB 0FFh,015h,070h,081h,000h,010h ; 00002E32 call dword ptr [0x10008170]
    DB 08Bh,0D8h ; 00002E38 mov ebx, eax
    DB 085h,0DBh ; 00002E3A test ebx, ebx
    DB 074h,06Eh ; 00002E3C je 0x2eac
    DB 068h,02Ch,043h,000h,010h ; 00002E3E push 0x1000432c
    DB 08Bh,03Dh,0DCh,080h,000h,010h ; 00002E43 mov edi, dword ptr [0x100080dc]
    DB 053h ; 00002E49 push ebx
    DB 0FFh,0D7h ; 00002E4A call edi
    DB 0A3h,0FCh,05Ch,000h,010h ; 00002E4C mov dword ptr [0x10005cfc], eax
    DB 085h,0C0h ; 00002E51 test eax, eax
    DB 074h,057h ; 00002E53 je 0x2eac
    DB 068h,01Ch,043h,000h,010h ; 00002E55 push 0x1000431c
    DB 053h ; 00002E5A push ebx
    DB 0FFh,0D7h ; 00002E5B call edi
    DB 068h,008h,043h,000h,010h ; 00002E5D push 0x10004308
    DB 0A3h,000h,05Dh,000h,010h ; 00002E62 mov dword ptr [0x10005d00], eax
    DB 053h ; 00002E67 push ebx
    DB 0FFh,0D7h ; 00002E68 call edi
    DB 0A3h,004h,05Dh,000h,010h ; 00002E6A mov dword ptr [0x10005d04], eax
    DB 0A1h,000h,05Dh,000h,010h ; 00002E6F mov eax, dword ptr [0x10005d00]
    DB 085h,0C0h ; 00002E74 test eax, eax
    DB 074h,004h ; 00002E76 je 0x2e7c
    DB 0FFh,0D0h ; 00002E78 call eax
    DB 08Bh,0F0h ; 00002E7A mov esi, eax
    DB 085h,0F6h ; 00002E7C test esi, esi
    DB 074h,012h ; 00002E7E je 0x2e92
    DB 083h,03Dh,004h,05Dh,000h,010h,000h ; 00002E80 cmp dword ptr [0x10005d04], 0
    DB 074h,009h ; 00002E87 je 0x2e92
    DB 056h ; 00002E89 push esi
    DB 0FFh,015h,004h,05Dh,000h,010h ; 00002E8A call dword ptr [0x10005d04]
    DB 08Bh,0F0h ; 00002E90 mov esi, eax
    DB 08Bh,044h,024h,018h ; 00002E92 mov eax, dword ptr [esp + 0x18]
    DB 08Bh,04Ch,024h,014h ; 00002E96 mov ecx, dword ptr [esp + 0x14]
    DB 08Bh,054h,024h,010h ; 00002E9A mov edx, dword ptr [esp + 0x10]
    DB 050h ; 00002E9E push eax
    DB 051h ; 00002E9F push ecx
    DB 052h ; 00002EA0 push edx
    DB 056h ; 00002EA1 push esi
    DB 0FFh,015h,0FCh,05Ch,000h,010h ; 00002EA2 call dword ptr [0x10005cfc]
    DB 05Fh ; 00002EA8 pop edi
    DB 05Eh ; 00002EA9 pop esi
    DB 05Bh ; 00002EAA pop ebx
    DB 0C3h ; 00002EAB ret
    DB 033h,0C0h ; 00002EAC xor eax, eax
    DB 05Fh ; 00002EAE pop edi
    DB 05Eh ; 00002EAF pop esi
    DB 05Bh ; 00002EB0 pop ebx
    DB 0C3h ; 00002EB1 ret
    DB 0CCh ; 00002EB2 int3
    DB 0CCh ; 00002EB3 int3
    DB 0CCh ; 00002EB4 int3
    DB 0CCh ; 00002EB5 int3
    DB 0CCh ; 00002EB6 int3
    DB 0CCh ; 00002EB7 int3
    DB 0CCh ; 00002EB8 int3
    DB 0CCh ; 00002EB9 int3
    DB 0CCh ; 00002EBA int3
    DB 0CCh ; 00002EBB int3
    DB 0CCh ; 00002EBC int3
    DB 0CCh ; 00002EBD int3
    DB 0CCh ; 00002EBE int3
    DB 0CCh ; 00002EBF int3
    DB 08Bh,04Ch,024h,00Ch ; 00002EC0 mov ecx, dword ptr [esp + 0xc]
    DB 057h ; 00002EC4 push edi
    DB 085h,0C9h ; 00002EC5 test ecx, ecx
    DB 074h,07Ah ; 00002EC7 je 0x2f43
    DB 056h ; 00002EC9 push esi
    DB 053h ; 00002ECA push ebx
    DB 08Bh,0D9h ; 00002ECB mov ebx, ecx
    DB 08Bh,074h,024h,014h ; 00002ECD mov esi, dword ptr [esp + 0x14]
    DB 0F7h,0C6h,003h,000h,000h,000h ; 00002ED1 test esi, 3
    DB 08Bh,07Ch,024h,010h ; 00002ED7 mov edi, dword ptr [esp + 0x10]
    DB 075h,007h ; 00002EDB jne 0x2ee4
    DB 0C1h,0E9h,002h ; 00002EDD shr ecx, 2
    DB 075h,06Fh ; 00002EE0 jne 0x2f51
    DB 0EBh,021h ; 00002EE2 jmp 0x2f05
    DB 08Ah,006h ; 00002EE4 mov al, byte ptr [esi]
    DB 046h ; 00002EE6 inc esi
    DB 088h,007h ; 00002EE7 mov byte ptr [edi], al
    DB 047h ; 00002EE9 inc edi
    DB 049h ; 00002EEA dec ecx
    DB 074h,025h ; 00002EEB je 0x2f12
    DB 084h,0C0h ; 00002EED test al, al
    DB 074h,029h ; 00002EEF je 0x2f1a
    DB 0F7h,0C6h,003h,000h,000h,000h ; 00002EF1 test esi, 3
    DB 075h,0EBh ; 00002EF7 jne 0x2ee4
    DB 08Bh,0D9h ; 00002EF9 mov ebx, ecx
    DB 0C1h,0E9h,002h ; 00002EFB shr ecx, 2
    DB 075h,051h ; 00002EFE jne 0x2f51
    DB 083h,0E3h,003h ; 00002F00 and ebx, 3
    DB 074h,00Dh ; 00002F03 je 0x2f12
    DB 08Ah,006h ; 00002F05 mov al, byte ptr [esi]
    DB 046h ; 00002F07 inc esi
    DB 088h,007h ; 00002F08 mov byte ptr [edi], al
    DB 047h ; 00002F0A inc edi
    DB 084h,0C0h ; 00002F0B test al, al
    DB 074h,02Fh ; 00002F0D je 0x2f3e
    DB 04Bh ; 00002F0F dec ebx
    DB 075h,0F3h ; 00002F10 jne 0x2f05
    DB 08Bh,044h,024h,010h ; 00002F12 mov eax, dword ptr [esp + 0x10]
    DB 05Bh ; 00002F16 pop ebx
    DB 05Eh ; 00002F17 pop esi
    DB 05Fh ; 00002F18 pop edi
    DB 0C3h ; 00002F19 ret
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00002F1A test edi, 3
    DB 074h,012h ; 00002F20 je 0x2f34
    DB 088h,007h ; 00002F22 mov byte ptr [edi], al
    DB 047h ; 00002F24 inc edi
    DB 049h ; 00002F25 dec ecx
    DB 00Fh,084h,08Ah,000h,000h,000h ; 00002F26 je 0x2fb6
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00002F2C test edi, 3
    DB 075h,0EEh ; 00002F32 jne 0x2f22
    DB 08Bh,0D9h ; 00002F34 mov ebx, ecx
    DB 0C1h,0E9h,002h ; 00002F36 shr ecx, 2
    DB 075h,06Ch ; 00002F39 jne 0x2fa7
    DB 088h,007h ; 00002F3B mov byte ptr [edi], al
    DB 047h ; 00002F3D inc edi
    DB 04Bh ; 00002F3E dec ebx
    DB 075h,0FAh ; 00002F3F jne 0x2f3b
    DB 05Bh ; 00002F41 pop ebx
    DB 05Eh ; 00002F42 pop esi
    DB 08Bh,044h,024h,008h ; 00002F43 mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00002F47 pop edi
    DB 0C3h ; 00002F48 ret
    DB 089h,017h ; 00002F49 mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 00002F4B add edi, 4
    DB 049h ; 00002F4E dec ecx
    DB 074h,0AFh ; 00002F4F je 0x2f00
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 00002F51 mov edx, 0x7efefeff
    DB 08Bh,006h ; 00002F56 mov eax, dword ptr [esi]
    DB 003h,0D0h ; 00002F58 add edx, eax
    DB 083h,0F0h,0FFh ; 00002F5A xor eax, 0xffffffff
    DB 033h,0C2h ; 00002F5D xor eax, edx
    DB 08Bh,016h ; 00002F5F mov edx, dword ptr [esi]
    DB 083h,0C6h,004h ; 00002F61 add esi, 4
    DB 0A9h,000h,001h,001h,081h ; 00002F64 test eax, 0x81010100
    DB 074h,0DEh ; 00002F69 je 0x2f49
    DB 084h,0D2h ; 00002F6B test dl, dl
    DB 074h,02Ch ; 00002F6D je 0x2f9b
    DB 084h,0F6h ; 00002F6F test dh, dh
    DB 074h,01Eh ; 00002F71 je 0x2f91
    DB 0F7h,0C2h,000h,000h,0FFh,000h ; 00002F73 test edx, 0xff0000
    DB 074h,00Ch ; 00002F79 je 0x2f87
    DB 0F7h,0C2h,000h,000h,000h,0FFh ; 00002F7B test edx, 0xff000000
    DB 075h,0C6h ; 00002F81 jne 0x2f49
    DB 089h,017h ; 00002F83 mov dword ptr [edi], edx
    DB 0EBh,018h ; 00002F85 jmp 0x2f9f
    DB 081h,0E2h,0FFh,0FFh,000h,000h ; 00002F87 and edx, 0xffff
    DB 089h,017h ; 00002F8D mov dword ptr [edi], edx
    DB 0EBh,00Eh ; 00002F8F jmp 0x2f9f
    DB 081h,0E2h,0FFh,000h,000h,000h ; 00002F91 and edx, 0xff
    DB 089h,017h ; 00002F97 mov dword ptr [edi], edx
    DB 0EBh,004h ; 00002F99 jmp 0x2f9f
    DB 033h,0D2h ; 00002F9B xor edx, edx
    DB 089h,017h ; 00002F9D mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 00002F9F add edi, 4
    DB 033h,0C0h ; 00002FA2 xor eax, eax
    DB 049h ; 00002FA4 dec ecx
    DB 074h,00Ah ; 00002FA5 je 0x2fb1
    DB 033h,0C0h ; 00002FA7 xor eax, eax
    DB 089h,007h ; 00002FA9 mov dword ptr [edi], eax
    DB 083h,0C7h,004h ; 00002FAB add edi, 4
    DB 049h ; 00002FAE dec ecx
    DB 075h,0F8h ; 00002FAF jne 0x2fa9
    DB 083h,0E3h,003h ; 00002FB1 and ebx, 3
    DB 075h,085h ; 00002FB4 jne 0x2f3b
    DB 08Bh,044h,024h,010h ; 00002FB6 mov eax, dword ptr [esp + 0x10]
    DB 05Bh ; 00002FBA pop ebx
    DB 05Eh ; 00002FBB pop esi
    DB 05Fh ; 00002FBC pop edi
    DB 0C3h ; 00002FBD ret
    DB 0CCh ; 00002FBE int3
    DB 0CCh ; 00002FBF int3
    DB 083h,03Dh,070h,072h,000h,010h,000h ; 00002FC0 cmp dword ptr [0x10007270], 0
    DB 056h ; 00002FC7 push esi
    DB 075h,00Ch ; 00002FC8 jne 0x2fd6
    DB 0C7h,005h,070h,072h,000h,010h,000h,002h,000h,000h ; 00002FCA mov dword ptr [0x10007270], 0x200
    DB 0EBh,013h ; 00002FD4 jmp 0x2fe9
    DB 083h,03Dh,070h,072h,000h,010h,014h ; 00002FD6 cmp dword ptr [0x10007270], 0x14
    DB 07Dh,00Ah ; 00002FDD jge 0x2fe9
    DB 0C7h,005h,070h,072h,000h,010h,014h,000h,000h,000h ; 00002FDF mov dword ptr [0x10007270], 0x14
    DB 06Ah,004h ; 00002FE9 push 4
    DB 0A1h,070h,072h,000h,010h ; 00002FEB mov eax, dword ptr [0x10007270]
    DB 050h ; 00002FF0 push eax
    DB 0E8h,0DAh,0F4h,0FFh,0FFh ; 00002FF1 call 0x24d0
    DB 083h,0C4h,008h ; 00002FF6 add esp, 8
    DB 0A3h,06Ch,062h,000h,010h ; 00002FF9 mov dword ptr [0x1000626c], eax
    DB 085h,0C0h ; 00002FFE test eax, eax
    DB 075h,029h ; 00003000 jne 0x302b
    DB 0C7h,005h,070h,072h,000h,010h,014h,000h,000h,000h ; 00003002 mov dword ptr [0x10007270], 0x14
    DB 06Ah,004h ; 0000300C push 4
    DB 06Ah,014h ; 0000300E push 0x14
    DB 0E8h,0BBh,0F4h,0FFh,0FFh ; 00003010 call 0x24d0
    DB 083h,0C4h,008h ; 00003015 add esp, 8
    DB 0A3h,06Ch,062h,000h,010h ; 00003018 mov dword ptr [0x1000626c], eax
    DB 085h,0C0h ; 0000301D test eax, eax
    DB 075h,00Ah ; 0000301F jne 0x302b
    DB 06Ah,01Ah ; 00003021 push 0x1a
    DB 0E8h,008h,0E2h,0FFh,0FFh ; 00003023 call 0x1230
    DB 083h,0C4h,004h ; 00003028 add esp, 4
    DB 0B9h,010h,05Dh,000h,010h ; 0000302B mov ecx, 0x10005d10
    DB 033h,0C0h ; 00003030 xor eax, eax
    DB 08Bh,015h,06Ch,062h,000h,010h ; 00003032 mov edx, dword ptr [0x1000626c]
    DB 083h,0C0h,004h ; 00003038 add eax, 4
    DB 089h,04Ch,002h,0FCh ; 0000303B mov dword ptr [edx + eax - 4], ecx
    DB 083h,0C1h,020h ; 0000303F add ecx, 0x20
    DB 083h,0F8h,050h ; 00003042 cmp eax, 0x50
    DB 07Ch,0EBh ; 00003045 jl 0x3032
    DB 033h,0D2h ; 00003047 xor edx, edx
    DB 0BEh,020h,05Dh,000h,010h ; 00003049 mov esi, 0x10005d20
    DB 08Bh,0C2h ; 0000304E mov eax, edx
    DB 08Bh,0CAh ; 00003050 mov ecx, edx
    DB 083h,0E0h,0E7h ; 00003052 and eax, 0xffffffe7
    DB 083h,0E1h,01Fh ; 00003055 and ecx, 0x1f
    DB 0C1h,0F8h,003h ; 00003058 sar eax, 3
    DB 0C1h,0E1h,002h ; 0000305B shl ecx, 2
    DB 08Bh,080h,080h,072h,000h,010h ; 0000305E mov eax, dword ptr [eax + 0x10007280]
    DB 08Dh,00Ch,0C9h ; 00003064 lea ecx, [ecx + ecx*8]
    DB 08Bh,004h,008h ; 00003067 mov eax, dword ptr [eax + ecx]
    DB 083h,0F8h,0FFh ; 0000306A cmp eax, -1
    DB 074h,004h ; 0000306D je 0x3073
    DB 085h,0C0h ; 0000306F test eax, eax
    DB 075h,006h ; 00003071 jne 0x3079
    DB 0C7h,006h,0FFh,0FFh,0FFh,0FFh ; 00003073 mov dword ptr [esi], 0xffffffff
    DB 083h,0C6h,020h ; 00003079 add esi, 0x20
    DB 042h ; 0000307C inc edx
    DB 081h,0FEh,080h,05Dh,000h,010h ; 0000307D cmp esi, 0x10005d80
    DB 072h,0C9h ; 00003083 jb 0x304e
    DB 05Eh ; 00003085 pop esi
    DB 0C3h ; 00003086 ret
    DB 0CCh ; 00003087 int3
    DB 0CCh ; 00003088 int3
    DB 0CCh ; 00003089 int3
    DB 0CCh ; 0000308A int3
    DB 0CCh ; 0000308B int3
    DB 0CCh ; 0000308C int3
    DB 0CCh ; 0000308D int3
    DB 0CCh ; 0000308E int3
    DB 0CCh ; 0000308F int3
    DB 0E8h,0ABh,001h,000h,000h ; 00003090 call 0x3240
    DB 080h,03Dh,080h,050h,000h,010h,000h ; 00003095 cmp byte ptr [0x10005080], 0
    DB 074h,005h ; 0000309C je 0x30a3
    DB 0E9h,04Dh,000h,000h,000h ; 0000309E jmp 0x30f0
    DB 0C3h ; 000030A3 ret
    DB 0CCh ; 000030A4 int3
    DB 0CCh ; 000030A5 int3
    DB 0CCh ; 000030A6 int3
    DB 0CCh ; 000030A7 int3
    DB 0CCh ; 000030A8 int3
    DB 0CCh ; 000030A9 int3
    DB 0CCh ; 000030AA int3
    DB 0CCh ; 000030AB int3
    DB 0CCh ; 000030AC int3
    DB 0CCh ; 000030AD int3
    DB 0CCh ; 000030AE int3
    DB 0CCh ; 000030AF int3
    DB 06Ah,009h ; 000030B0 push 9
    DB 0E8h,0A9h,0F2h,0FFh,0FFh ; 000030B2 call 0x2360
    DB 083h,0C4h,004h ; 000030B7 add esp, 4
    DB 0A1h,068h,062h,000h,010h ; 000030BA mov eax, dword ptr [0x10006268]
    DB 085h,0C0h ; 000030BF test eax, eax
    DB 074h,01Eh ; 000030C1 je 0x30e1
    DB 08Bh,04Ch,024h,004h ; 000030C3 mov ecx, dword ptr [esp + 4]
    DB 051h ; 000030C7 push ecx
    DB 0FFh,0D0h ; 000030C8 call eax
    DB 083h,0C4h,004h ; 000030CA add esp, 4
    DB 085h,0C0h ; 000030CD test eax, eax
    DB 074h,010h ; 000030CF je 0x30e1
    DB 06Ah,009h ; 000030D1 push 9
    DB 0E8h,0F8h,0F2h,0FFh,0FFh ; 000030D3 call 0x23d0
    DB 083h,0C4h,004h ; 000030D8 add esp, 4
    DB 0B8h,001h,000h,000h,000h ; 000030DB mov eax, 1
    DB 0C3h ; 000030E0 ret
    DB 06Ah,009h ; 000030E1 push 9
    DB 0E8h,0E8h,0F2h,0FFh,0FFh ; 000030E3 call 0x23d0
    DB 083h,0C4h,004h ; 000030E8 add esp, 4
    DB 033h,0C0h ; 000030EB xor eax, eax
    DB 0C3h ; 000030ED ret
    DB 0CCh ; 000030EE int3
    DB 0CCh ; 000030EF int3
    DB 053h ; 000030F0 push ebx
    DB 056h ; 000030F1 push esi
    DB 057h ; 000030F2 push edi
    DB 033h,0DBh ; 000030F3 xor ebx, ebx
    DB 055h ; 000030F5 push ebp
    DB 06Ah,002h ; 000030F6 push 2
    DB 0BDh,003h,000h,000h,000h ; 000030F8 mov ebp, 3
    DB 0E8h,05Eh,0F2h,0FFh,0FFh ; 000030FD call 0x2360
    DB 083h,0C4h,004h ; 00003102 add esp, 4
    DB 039h,02Dh,070h,072h,000h,010h ; 00003105 cmp dword ptr [0x10007270], ebp
    DB 07Eh,06Ah ; 0000310B jle 0x3177
    DB 0BFh,00Ch,000h,000h,000h ; 0000310D mov edi, 0xc
    DB 08Bh,035h,02Ch,081h,000h,010h ; 00003112 mov esi, dword ptr [0x1000812c]
    DB 0A1h,06Ch,062h,000h,010h ; 00003118 mov eax, dword ptr [0x1000626c]
    DB 08Bh,004h,038h ; 0000311D mov eax, dword ptr [eax + edi]
    DB 085h,0C0h ; 00003120 test eax, eax
    DB 074h,047h ; 00003122 je 0x316b
    DB 0F6h,040h,00Ch,083h ; 00003124 test byte ptr [eax + 0xc], 0x83
    DB 074h,00Fh ; 00003128 je 0x3139
    DB 050h ; 0000312A push eax
    DB 0E8h,0F0h,001h,000h,000h ; 0000312B call 0x3320
    DB 083h,0C4h,004h ; 00003130 add esp, 4
    DB 083h,0F8h,0FFh ; 00003133 cmp eax, -1
    DB 074h,001h ; 00003136 je 0x3139
    DB 043h ; 00003138 inc ebx
    DB 083h,0FFh,050h ; 00003139 cmp edi, 0x50
    DB 07Ch,02Dh ; 0000313C jl 0x316b
    DB 0A1h,06Ch,062h,000h,010h ; 0000313E mov eax, dword ptr [0x1000626c]
    DB 08Bh,004h,038h ; 00003143 mov eax, dword ptr [eax + edi]
    DB 083h,0C0h,020h ; 00003146 add eax, 0x20
    DB 050h ; 00003149 push eax
    DB 0FFh,0D6h ; 0000314A call esi
    DB 08Bh,00Dh,06Ch,062h,000h,010h ; 0000314C mov ecx, dword ptr [0x1000626c]
    DB 08Bh,014h,039h ; 00003152 mov edx, dword ptr [ecx + edi]
    DB 052h ; 00003155 push edx
    DB 0E8h,025h,0F4h,0FFh,0FFh ; 00003156 call 0x2580
    DB 083h,0C4h,004h ; 0000315B add esp, 4
    DB 08Bh,00Dh,06Ch,062h,000h,010h ; 0000315E mov ecx, dword ptr [0x1000626c]
    DB 0C7h,004h,039h,000h,000h,000h,000h ; 00003164 mov dword ptr [ecx + edi], 0
    DB 083h,0C7h,004h ; 0000316B add edi, 4
    DB 045h ; 0000316E inc ebp
    DB 03Bh,02Dh,070h,072h,000h,010h ; 0000316F cmp ebp, dword ptr [0x10007270]
    DB 07Ch,0A1h ; 00003175 jl 0x3118
    DB 06Ah,002h ; 00003177 push 2
    DB 0E8h,052h,0F2h,0FFh,0FFh ; 00003179 call 0x23d0
    DB 083h,0C4h,004h ; 0000317E add esp, 4
    DB 08Bh,0C3h ; 00003181 mov eax, ebx
    DB 05Dh ; 00003183 pop ebp
    DB 05Fh ; 00003184 pop edi
    DB 05Eh ; 00003185 pop esi
    DB 05Bh ; 00003186 pop ebx
    DB 0C3h ; 00003187 ret
    DB 0CCh ; 00003188 int3
    DB 0CCh ; 00003189 int3
    DB 0CCh ; 0000318A int3
    DB 0CCh ; 0000318B int3
    DB 0CCh ; 0000318C int3
    DB 0CCh ; 0000318D int3
    DB 0CCh ; 0000318E int3
    DB 0CCh ; 0000318F int3
    DB 056h ; 00003190 push esi
    DB 08Bh,074h,024h,008h ; 00003191 mov esi, dword ptr [esp + 8]
    DB 056h ; 00003195 push esi
    DB 0E8h,035h,000h,000h,000h ; 00003196 call 0x31d0
    DB 083h,0C4h,004h ; 0000319B add esp, 4
    DB 085h,0C0h ; 0000319E test eax, eax
    DB 074h,007h ; 000031A0 je 0x31a9
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 000031A2 mov eax, 0xffffffff
    DB 05Eh ; 000031A7 pop esi
    DB 0C3h ; 000031A8 ret
    DB 0F6h,046h,00Dh,040h ; 000031A9 test byte ptr [esi + 0xd], 0x40
    DB 074h,019h ; 000031AD je 0x31c8
    DB 08Bh,046h,010h ; 000031AF mov eax, dword ptr [esi + 0x10]
    DB 050h ; 000031B2 push eax
    DB 0E8h,008h,002h,000h,000h ; 000031B3 call 0x33c0
    DB 083h,0C4h,004h ; 000031B8 add esp, 4
    DB 083h,0F8h,001h ; 000031BB cmp eax, 1
    DB 0B8h,000h,000h,000h,000h ; 000031BE mov eax, 0
    DB 05Eh ; 000031C3 pop esi
    DB 083h,0D0h,0FFh ; 000031C4 adc eax, -1
    DB 0C3h ; 000031C7 ret
    DB 033h,0C0h ; 000031C8 xor eax, eax
    DB 05Eh ; 000031CA pop esi
    DB 0C3h ; 000031CB ret
    DB 0CCh ; 000031CC int3
    DB 0CCh ; 000031CD int3
    DB 0CCh ; 000031CE int3
    DB 0CCh ; 000031CF int3
    DB 053h ; 000031D0 push ebx
    DB 056h ; 000031D1 push esi
    DB 057h ; 000031D2 push edi
    DB 033h,0F6h ; 000031D3 xor esi, esi
    DB 08Bh,07Ch,024h,010h ; 000031D5 mov edi, dword ptr [esp + 0x10]
    DB 08Bh,047h,00Ch ; 000031D9 mov eax, dword ptr [edi + 0xc]
    DB 08Bh,0C8h ; 000031DC mov ecx, eax
    DB 080h,0E1h,003h ; 000031DE and cl, 3
    DB 080h,0F9h,002h ; 000031E1 cmp cl, 2
    DB 075h,03Ch ; 000031E4 jne 0x3222
    DB 0A9h,008h,001h,000h,000h ; 000031E6 test eax, 0x108
    DB 074h,035h ; 000031EB je 0x3222
    DB 08Bh,047h,008h ; 000031ED mov eax, dword ptr [edi + 8]
    DB 08Bh,01Fh ; 000031F0 mov ebx, dword ptr [edi]
    DB 02Bh,0D8h ; 000031F2 sub ebx, eax
    DB 085h,0DBh ; 000031F4 test ebx, ebx
    DB 07Eh,02Ah ; 000031F6 jle 0x3222
    DB 053h ; 000031F8 push ebx
    DB 050h ; 000031F9 push eax
    DB 08Bh,047h,010h ; 000031FA mov eax, dword ptr [edi + 0x10]
    DB 050h ; 000031FD push eax
    DB 0E8h,06Dh,002h,000h,000h ; 000031FE call 0x3470
    DB 083h,0C4h,00Ch ; 00003203 add esp, 0xc
    DB 03Bh,0C3h ; 00003206 cmp eax, ebx
    DB 075h,00Fh ; 00003208 jne 0x3219
    DB 08Bh,047h,00Ch ; 0000320A mov eax, dword ptr [edi + 0xc]
    DB 0A8h,080h ; 0000320D test al, 0x80
    DB 074h,011h ; 0000320F je 0x3222
    DB 083h,0E0h,0FDh ; 00003211 and eax, 0xfffffffd
    DB 089h,047h,00Ch ; 00003214 mov dword ptr [edi + 0xc], eax
    DB 0EBh,009h ; 00003217 jmp 0x3222
    DB 083h,04Fh,00Ch,020h ; 00003219 or dword ptr [edi + 0xc], 0x20
    DB 0BEh,0FFh,0FFh,0FFh,0FFh ; 0000321D mov esi, 0xffffffff
    DB 08Bh,047h,008h ; 00003222 mov eax, dword ptr [edi + 8]
    DB 089h,007h ; 00003225 mov dword ptr [edi], eax
    DB 08Bh,0C6h ; 00003227 mov eax, esi
    DB 0C7h,047h,004h,000h,000h,000h,000h ; 00003229 mov dword ptr [edi + 4], 0
    DB 05Fh ; 00003230 pop edi
    DB 05Eh ; 00003231 pop esi
    DB 05Bh ; 00003232 pop ebx
    DB 0C3h ; 00003233 ret
    DB 0CCh ; 00003234 int3
    DB 0CCh ; 00003235 int3
    DB 0CCh ; 00003236 int3
    DB 0CCh ; 00003237 int3
    DB 0CCh ; 00003238 int3
    DB 0CCh ; 00003239 int3
    DB 0CCh ; 0000323A int3
    DB 0CCh ; 0000323B int3
    DB 0CCh ; 0000323C int3
    DB 0CCh ; 0000323D int3
    DB 0CCh ; 0000323E int3
    DB 0CCh ; 0000323F int3
    DB 06Ah,001h ; 00003240 push 1
    DB 0E8h,009h,000h,000h,000h ; 00003242 call 0x3250
    DB 083h,0C4h,004h ; 00003247 add esp, 4
    DB 0C3h ; 0000324A ret
    DB 0CCh ; 0000324B int3
    DB 0CCh ; 0000324C int3
    DB 0CCh ; 0000324D int3
    DB 0CCh ; 0000324E int3
    DB 0CCh ; 0000324F int3
    DB 083h,0ECh,004h ; 00003250 sub esp, 4
    DB 053h ; 00003253 push ebx
    DB 056h ; 00003254 push esi
    DB 057h ; 00003255 push edi
    DB 033h,0DBh ; 00003256 xor ebx, ebx
    DB 055h ; 00003258 push ebp
    DB 033h,0FFh ; 00003259 xor edi, edi
    DB 089h,05Ch,024h,010h ; 0000325B mov dword ptr [esp + 0x10], ebx
    DB 06Ah,002h ; 0000325F push 2
    DB 0E8h,0FAh,0F0h,0FFh,0FFh ; 00003261 call 0x2360
    DB 083h,0C4h,004h ; 00003266 add esp, 4
    DB 039h,01Dh,070h,072h,000h,010h ; 00003269 cmp dword ptr [0x10007270], ebx
    DB 00Fh,08Eh,085h,000h,000h,000h ; 0000326F jle 0x32fa
    DB 033h,0EDh ; 00003275 xor ebp, ebp
    DB 08Bh,074h,024h,018h ; 00003277 mov esi, dword ptr [esp + 0x18]
    DB 0A1h,06Ch,062h,000h,010h ; 0000327B mov eax, dword ptr [0x1000626c]
    DB 08Bh,004h,028h ; 00003280 mov eax, dword ptr [eax + ebp]
    DB 085h,0C0h ; 00003283 test eax, eax
    DB 074h,065h ; 00003285 je 0x32ec
    DB 0F6h,040h,00Ch,083h ; 00003287 test byte ptr [eax + 0xc], 0x83
    DB 074h,05Fh ; 0000328B je 0x32ec
    DB 050h ; 0000328D push eax
    DB 057h ; 0000328E push edi
    DB 0E8h,09Ch,0F1h,0FFh,0FFh ; 0000328F call 0x2430
    DB 083h,0C4h,008h ; 00003294 add esp, 8
    DB 0A1h,06Ch,062h,000h,010h ; 00003297 mov eax, dword ptr [0x1000626c]
    DB 08Bh,00Ch,028h ; 0000329C mov ecx, dword ptr [eax + ebp]
    DB 08Bh,041h,00Ch ; 0000329F mov eax, dword ptr [ecx + 0xc]
    DB 0A8h,083h ; 000032A2 test al, 0x83
    DB 074h,034h ; 000032A4 je 0x32da
    DB 083h,0FEh,001h ; 000032A6 cmp esi, 1
    DB 075h,011h ; 000032A9 jne 0x32bc
    DB 051h ; 000032AB push ecx
    DB 0E8h,0DFh,0FEh,0FFh,0FFh ; 000032AC call 0x3190
    DB 083h,0C4h,004h ; 000032B1 add esp, 4
    DB 083h,0F8h,0FFh ; 000032B4 cmp eax, -1
    DB 074h,021h ; 000032B7 je 0x32da
    DB 043h ; 000032B9 inc ebx
    DB 0EBh,01Eh ; 000032BA jmp 0x32da
    DB 085h,0F6h ; 000032BC test esi, esi
    DB 075h,01Ah ; 000032BE jne 0x32da
    DB 0A8h,002h ; 000032C0 test al, 2
    DB 074h,016h ; 000032C2 je 0x32da
    DB 051h ; 000032C4 push ecx
    DB 0E8h,0C6h,0FEh,0FFh,0FFh ; 000032C5 call 0x3190
    DB 083h,0C4h,004h ; 000032CA add esp, 4
    DB 083h,0F8h,0FFh ; 000032CD cmp eax, -1
    DB 075h,008h ; 000032D0 jne 0x32da
    DB 0C7h,044h,024h,010h,0FFh,0FFh,0FFh,0FFh ; 000032D2 mov dword ptr [esp + 0x10], 0xffffffff
    DB 0A1h,06Ch,062h,000h,010h ; 000032DA mov eax, dword ptr [0x1000626c]
    DB 08Bh,00Ch,028h ; 000032DF mov ecx, dword ptr [eax + ebp]
    DB 051h ; 000032E2 push ecx
    DB 057h ; 000032E3 push edi
    DB 0E8h,0B7h,0F1h,0FFh,0FFh ; 000032E4 call 0x24a0
    DB 083h,0C4h,008h ; 000032E9 add esp, 8
    DB 083h,0C5h,004h ; 000032EC add ebp, 4
    DB 047h ; 000032EF inc edi
    DB 03Bh,03Dh,070h,072h,000h,010h ; 000032F0 cmp edi, dword ptr [0x10007270]
    DB 07Ch,083h ; 000032F6 jl 0x327b
    DB 0EBh,004h ; 000032F8 jmp 0x32fe
    DB 08Bh,074h,024h,018h ; 000032FA mov esi, dword ptr [esp + 0x18]
    DB 06Ah,002h ; 000032FE push 2
    DB 0E8h,0CBh,0F0h,0FFh,0FFh ; 00003300 call 0x23d0
    DB 083h,0C4h,004h ; 00003305 add esp, 4
    DB 08Bh,0C3h ; 00003308 mov eax, ebx
    DB 083h,0FEh,001h ; 0000330A cmp esi, 1
    DB 074h,004h ; 0000330D je 0x3313
    DB 08Bh,044h,024h,010h ; 0000330F mov eax, dword ptr [esp + 0x10]
    DB 05Dh ; 00003313 pop ebp
    DB 05Fh ; 00003314 pop edi
    DB 05Eh ; 00003315 pop esi
    DB 05Bh ; 00003316 pop ebx
    DB 083h,0C4h,004h ; 00003317 add esp, 4
    DB 0C3h ; 0000331A ret
    DB 0CCh ; 0000331B int3
    DB 0CCh ; 0000331C int3
    DB 0CCh ; 0000331D int3
    DB 0CCh ; 0000331E int3
    DB 0CCh ; 0000331F int3
    DB 056h ; 00003320 push esi
    DB 057h ; 00003321 push edi
    DB 0BFh,0FFh,0FFh,0FFh,0FFh ; 00003322 mov edi, 0xffffffff
    DB 08Bh,074h,024h,00Ch ; 00003327 mov esi, dword ptr [esp + 0xc]
    DB 0F6h,046h,00Ch,040h ; 0000332B test byte ptr [esi + 0xc], 0x40
    DB 074h,00Ch ; 0000332F je 0x333d
    DB 0C7h,046h,00Ch,000h,000h,000h,000h ; 00003331 mov dword ptr [esi + 0xc], 0
    DB 08Bh,0C7h ; 00003338 mov eax, edi
    DB 05Fh ; 0000333A pop edi
    DB 05Eh ; 0000333B pop esi
    DB 0C3h ; 0000333C ret
    DB 056h ; 0000333D push esi
    DB 0E8h,0ADh,0F0h,0FFh,0FFh ; 0000333E call 0x23f0
    DB 083h,0C4h,004h ; 00003343 add esp, 4
    DB 056h ; 00003346 push esi
    DB 0E8h,014h,000h,000h,000h ; 00003347 call 0x3360
    DB 083h,0C4h,004h ; 0000334C add esp, 4
    DB 08Bh,0F8h ; 0000334F mov edi, eax
    DB 056h ; 00003351 push esi
    DB 0E8h,009h,0F1h,0FFh,0FFh ; 00003352 call 0x2460
    DB 083h,0C4h,004h ; 00003357 add esp, 4
    DB 08Bh,0C7h ; 0000335A mov eax, edi
    DB 05Fh ; 0000335C pop edi
    DB 05Eh ; 0000335D pop esi
    DB 0C3h ; 0000335E ret
    DB 0CCh ; 0000335F int3
    DB 056h ; 00003360 push esi
    DB 057h ; 00003361 push edi
    DB 0BFh,0FFh,0FFh,0FFh,0FFh ; 00003362 mov edi, 0xffffffff
    DB 08Bh,074h,024h,00Ch ; 00003367 mov esi, dword ptr [esp + 0xc]
    DB 0F6h,046h,00Ch,083h ; 0000336B test byte ptr [esi + 0xc], 0x83
    DB 074h,042h ; 0000336F je 0x33b3
    DB 056h ; 00003371 push esi
    DB 0E8h,059h,0FEh,0FFh,0FFh ; 00003372 call 0x31d0
    DB 083h,0C4h,004h ; 00003377 add esp, 4
    DB 08Bh,0F8h ; 0000337A mov edi, eax
    DB 056h ; 0000337C push esi
    DB 0E8h,06Eh,004h,000h,000h ; 0000337D call 0x37f0
    DB 083h,0C4h,004h ; 00003382 add esp, 4
    DB 08Bh,046h,010h ; 00003385 mov eax, dword ptr [esi + 0x10]
    DB 050h ; 00003388 push eax
    DB 0E8h,062h,003h,000h,000h ; 00003389 call 0x36f0
    DB 083h,0C4h,004h ; 0000338E add esp, 4
    DB 085h,0C0h ; 00003391 test eax, eax
    DB 07Dh,007h ; 00003393 jge 0x339c
    DB 0BFh,0FFh,0FFh,0FFh,0FFh ; 00003395 mov edi, 0xffffffff
    DB 0EBh,017h ; 0000339A jmp 0x33b3
    DB 08Bh,046h,01Ch ; 0000339C mov eax, dword ptr [esi + 0x1c]
    DB 085h,0C0h ; 0000339F test eax, eax
    DB 074h,010h ; 000033A1 je 0x33b3
    DB 050h ; 000033A3 push eax
    DB 0E8h,0D7h,0F1h,0FFh,0FFh ; 000033A4 call 0x2580
    DB 0C7h,046h,01Ch,000h,000h,000h,000h ; 000033A9 mov dword ptr [esi + 0x1c], 0
    DB 083h,0C4h,004h ; 000033B0 add esp, 4
    DB 0C7h,046h,00Ch,000h,000h,000h,000h ; 000033B3 mov dword ptr [esi + 0xc], 0
    DB 08Bh,0C7h ; 000033BA mov eax, edi
    DB 05Fh ; 000033BC pop edi
    DB 05Eh ; 000033BD pop esi
    DB 0C3h ; 000033BE ret
    DB 0CCh ; 000033BF int3
    DB 053h ; 000033C0 push ebx
    DB 056h ; 000033C1 push esi
    DB 08Bh,074h,024h,00Ch ; 000033C2 mov esi, dword ptr [esp + 0xc]
    DB 057h ; 000033C6 push edi
    DB 03Bh,035h,080h,073h,000h,010h ; 000033C7 cmp esi, dword ptr [0x10007380]
    DB 073h,07Fh ; 000033CD jae 0x344e
    DB 08Bh,0C6h ; 000033CF mov eax, esi
    DB 083h,0E0h,0E7h ; 000033D1 and eax, 0xffffffe7
    DB 0C1h,0F8h,003h ; 000033D4 sar eax, 3
    DB 08Dh,098h,080h,072h,000h,010h ; 000033D7 lea ebx, [eax + 0x10007280]
    DB 08Bh,0C6h ; 000033DD mov eax, esi
    DB 083h,0E0h,01Fh ; 000033DF and eax, 0x1f
    DB 08Bh,00Bh ; 000033E2 mov ecx, dword ptr [ebx]
    DB 0C1h,0E0h,002h ; 000033E4 shl eax, 2
    DB 08Dh,03Ch,0C0h ; 000033E7 lea edi, [eax + eax*8]
    DB 0F6h,044h,039h,004h,001h ; 000033EA test byte ptr [ecx + edi + 4], 1
    DB 074h,05Dh ; 000033EF je 0x344e
    DB 056h ; 000033F1 push esi
    DB 0E8h,0C9h,005h,000h,000h ; 000033F2 call 0x39c0
    DB 083h,0C4h,004h ; 000033F7 add esp, 4
    DB 08Bh,003h ; 000033FA mov eax, dword ptr [ebx]
    DB 0F6h,044h,038h,004h,001h ; 000033FC test byte ptr [eax + edi + 4], 1
    DB 074h,02Ch ; 00003401 je 0x342f
    DB 056h ; 00003403 push esi
    DB 0BFh,000h,000h,000h,000h ; 00003404 mov edi, 0
    DB 0E8h,062h,005h,000h,000h ; 00003409 call 0x3970
    DB 083h,0C4h,004h ; 0000340E add esp, 4
    DB 050h ; 00003411 push eax
    DB 0FFh,015h,074h,081h,000h,010h ; 00003412 call dword ptr [0x10008174]
    DB 085h,0C0h ; 00003418 test eax, eax
    DB 075h,008h ; 0000341A jne 0x3424
    DB 0FFh,015h,00Ch,081h,000h,010h ; 0000341C call dword ptr [0x1000810c]
    DB 08Bh,0F8h ; 00003422 mov edi, eax
    DB 085h,0FFh ; 00003424 test edi, edi
    DB 074h,017h ; 00003426 je 0x343f
    DB 0E8h,093h,004h,000h,000h ; 00003428 call 0x38c0
    DB 089h,038h ; 0000342D mov dword ptr [eax], edi
    DB 0BFh,0FFh,0FFh,0FFh,0FFh ; 0000342F mov edi, 0xffffffff
    DB 0E8h,077h,004h,000h,000h ; 00003434 call 0x38b0
    DB 0C7h,000h,009h,000h,000h,000h ; 00003439 mov dword ptr [eax], 9
    DB 056h ; 0000343F push esi
    DB 0E8h,0EBh,005h,000h,000h ; 00003440 call 0x3a30
    DB 083h,0C4h,004h ; 00003445 add esp, 4
    DB 08Bh,0C7h ; 00003448 mov eax, edi
    DB 05Fh ; 0000344A pop edi
    DB 05Eh ; 0000344B pop esi
    DB 05Bh ; 0000344C pop ebx
    DB 0C3h ; 0000344D ret
    DB 0E8h,05Dh,004h,000h,000h ; 0000344E call 0x38b0
    DB 05Fh ; 00003453 pop edi
    DB 0C7h,000h,009h,000h,000h,000h ; 00003454 mov dword ptr [eax], 9
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 0000345A mov eax, 0xffffffff
    DB 05Eh ; 0000345F pop esi
    DB 05Bh ; 00003460 pop ebx
    DB 0C3h ; 00003461 ret
    DB 0CCh ; 00003462 int3
    DB 0CCh ; 00003463 int3
    DB 0CCh ; 00003464 int3
    DB 0CCh ; 00003465 int3
    DB 0CCh ; 00003466 int3
    DB 0CCh ; 00003467 int3
    DB 0CCh ; 00003468 int3
    DB 0CCh ; 00003469 int3
    DB 0CCh ; 0000346A int3
    DB 0CCh ; 0000346B int3
    DB 0CCh ; 0000346C int3
    DB 0CCh ; 0000346D int3
    DB 0CCh ; 0000346E int3
    DB 0CCh ; 0000346F int3
    DB 056h ; 00003470 push esi
    DB 057h ; 00003471 push edi
    DB 08Bh,074h,024h,00Ch ; 00003472 mov esi, dword ptr [esp + 0xc]
    DB 039h,035h,080h,073h,000h,010h ; 00003476 cmp dword ptr [0x10007380], esi
    DB 076h,04Ch ; 0000347C jbe 0x34ca
    DB 08Bh,0C6h ; 0000347E mov eax, esi
    DB 08Bh,0CEh ; 00003480 mov ecx, esi
    DB 083h,0E0h,0E7h ; 00003482 and eax, 0xffffffe7
    DB 083h,0E1h,01Fh ; 00003485 and ecx, 0x1f
    DB 0C1h,0F8h,003h ; 00003488 sar eax, 3
    DB 0C1h,0E1h,002h ; 0000348B shl ecx, 2
    DB 08Bh,090h,080h,072h,000h,010h ; 0000348E mov edx, dword ptr [eax + 0x10007280]
    DB 08Dh,004h,0C9h ; 00003494 lea eax, [ecx + ecx*8]
    DB 0F6h,044h,002h,004h,001h ; 00003497 test byte ptr [edx + eax + 4], 1
    DB 074h,02Ch ; 0000349C je 0x34ca
    DB 056h ; 0000349E push esi
    DB 0E8h,01Ch,005h,000h,000h ; 0000349F call 0x39c0
    DB 08Bh,044h,024h,018h ; 000034A4 mov eax, dword ptr [esp + 0x18]
    DB 08Bh,04Ch,024h,014h ; 000034A8 mov ecx, dword ptr [esp + 0x14]
    DB 083h,0C4h,004h ; 000034AC add esp, 4
    DB 050h ; 000034AF push eax
    DB 051h ; 000034B0 push ecx
    DB 056h ; 000034B1 push esi
    DB 0E8h,039h,000h,000h,000h ; 000034B2 call 0x34f0
    DB 083h,0C4h,00Ch ; 000034B7 add esp, 0xc
    DB 08Bh,0F8h ; 000034BA mov edi, eax
    DB 056h ; 000034BC push esi
    DB 0E8h,06Eh,005h,000h,000h ; 000034BD call 0x3a30
    DB 083h,0C4h,004h ; 000034C2 add esp, 4
    DB 08Bh,0C7h ; 000034C5 mov eax, edi
    DB 05Fh ; 000034C7 pop edi
    DB 05Eh ; 000034C8 pop esi
    DB 0C3h ; 000034C9 ret
    DB 0E8h,0E1h,003h,000h,000h ; 000034CA call 0x38b0
    DB 0C7h,000h,009h,000h,000h,000h ; 000034CF mov dword ptr [eax], 9
    DB 0E8h,0E6h,003h,000h,000h ; 000034D5 call 0x38c0
    DB 05Fh ; 000034DA pop edi
    DB 0C7h,000h,000h,000h,000h,000h ; 000034DB mov dword ptr [eax], 0
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 000034E1 mov eax, 0xffffffff
    DB 05Eh ; 000034E6 pop esi
    DB 0C3h ; 000034E7 ret
    DB 0CCh ; 000034E8 int3
    DB 0CCh ; 000034E9 int3
    DB 0CCh ; 000034EA int3
    DB 0CCh ; 000034EB int3
    DB 0CCh ; 000034EC int3
    DB 0CCh ; 000034ED int3
    DB 0CCh ; 000034EE int3
    DB 0CCh ; 000034EF int3
    DB 081h,0ECh,018h,004h,000h,000h ; 000034F0 sub esp, 0x418
    DB 053h ; 000034F6 push ebx
    DB 056h ; 000034F7 push esi
    DB 057h ; 000034F8 push edi
    DB 055h ; 000034F9 push ebp
    DB 033h,0FFh ; 000034FA xor edi, edi
    DB 08Bh,0ACh,024h,034h,004h,000h,000h ; 000034FC mov ebp, dword ptr [esp + 0x434]
    DB 089h,07Ch,024h,020h ; 00003503 mov dword ptr [esp + 0x20], edi
    DB 03Bh,0EFh ; 00003507 cmp ebp, edi
    DB 075h,00Dh ; 00003509 jne 0x3518
    DB 033h,0C0h ; 0000350B xor eax, eax
    DB 05Dh ; 0000350D pop ebp
    DB 05Fh ; 0000350E pop edi
    DB 05Eh ; 0000350F pop esi
    DB 05Bh ; 00003510 pop ebx
    DB 081h,0C4h,018h,004h,000h,000h ; 00003511 add esp, 0x418
    DB 0C3h ; 00003517 ret
    DB 08Bh,094h,024h,02Ch,004h,000h,000h ; 00003518 mov edx, dword ptr [esp + 0x42c]
    DB 08Bh,0C2h ; 0000351F mov eax, edx
    DB 083h,0E0h,0E7h ; 00003521 and eax, 0xffffffe7
    DB 0C1h,0F8h,003h ; 00003524 sar eax, 3
    DB 005h,080h,072h,000h,010h ; 00003527 add eax, 0x10007280
    DB 089h,044h,024h,018h ; 0000352C mov dword ptr [esp + 0x18], eax
    DB 08Bh,0C2h ; 00003530 mov eax, edx
    DB 083h,0E0h,01Fh ; 00003532 and eax, 0x1f
    DB 08Bh,05Ch,024h,018h ; 00003535 mov ebx, dword ptr [esp + 0x18]
    DB 0C1h,0E0h,002h ; 00003539 shl eax, 2
    DB 08Dh,00Ch,0C0h ; 0000353C lea ecx, [eax + eax*8]
    DB 08Bh,003h ; 0000353F mov eax, dword ptr [ebx]
    DB 089h,04Ch,024h,01Ch ; 00003541 mov dword ptr [esp + 0x1c], ecx
    DB 0F6h,044h,008h,004h,020h ; 00003545 test byte ptr [eax + ecx + 4], 0x20
    DB 074h,00Dh ; 0000354A je 0x3559
    DB 06Ah,002h ; 0000354C push 2
    DB 06Ah,000h ; 0000354E push 0
    DB 052h ; 00003550 push edx
    DB 0E8h,00Ah,005h,000h,000h ; 00003551 call 0x3a60
    DB 083h,0C4h,00Ch ; 00003556 add esp, 0xc
    DB 08Bh,044h,024h,018h ; 00003559 mov eax, dword ptr [esp + 0x18]
    DB 08Bh,04Ch,024h,01Ch ; 0000355D mov ecx, dword ptr [esp + 0x1c]
    DB 003h,008h ; 00003561 add ecx, dword ptr [eax]
    DB 0F6h,041h,004h,080h ; 00003563 test byte ptr [ecx + 4], 0x80
    DB 00Fh,084h,088h,000h,000h,000h ; 00003567 je 0x35f5
    DB 0C7h,044h,024h,010h,000h,000h,000h,000h ; 0000356D mov dword ptr [esp + 0x10], 0
    DB 08Bh,09Ch,024h,030h,004h,000h,000h ; 00003575 mov ebx, dword ptr [esp + 0x430]
    DB 08Bh,0C3h ; 0000357C mov eax, ebx
    DB 02Bh,084h,024h,030h,004h,000h,000h ; 0000357E sub eax, dword ptr [esp + 0x430]
    DB 03Bh,0C5h ; 00003585 cmp eax, ebp
    DB 00Fh,083h,0A1h,000h,000h,000h ; 00003587 jae 0x362e
    DB 08Dh,074h,024h,024h ; 0000358D lea esi, [esp + 0x24]
    DB 08Bh,0C3h ; 00003591 mov eax, ebx
    DB 02Bh,084h,024h,030h,004h,000h,000h ; 00003593 sub eax, dword ptr [esp + 0x430]
    DB 03Bh,0C5h ; 0000359A cmp eax, ebp
    DB 073h,01Eh ; 0000359C jae 0x35bc
    DB 08Ah,003h ; 0000359E mov al, byte ptr [ebx]
    DB 043h ; 000035A0 inc ebx
    DB 03Ch,00Ah ; 000035A1 cmp al, 0xa
    DB 075h,005h ; 000035A3 jne 0x35aa
    DB 0C6h,006h,00Dh ; 000035A5 mov byte ptr [esi], 0xd
    DB 047h ; 000035A8 inc edi
    DB 046h ; 000035A9 inc esi
    DB 088h,006h ; 000035AA mov byte ptr [esi], al
    DB 046h ; 000035AC inc esi
    DB 08Bh,0C6h ; 000035AD mov eax, esi
    DB 08Dh,04Ch,024h,024h ; 000035AF lea ecx, [esp + 0x24]
    DB 02Bh,0C1h ; 000035B3 sub eax, ecx
    DB 03Dh,000h,004h,000h,000h ; 000035B5 cmp eax, 0x400
    DB 07Ch,0D5h ; 000035BA jl 0x3591
    DB 08Dh,044h,024h,024h ; 000035BC lea eax, [esp + 0x24]
    DB 06Ah,000h ; 000035C0 push 0
    DB 02Bh,0F0h ; 000035C2 sub esi, eax
    DB 08Dh,04Ch,024h,028h ; 000035C4 lea ecx, [esp + 0x28]
    DB 08Dh,044h,024h,018h ; 000035C8 lea eax, [esp + 0x18]
    DB 08Bh,054h,024h,01Ch ; 000035CC mov edx, dword ptr [esp + 0x1c]
    DB 050h ; 000035D0 push eax
    DB 056h ; 000035D1 push esi
    DB 051h ; 000035D2 push ecx
    DB 08Bh,002h ; 000035D3 mov eax, dword ptr [edx]
    DB 08Bh,04Ch,024h,02Ch ; 000035D5 mov ecx, dword ptr [esp + 0x2c]
    DB 08Bh,014h,008h ; 000035D9 mov edx, dword ptr [eax + ecx]
    DB 052h ; 000035DC push edx
    DB 0FFh,015h,054h,081h,000h,010h ; 000035DD call dword ptr [0x10008154]
    DB 085h,0C0h ; 000035E3 test eax, eax
    DB 074h,03Dh ; 000035E5 je 0x3624
    DB 08Bh,044h,024h,014h ; 000035E7 mov eax, dword ptr [esp + 0x14]
    DB 001h,044h,024h,020h ; 000035EB add dword ptr [esp + 0x20], eax
    DB 03Bh,0C6h ; 000035EF cmp eax, esi
    DB 07Dh,089h ; 000035F1 jge 0x357c
    DB 0EBh,039h ; 000035F3 jmp 0x362e
    DB 08Dh,044h,024h,014h ; 000035F5 lea eax, [esp + 0x14]
    DB 06Ah,000h ; 000035F9 push 0
    DB 08Bh,094h,024h,034h,004h,000h,000h ; 000035FB mov edx, dword ptr [esp + 0x434]
    DB 050h ; 00003602 push eax
    DB 055h ; 00003603 push ebp
    DB 08Bh,009h ; 00003604 mov ecx, dword ptr [ecx]
    DB 052h ; 00003606 push edx
    DB 051h ; 00003607 push ecx
    DB 0FFh,015h,054h,081h,000h,010h ; 00003608 call dword ptr [0x10008154]
    DB 085h,0C0h ; 0000360E test eax, eax
    DB 074h,012h ; 00003610 je 0x3624
    DB 0C7h,044h,024h,010h,000h,000h,000h,000h ; 00003612 mov dword ptr [esp + 0x10], 0
    DB 08Bh,044h,024h,014h ; 0000361A mov eax, dword ptr [esp + 0x14]
    DB 089h,044h,024h,020h ; 0000361E mov dword ptr [esp + 0x20], eax
    DB 0EBh,00Ah ; 00003622 jmp 0x362e
    DB 0FFh,015h,00Ch,081h,000h,010h ; 00003624 call dword ptr [0x1000810c]
    DB 089h,044h,024h,010h ; 0000362A mov dword ptr [esp + 0x10], eax
    DB 083h,07Ch,024h,020h,000h ; 0000362E cmp dword ptr [esp + 0x20], 0
    DB 00Fh,085h,0A1h,000h,000h,000h ; 00003633 jne 0x36da
    DB 083h,07Ch,024h,010h,000h ; 00003639 cmp dword ptr [esp + 0x10], 0
    DB 074h,04Ah ; 0000363E je 0x368a
    DB 083h,07Ch,024h,010h,005h ; 00003640 cmp dword ptr [esp + 0x10], 5
    DB 075h,026h ; 00003645 jne 0x366d
    DB 0E8h,064h,002h,000h,000h ; 00003647 call 0x38b0
    DB 0C7h,000h,009h,000h,000h,000h ; 0000364C mov dword ptr [eax], 9
    DB 0E8h,069h,002h,000h,000h ; 00003652 call 0x38c0
    DB 08Bh,04Ch,024h,010h ; 00003657 mov ecx, dword ptr [esp + 0x10]
    DB 05Dh ; 0000365B pop ebp
    DB 05Fh ; 0000365C pop edi
    DB 089h,008h ; 0000365D mov dword ptr [eax], ecx
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 0000365F mov eax, 0xffffffff
    DB 05Eh ; 00003664 pop esi
    DB 05Bh ; 00003665 pop ebx
    DB 081h,0C4h,018h,004h,000h,000h ; 00003666 add esp, 0x418
    DB 0C3h ; 0000366C ret
    DB 08Bh,04Ch,024h,010h ; 0000366D mov ecx, dword ptr [esp + 0x10]
    DB 051h ; 00003671 push ecx
    DB 0E8h,0B9h,001h,000h,000h ; 00003672 call 0x3830
    DB 083h,0C4h,004h ; 00003677 add esp, 4
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 0000367A mov eax, 0xffffffff
    DB 05Dh ; 0000367F pop ebp
    DB 05Fh ; 00003680 pop edi
    DB 05Eh ; 00003681 pop esi
    DB 05Bh ; 00003682 pop ebx
    DB 081h,0C4h,018h,004h,000h,000h ; 00003683 add esp, 0x418
    DB 0C3h ; 00003689 ret
    DB 08Bh,044h,024h,018h ; 0000368A mov eax, dword ptr [esp + 0x18]
    DB 08Bh,04Ch,024h,01Ch ; 0000368E mov ecx, dword ptr [esp + 0x1c]
    DB 08Bh,010h ; 00003692 mov edx, dword ptr [eax]
    DB 0F6h,044h,00Ah,004h,040h ; 00003694 test byte ptr [edx + ecx + 4], 0x40
    DB 074h,019h ; 00003699 je 0x36b4
    DB 08Bh,084h,024h,030h,004h,000h,000h ; 0000369B mov eax, dword ptr [esp + 0x430]
    DB 080h,038h,01Ah ; 000036A2 cmp byte ptr [eax], 0x1a
    DB 075h,00Dh ; 000036A5 jne 0x36b4
    DB 033h,0C0h ; 000036A7 xor eax, eax
    DB 05Dh ; 000036A9 pop ebp
    DB 05Fh ; 000036AA pop edi
    DB 05Eh ; 000036AB pop esi
    DB 05Bh ; 000036AC pop ebx
    DB 081h,0C4h,018h,004h,000h,000h ; 000036AD add esp, 0x418
    DB 0C3h ; 000036B3 ret
    DB 0E8h,0F7h,001h,000h,000h ; 000036B4 call 0x38b0
    DB 0C7h,000h,01Ch,000h,000h,000h ; 000036B9 mov dword ptr [eax], 0x1c
    DB 0E8h,0FCh,001h,000h,000h ; 000036BF call 0x38c0
    DB 05Dh ; 000036C4 pop ebp
    DB 0C7h,000h,000h,000h,000h,000h ; 000036C5 mov dword ptr [eax], 0
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 000036CB mov eax, 0xffffffff
    DB 05Fh ; 000036D0 pop edi
    DB 05Eh ; 000036D1 pop esi
    DB 05Bh ; 000036D2 pop ebx
    DB 081h,0C4h,018h,004h,000h,000h ; 000036D3 add esp, 0x418
    DB 0C3h ; 000036D9 ret
    DB 08Bh,044h,024h,020h ; 000036DA mov eax, dword ptr [esp + 0x20]
    DB 05Dh ; 000036DE pop ebp
    DB 02Bh,0C7h ; 000036DF sub eax, edi
    DB 05Fh ; 000036E1 pop edi
    DB 05Eh ; 000036E2 pop esi
    DB 05Bh ; 000036E3 pop ebx
    DB 081h,0C4h,018h,004h,000h,000h ; 000036E4 add esp, 0x418
    DB 0C3h ; 000036EA ret
    DB 0CCh ; 000036EB int3
    DB 0CCh ; 000036EC int3
    DB 0CCh ; 000036ED int3
    DB 0CCh ; 000036EE int3
    DB 0CCh ; 000036EF int3
    DB 056h ; 000036F0 push esi
    DB 057h ; 000036F1 push edi
    DB 08Bh,074h,024h,00Ch ; 000036F2 mov esi, dword ptr [esp + 0xc]
    DB 039h,035h,080h,073h,000h,010h ; 000036F6 cmp dword ptr [0x10007380], esi
    DB 076h,042h ; 000036FC jbe 0x3740
    DB 08Bh,0C6h ; 000036FE mov eax, esi
    DB 08Bh,0CEh ; 00003700 mov ecx, esi
    DB 083h,0E0h,0E7h ; 00003702 and eax, 0xffffffe7
    DB 083h,0E1h,01Fh ; 00003705 and ecx, 0x1f
    DB 0C1h,0F8h,003h ; 00003708 sar eax, 3
    DB 0C1h,0E1h,002h ; 0000370B shl ecx, 2
    DB 08Bh,090h,080h,072h,000h,010h ; 0000370E mov edx, dword ptr [eax + 0x10007280]
    DB 08Dh,004h,0C9h ; 00003714 lea eax, [ecx + ecx*8]
    DB 0F6h,044h,002h,004h,001h ; 00003717 test byte ptr [edx + eax + 4], 1
    DB 074h,022h ; 0000371C je 0x3740
    DB 056h ; 0000371E push esi
    DB 0E8h,09Ch,002h,000h,000h ; 0000371F call 0x39c0
    DB 083h,0C4h,004h ; 00003724 add esp, 4
    DB 056h ; 00003727 push esi
    DB 0E8h,033h,000h,000h,000h ; 00003728 call 0x3760
    DB 083h,0C4h,004h ; 0000372D add esp, 4
    DB 08Bh,0F8h ; 00003730 mov edi, eax
    DB 056h ; 00003732 push esi
    DB 0E8h,0F8h,002h,000h,000h ; 00003733 call 0x3a30
    DB 083h,0C4h,004h ; 00003738 add esp, 4
    DB 08Bh,0C7h ; 0000373B mov eax, edi
    DB 05Fh ; 0000373D pop edi
    DB 05Eh ; 0000373E pop esi
    DB 0C3h ; 0000373F ret
    DB 0E8h,06Bh,001h,000h,000h ; 00003740 call 0x38b0
    DB 0C7h,000h,009h,000h,000h,000h ; 00003745 mov dword ptr [eax], 9
    DB 0E8h,070h,001h,000h,000h ; 0000374B call 0x38c0
    DB 05Fh ; 00003750 pop edi
    DB 0C7h,000h,000h,000h,000h,000h ; 00003751 mov dword ptr [eax], 0
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 00003757 mov eax, 0xffffffff
    DB 05Eh ; 0000375C pop esi
    DB 0C3h ; 0000375D ret
    DB 0CCh ; 0000375E int3
    DB 0CCh ; 0000375F int3
    DB 056h ; 00003760 push esi
    DB 057h ; 00003761 push edi
    DB 08Bh,074h,024h,00Ch ; 00003762 mov esi, dword ptr [esp + 0xc]
    DB 083h,0FEh,001h ; 00003766 cmp esi, 1
    DB 074h,005h ; 00003769 je 0x3770
    DB 083h,0FEh,002h ; 0000376B cmp esi, 2
    DB 075h,01Ah ; 0000376E jne 0x378a
    DB 06Ah,002h ; 00003770 push 2
    DB 0E8h,0F9h,001h,000h,000h ; 00003772 call 0x3970
    DB 083h,0C4h,004h ; 00003777 add esp, 4
    DB 08Bh,0F8h ; 0000377A mov edi, eax
    DB 06Ah,001h ; 0000377C push 1
    DB 0E8h,0EDh,001h,000h,000h ; 0000377E call 0x3970
    DB 083h,0C4h,004h ; 00003783 add esp, 4
    DB 03Bh,0F8h ; 00003786 cmp edi, eax
    DB 074h,01Eh ; 00003788 je 0x37a8
    DB 056h ; 0000378A push esi
    DB 0E8h,0E0h,001h,000h,000h ; 0000378B call 0x3970
    DB 083h,0C4h,004h ; 00003790 add esp, 4
    DB 050h ; 00003793 push eax
    DB 0FFh,015h,078h,081h,000h,010h ; 00003794 call dword ptr [0x10008178]
    DB 085h,0C0h ; 0000379A test eax, eax
    DB 075h,00Ah ; 0000379C jne 0x37a8
    DB 0FFh,015h,00Ch,081h,000h,010h ; 0000379E call dword ptr [0x1000810c]
    DB 08Bh,0F8h ; 000037A4 mov edi, eax
    DB 0EBh,002h ; 000037A6 jmp 0x37aa
    DB 033h,0FFh ; 000037A8 xor edi, edi
    DB 056h ; 000037AA push esi
    DB 0E8h,020h,001h,000h,000h ; 000037AB call 0x38d0
    DB 083h,0C4h,004h ; 000037B0 add esp, 4
    DB 085h,0FFh ; 000037B3 test edi, edi
    DB 074h,011h ; 000037B5 je 0x37c8
    DB 057h ; 000037B7 push edi
    DB 0E8h,073h,000h,000h,000h ; 000037B8 call 0x3830
    DB 083h,0C4h,004h ; 000037BD add esp, 4
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 000037C0 mov eax, 0xffffffff
    DB 05Fh ; 000037C5 pop edi
    DB 05Eh ; 000037C6 pop esi
    DB 0C3h ; 000037C7 ret
    DB 08Bh,0C6h ; 000037C8 mov eax, esi
    DB 083h,0E6h,01Fh ; 000037CA and esi, 0x1f
    DB 0C1h,0E6h,002h ; 000037CD shl esi, 2
    DB 083h,0E0h,0E7h ; 000037D0 and eax, 0xffffffe7
    DB 0C1h,0F8h,003h ; 000037D3 sar eax, 3
    DB 05Fh ; 000037D6 pop edi
    DB 08Bh,088h,080h,072h,000h,010h ; 000037D7 mov ecx, dword ptr [eax + 0x10007280]
    DB 08Dh,004h,0F6h ; 000037DD lea eax, [esi + esi*8]
    DB 05Eh ; 000037E0 pop esi
    DB 0C6h,044h,001h,004h,000h ; 000037E1 mov byte ptr [ecx + eax + 4], 0
    DB 033h,0C0h ; 000037E6 xor eax, eax
    DB 0C3h ; 000037E8 ret
    DB 0CCh ; 000037E9 int3
    DB 0CCh ; 000037EA int3
    DB 0CCh ; 000037EB int3
    DB 0CCh ; 000037EC int3
    DB 0CCh ; 000037ED int3
    DB 0CCh ; 000037EE int3
    DB 0CCh ; 000037EF int3
    DB 056h ; 000037F0 push esi
    DB 08Bh,074h,024h,008h ; 000037F1 mov esi, dword ptr [esp + 8]
    DB 08Bh,046h,00Ch ; 000037F5 mov eax, dword ptr [esi + 0xc]
    DB 0A8h,083h ; 000037F8 test al, 0x83
    DB 074h,02Bh ; 000037FA je 0x3827
    DB 0A8h,008h ; 000037FC test al, 8
    DB 074h,027h ; 000037FE je 0x3827
    DB 08Bh,046h,008h ; 00003800 mov eax, dword ptr [esi + 8]
    DB 050h ; 00003803 push eax
    DB 0E8h,077h,0EDh,0FFh,0FFh ; 00003804 call 0x2580
    DB 083h,0C4h,004h ; 00003809 add esp, 4
    DB 0C7h,006h,000h,000h,000h,000h ; 0000380C mov dword ptr [esi], 0
    DB 081h,066h,00Ch,0F7h,0FBh,0FFh,0FFh ; 00003812 and dword ptr [esi + 0xc], 0xfffffbf7
    DB 0C7h,046h,008h,000h,000h,000h,000h ; 00003819 mov dword ptr [esi + 8], 0
    DB 0C7h,046h,004h,000h,000h,000h,000h ; 00003820 mov dword ptr [esi + 4], 0
    DB 05Eh ; 00003827 pop esi
    DB 0C3h ; 00003828 ret
    DB 0CCh ; 00003829 int3
    DB 0CCh ; 0000382A int3
    DB 0CCh ; 0000382B int3
    DB 0CCh ; 0000382C int3
    DB 0CCh ; 0000382D int3
    DB 0CCh ; 0000382E int3
    DB 0CCh ; 0000382F int3
    DB 056h ; 00003830 push esi
    DB 0E8h,08Ah,000h,000h,000h ; 00003831 call 0x38c0
    DB 08Bh,04Ch,024h,008h ; 00003836 mov ecx, dword ptr [esp + 8]
    DB 033h,0F6h ; 0000383A xor esi, esi
    DB 089h,008h ; 0000383C mov dword ptr [eax], ecx
    DB 0B8h,098h,05Fh,000h,010h ; 0000383E mov eax, 0x10005f98
    DB 039h,008h ; 00003843 cmp dword ptr [eax], ecx
    DB 074h,022h ; 00003845 je 0x3869
    DB 083h,0C0h,008h ; 00003847 add eax, 8
    DB 046h ; 0000384A inc esi
    DB 03Dh,000h,061h,000h,010h ; 0000384B cmp eax, 0x10006100
    DB 072h,0F1h ; 00003850 jb 0x3843
    DB 083h,0F9h,013h ; 00003852 cmp ecx, 0x13
    DB 072h,022h ; 00003855 jb 0x3879
    DB 083h,0F9h,024h ; 00003857 cmp ecx, 0x24
    DB 077h,01Dh ; 0000385A ja 0x3879
    DB 0E8h,04Fh,000h,000h,000h ; 0000385C call 0x38b0
    DB 05Eh ; 00003861 pop esi
    DB 0C7h,000h,00Dh,000h,000h,000h ; 00003862 mov dword ptr [eax], 0xd
    DB 0C3h ; 00003868 ret
    DB 0E8h,042h,000h,000h,000h ; 00003869 call 0x38b0
    DB 08Bh,00Ch,0F5h,09Ch,05Fh,000h,010h ; 0000386E mov ecx, dword ptr [esi*8 + 0x10005f9c]
    DB 05Eh ; 00003875 pop esi
    DB 089h,008h ; 00003876 mov dword ptr [eax], ecx
    DB 0C3h ; 00003878 ret
    DB 081h,0F9h,0BCh,000h,000h,000h ; 00003879 cmp ecx, 0xbc
    DB 072h,015h ; 0000387F jb 0x3896
    DB 081h,0F9h,0CAh,000h,000h,000h ; 00003881 cmp ecx, 0xca
    DB 077h,00Dh ; 00003887 ja 0x3896
    DB 0E8h,022h,000h,000h,000h ; 00003889 call 0x38b0
    DB 05Eh ; 0000388E pop esi
    DB 0C7h,000h,008h,000h,000h,000h ; 0000388F mov dword ptr [eax], 8
    DB 0C3h ; 00003895 ret
    DB 0E8h,015h,000h,000h,000h ; 00003896 call 0x38b0
    DB 05Eh ; 0000389B pop esi
    DB 0C7h,000h,016h,000h,000h,000h ; 0000389C mov dword ptr [eax], 0x16
    DB 0C3h ; 000038A2 ret
    DB 0CCh ; 000038A3 int3
    DB 0CCh ; 000038A4 int3
    DB 0CCh ; 000038A5 int3
    DB 0CCh ; 000038A6 int3
    DB 0CCh ; 000038A7 int3
    DB 0CCh ; 000038A8 int3
    DB 0CCh ; 000038A9 int3
    DB 0CCh ; 000038AA int3
    DB 0CCh ; 000038AB int3
    DB 0CCh ; 000038AC int3
    DB 0CCh ; 000038AD int3
    DB 0CCh ; 000038AE int3
    DB 0CCh ; 000038AF int3
    DB 0E8h,0CBh,0DBh,0FFh,0FFh ; 000038B0 call 0x1480
    DB 083h,0C0h,008h ; 000038B5 add eax, 8
    DB 0C3h ; 000038B8 ret
    DB 0CCh ; 000038B9 int3
    DB 0CCh ; 000038BA int3
    DB 0CCh ; 000038BB int3
    DB 0CCh ; 000038BC int3
    DB 0CCh ; 000038BD int3
    DB 0CCh ; 000038BE int3
    DB 0CCh ; 000038BF int3
    DB 0E8h,0BBh,0DBh,0FFh,0FFh ; 000038C0 call 0x1480
    DB 083h,0C0h,00Ch ; 000038C5 add eax, 0xc
    DB 0C3h ; 000038C8 ret
    DB 0CCh ; 000038C9 int3
    DB 0CCh ; 000038CA int3
    DB 0CCh ; 000038CB int3
    DB 0CCh ; 000038CC int3
    DB 0CCh ; 000038CD int3
    DB 0CCh ; 000038CE int3
    DB 0CCh ; 000038CF int3
    DB 08Bh,04Ch,024h,004h ; 000038D0 mov ecx, dword ptr [esp + 4]
    DB 056h ; 000038D4 push esi
    DB 057h ; 000038D5 push edi
    DB 039h,00Dh,080h,073h,000h,010h ; 000038D6 cmp dword ptr [0x10007380], ecx
    DB 076h,065h ; 000038DC jbe 0x3943
    DB 08Bh,0C1h ; 000038DE mov eax, ecx
    DB 083h,0E0h,0E7h ; 000038E0 and eax, 0xffffffe7
    DB 0C1h,0F8h,003h ; 000038E3 sar eax, 3
    DB 08Dh,0B8h,080h,072h,000h,010h ; 000038E6 lea edi, [eax + 0x10007280]
    DB 08Bh,0C1h ; 000038EC mov eax, ecx
    DB 083h,0E0h,01Fh ; 000038EE and eax, 0x1f
    DB 0C1h,0E0h,002h ; 000038F1 shl eax, 2
    DB 08Dh,034h,0C0h ; 000038F4 lea esi, [eax + eax*8]
    DB 08Bh,007h ; 000038F7 mov eax, dword ptr [edi]
    DB 003h,0C6h ; 000038F9 add eax, esi
    DB 0F6h,040h,004h,001h ; 000038FB test byte ptr [eax + 4], 1
    DB 074h,042h ; 000038FF je 0x3943
    DB 083h,038h,0FFh ; 00003901 cmp dword ptr [eax], -1
    DB 074h,03Dh ; 00003904 je 0x3943
    DB 083h,03Dh,044h,050h,000h,010h,001h ; 00003906 cmp dword ptr [0x10005044], 1
    DB 075h,026h ; 0000390D jne 0x3935
    DB 085h,0C9h ; 0000390F test ecx, ecx
    DB 074h,00Ch ; 00003911 je 0x391f
    DB 083h,0F9h,001h ; 00003913 cmp ecx, 1
    DB 074h,00Dh ; 00003916 je 0x3925
    DB 083h,0F9h,002h ; 00003918 cmp ecx, 2
    DB 074h,00Eh ; 0000391B je 0x392b
    DB 0EBh,016h ; 0000391D jmp 0x3935
    DB 06Ah,000h ; 0000391F push 0
    DB 06Ah,0F6h ; 00003921 push -0xa
    DB 0EBh,00Ah ; 00003923 jmp 0x392f
    DB 06Ah,000h ; 00003925 push 0
    DB 06Ah,0F5h ; 00003927 push -0xb
    DB 0EBh,004h ; 00003929 jmp 0x392f
    DB 06Ah,000h ; 0000392B push 0
    DB 06Ah,0F4h ; 0000392D push -0xc
    DB 0FFh,015h,07Ch,081h,000h,010h ; 0000392F call dword ptr [0x1000817c]
    DB 08Bh,007h ; 00003935 mov eax, dword ptr [edi]
    DB 05Fh ; 00003937 pop edi
    DB 0C7h,004h,030h,0FFh,0FFh,0FFh,0FFh ; 00003938 mov dword ptr [eax + esi], 0xffffffff
    DB 033h,0C0h ; 0000393F xor eax, eax
    DB 05Eh ; 00003941 pop esi
    DB 0C3h ; 00003942 ret
    DB 0E8h,068h,0FFh,0FFh,0FFh ; 00003943 call 0x38b0
    DB 0C7h,000h,009h,000h,000h,000h ; 00003948 mov dword ptr [eax], 9
    DB 0E8h,06Dh,0FFh,0FFh,0FFh ; 0000394E call 0x38c0
    DB 05Fh ; 00003953 pop edi
    DB 0C7h,000h,000h,000h,000h,000h ; 00003954 mov dword ptr [eax], 0
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 0000395A mov eax, 0xffffffff
    DB 05Eh ; 0000395F pop esi
    DB 0C3h ; 00003960 ret
    DB 0CCh ; 00003961 int3
    DB 0CCh ; 00003962 int3
    DB 0CCh ; 00003963 int3
    DB 0CCh ; 00003964 int3
    DB 0CCh ; 00003965 int3
    DB 0CCh ; 00003966 int3
    DB 0CCh ; 00003967 int3
    DB 0CCh ; 00003968 int3
    DB 0CCh ; 00003969 int3
    DB 0CCh ; 0000396A int3
    DB 0CCh ; 0000396B int3
    DB 0CCh ; 0000396C int3
    DB 0CCh ; 0000396D int3
    DB 0CCh ; 0000396E int3
    DB 0CCh ; 0000396F int3
    DB 08Bh,04Ch,024h,004h ; 00003970 mov ecx, dword ptr [esp + 4]
    DB 03Bh,00Dh,080h,073h,000h,010h ; 00003974 cmp ecx, dword ptr [0x10007380]
    DB 073h,022h ; 0000397A jae 0x399e
    DB 08Bh,0C1h ; 0000397C mov eax, ecx
    DB 083h,0E1h,01Fh ; 0000397E and ecx, 0x1f
    DB 0C1h,0E1h,002h ; 00003981 shl ecx, 2
    DB 083h,0E0h,0E7h ; 00003984 and eax, 0xffffffe7
    DB 0C1h,0F8h,003h ; 00003987 sar eax, 3
    DB 08Dh,014h,0C9h ; 0000398A lea edx, [ecx + ecx*8]
    DB 08Bh,080h,080h,072h,000h,010h ; 0000398D mov eax, dword ptr [eax + 0x10007280]
    DB 003h,0C2h ; 00003993 add eax, edx
    DB 0F6h,040h,004h,001h ; 00003995 test byte ptr [eax + 4], 1
    DB 074h,003h ; 00003999 je 0x399e
    DB 08Bh,000h ; 0000399B mov eax, dword ptr [eax]
    DB 0C3h ; 0000399D ret
    DB 0E8h,00Dh,0FFh,0FFh,0FFh ; 0000399E call 0x38b0
    DB 0C7h,000h,009h,000h,000h,000h ; 000039A3 mov dword ptr [eax], 9
    DB 0E8h,012h,0FFh,0FFh,0FFh ; 000039A9 call 0x38c0
    DB 0C7h,000h,000h,000h,000h,000h ; 000039AE mov dword ptr [eax], 0
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 000039B4 mov eax, 0xffffffff
    DB 0C3h ; 000039B9 ret
    DB 0CCh ; 000039BA int3
    DB 0CCh ; 000039BB int3
    DB 0CCh ; 000039BC int3
    DB 0CCh ; 000039BD int3
    DB 0CCh ; 000039BE int3
    DB 0CCh ; 000039BF int3
    DB 08Bh,044h,024h,004h ; 000039C0 mov eax, dword ptr [esp + 4]
    DB 053h ; 000039C4 push ebx
    DB 056h ; 000039C5 push esi
    DB 08Bh,0C8h ; 000039C6 mov ecx, eax
    DB 057h ; 000039C8 push edi
    DB 083h,0E1h,0E7h ; 000039C9 and ecx, 0xffffffe7
    DB 0C1h,0F9h,003h ; 000039CC sar ecx, 3
    DB 083h,0E0h,01Fh ; 000039CF and eax, 0x1f
    DB 0C1h,0E0h,002h ; 000039D2 shl eax, 2
    DB 08Dh,0B9h,080h,072h,000h,010h ; 000039D5 lea edi, [ecx + 0x10007280]
    DB 08Dh,034h,0C0h ; 000039DB lea esi, [eax + eax*8]
    DB 08Bh,01Fh ; 000039DE mov ebx, dword ptr [edi]
    DB 003h,0DEh ; 000039E0 add ebx, esi
    DB 083h,07Bh,008h,000h ; 000039E2 cmp dword ptr [ebx + 8], 0
    DB 075h,027h ; 000039E6 jne 0x3a0f
    DB 06Ah,011h ; 000039E8 push 0x11
    DB 0E8h,071h,0E9h,0FFh,0FFh ; 000039EA call 0x2360
    DB 083h,0C4h,004h ; 000039EF add esp, 4
    DB 083h,07Bh,008h,000h ; 000039F2 cmp dword ptr [ebx + 8], 0
    DB 075h,00Dh ; 000039F6 jne 0x3a05
    DB 08Dh,043h,00Ch ; 000039F8 lea eax, [ebx + 0xc]
    DB 050h ; 000039FB push eax
    DB 0FFh,015h,058h,081h,000h,010h ; 000039FC call dword ptr [0x10008158]
    DB 0FFh,043h,008h ; 00003A02 inc dword ptr [ebx + 8]
    DB 06Ah,011h ; 00003A05 push 0x11
    DB 0E8h,0C4h,0E9h,0FFh,0FFh ; 00003A07 call 0x23d0
    DB 083h,0C4h,004h ; 00003A0C add esp, 4
    DB 08Bh,007h ; 00003A0F mov eax, dword ptr [edi]
    DB 003h,0C6h ; 00003A11 add eax, esi
    DB 083h,0C0h,00Ch ; 00003A13 add eax, 0xc
    DB 050h ; 00003A16 push eax
    DB 0FFh,015h,05Ch,081h,000h,010h ; 00003A17 call dword ptr [0x1000815c]
    DB 05Fh ; 00003A1D pop edi
    DB 05Eh ; 00003A1E pop esi
    DB 05Bh ; 00003A1F pop ebx
    DB 0C3h ; 00003A20 ret
    DB 0CCh ; 00003A21 int3
    DB 0CCh ; 00003A22 int3
    DB 0CCh ; 00003A23 int3
    DB 0CCh ; 00003A24 int3
    DB 0CCh ; 00003A25 int3
    DB 0CCh ; 00003A26 int3
    DB 0CCh ; 00003A27 int3
    DB 0CCh ; 00003A28 int3
    DB 0CCh ; 00003A29 int3
    DB 0CCh ; 00003A2A int3
    DB 0CCh ; 00003A2B int3
    DB 0CCh ; 00003A2C int3
    DB 0CCh ; 00003A2D int3
    DB 0CCh ; 00003A2E int3
    DB 0CCh ; 00003A2F int3
    DB 08Bh,04Ch,024h,004h ; 00003A30 mov ecx, dword ptr [esp + 4]
    DB 08Bh,0C1h ; 00003A34 mov eax, ecx
    DB 083h,0E1h,01Fh ; 00003A36 and ecx, 0x1f
    DB 0C1h,0E1h,002h ; 00003A39 shl ecx, 2
    DB 083h,0E0h,0E7h ; 00003A3C and eax, 0xffffffe7
    DB 0C1h,0F8h,003h ; 00003A3F sar eax, 3
    DB 08Dh,014h,0C9h ; 00003A42 lea edx, [ecx + ecx*8]
    DB 08Bh,080h,080h,072h,000h,010h ; 00003A45 mov eax, dword ptr [eax + 0x10007280]
    DB 003h,0C2h ; 00003A4B add eax, edx
    DB 083h,0C0h,00Ch ; 00003A4D add eax, 0xc
    DB 050h ; 00003A50 push eax
    DB 0FFh,015h,060h,081h,000h,010h ; 00003A51 call dword ptr [0x10008160]
    DB 0C3h ; 00003A57 ret
    DB 0CCh ; 00003A58 int3
    DB 0CCh ; 00003A59 int3
    DB 0CCh ; 00003A5A int3
    DB 0CCh ; 00003A5B int3
    DB 0CCh ; 00003A5C int3
    DB 0CCh ; 00003A5D int3
    DB 0CCh ; 00003A5E int3
    DB 0CCh ; 00003A5F int3
    DB 056h ; 00003A60 push esi
    DB 057h ; 00003A61 push edi
    DB 08Bh,074h,024h,00Ch ; 00003A62 mov esi, dword ptr [esp + 0xc]
    DB 056h ; 00003A66 push esi
    DB 0E8h,004h,0FFh,0FFh,0FFh ; 00003A67 call 0x3970
    DB 083h,0C4h,004h ; 00003A6C add esp, 4
    DB 083h,0F8h,0FFh ; 00003A6F cmp eax, -1
    DB 075h,013h ; 00003A72 jne 0x3a87
    DB 0E8h,037h,0FEh,0FFh,0FFh ; 00003A74 call 0x38b0
    DB 05Fh ; 00003A79 pop edi
    DB 0C7h,000h,009h,000h,000h,000h ; 00003A7A mov dword ptr [eax], 9
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 00003A80 mov eax, 0xffffffff
    DB 05Eh ; 00003A85 pop esi
    DB 0C3h ; 00003A86 ret
    DB 08Bh,04Ch,024h,014h ; 00003A87 mov ecx, dword ptr [esp + 0x14]
    DB 08Bh,054h,024h,010h ; 00003A8B mov edx, dword ptr [esp + 0x10]
    DB 051h ; 00003A8F push ecx
    DB 06Ah,000h ; 00003A90 push 0
    DB 052h ; 00003A92 push edx
    DB 050h ; 00003A93 push eax
    DB 0FFh,015h,080h,081h,000h,010h ; 00003A94 call dword ptr [0x10008180]
    DB 083h,0F8h,0FFh ; 00003A9A cmp eax, -1
    DB 08Bh,0F8h ; 00003A9D mov edi, eax
    DB 0B8h,000h,000h,000h,000h ; 00003A9F mov eax, 0
    DB 075h,006h ; 00003AA4 jne 0x3aac
    DB 0FFh,015h,00Ch,081h,000h,010h ; 00003AA6 call dword ptr [0x1000810c]
    DB 085h,0C0h ; 00003AAC test eax, eax
    DB 074h,011h ; 00003AAE je 0x3ac1
    DB 050h ; 00003AB0 push eax
    DB 0E8h,07Ah,0FDh,0FFh,0FFh ; 00003AB1 call 0x3830
    DB 083h,0C4h,004h ; 00003AB6 add esp, 4
    DB 0B8h,0FFh,0FFh,0FFh,0FFh ; 00003AB9 mov eax, 0xffffffff
    DB 05Fh ; 00003ABE pop edi
    DB 05Eh ; 00003ABF pop esi
    DB 0C3h ; 00003AC0 ret
    DB 08Bh,0C6h ; 00003AC1 mov eax, esi
    DB 083h,0E6h,01Fh ; 00003AC3 and esi, 0x1f
    DB 0C1h,0E6h,002h ; 00003AC6 shl esi, 2
    DB 083h,0E0h,0E7h ; 00003AC9 and eax, 0xffffffe7
    DB 0C1h,0F8h,003h ; 00003ACC sar eax, 3
    DB 08Bh,088h,080h,072h,000h,010h ; 00003ACF mov ecx, dword ptr [eax + 0x10007280]
    DB 08Dh,004h,0F6h ; 00003AD5 lea eax, [esi + esi*8]
    DB 080h,064h,001h,004h,0FDh ; 00003AD8 and byte ptr [ecx + eax + 4], 0xfd
    DB 08Bh,0C7h ; 00003ADD mov eax, edi
    DB 05Fh ; 00003ADF pop edi
    DB 05Eh ; 00003AE0 pop esi
    DB 0C3h ; 00003AE1 ret
    DB 000h,000h ; 00003AE2 add byte ptr [eax], al
    DB 000h,000h ; 00003AE4 add byte ptr [eax], al
    DB 000h,000h ; 00003AE6 add byte ptr [eax], al
    DB 000h,000h ; 00003AE8 add byte ptr [eax], al
    DB 000h,000h ; 00003AEA add byte ptr [eax], al
    DB 000h,000h ; 00003AEC add byte ptr [eax], al
    DB 000h,000h ; 00003AEE add byte ptr [eax], al
    DB 000h,000h ; 00003AF0 add byte ptr [eax], al
    DB 000h,000h ; 00003AF2 add byte ptr [eax], al
    DB 000h,000h ; 00003AF4 add byte ptr [eax], al
    DB 000h,000h ; 00003AF6 add byte ptr [eax], al
    DB 000h,000h ; 00003AF8 add byte ptr [eax], al
    DB 000h,000h ; 00003AFA add byte ptr [eax], al
    DB 000h,000h ; 00003AFC add byte ptr [eax], al
    DB 000h,000h ; 00003AFE add byte ptr [eax], al
    DB 000h,000h ; 00003B00 add byte ptr [eax], al
    DB 000h,000h ; 00003B02 add byte ptr [eax], al
    DB 000h,000h ; 00003B04 add byte ptr [eax], al
    DB 000h,000h ; 00003B06 add byte ptr [eax], al
    DB 000h,000h ; 00003B08 add byte ptr [eax], al
    DB 000h,000h ; 00003B0A add byte ptr [eax], al
    DB 000h,000h ; 00003B0C add byte ptr [eax], al
    DB 000h,000h ; 00003B0E add byte ptr [eax], al
    DB 000h,000h ; 00003B10 add byte ptr [eax], al
    DB 000h,000h ; 00003B12 add byte ptr [eax], al
    DB 000h,000h ; 00003B14 add byte ptr [eax], al
    DB 000h,000h ; 00003B16 add byte ptr [eax], al
    DB 000h,000h ; 00003B18 add byte ptr [eax], al
    DB 000h,000h ; 00003B1A add byte ptr [eax], al
    DB 000h,000h ; 00003B1C add byte ptr [eax], al
    DB 000h,000h ; 00003B1E add byte ptr [eax], al
    DB 000h,000h ; 00003B20 add byte ptr [eax], al
    DB 000h,000h ; 00003B22 add byte ptr [eax], al
    DB 000h,000h ; 00003B24 add byte ptr [eax], al
    DB 000h,000h ; 00003B26 add byte ptr [eax], al
    DB 000h,000h ; 00003B28 add byte ptr [eax], al
    DB 000h,000h ; 00003B2A add byte ptr [eax], al
    DB 000h,000h ; 00003B2C add byte ptr [eax], al
    DB 000h,000h ; 00003B2E add byte ptr [eax], al
    DB 000h,000h ; 00003B30 add byte ptr [eax], al
    DB 000h,000h ; 00003B32 add byte ptr [eax], al
    DB 000h,000h ; 00003B34 add byte ptr [eax], al
    DB 000h,000h ; 00003B36 add byte ptr [eax], al
    DB 000h,000h ; 00003B38 add byte ptr [eax], al
    DB 000h,000h ; 00003B3A add byte ptr [eax], al
    DB 000h,000h ; 00003B3C add byte ptr [eax], al
    DB 000h,000h ; 00003B3E add byte ptr [eax], al
    DB 000h,000h ; 00003B40 add byte ptr [eax], al
    DB 000h,000h ; 00003B42 add byte ptr [eax], al
    DB 000h,000h ; 00003B44 add byte ptr [eax], al
    DB 000h,000h ; 00003B46 add byte ptr [eax], al
    DB 000h,000h ; 00003B48 add byte ptr [eax], al
    DB 000h,000h ; 00003B4A add byte ptr [eax], al
    DB 000h,000h ; 00003B4C add byte ptr [eax], al
    DB 000h,000h ; 00003B4E add byte ptr [eax], al
    DB 000h,000h ; 00003B50 add byte ptr [eax], al
    DB 000h,000h ; 00003B52 add byte ptr [eax], al
    DB 000h,000h ; 00003B54 add byte ptr [eax], al
    DB 000h,000h ; 00003B56 add byte ptr [eax], al
    DB 000h,000h ; 00003B58 add byte ptr [eax], al
    DB 000h,000h ; 00003B5A add byte ptr [eax], al
    DB 000h,000h ; 00003B5C add byte ptr [eax], al
    DB 000h,000h ; 00003B5E add byte ptr [eax], al
    DB 000h,000h ; 00003B60 add byte ptr [eax], al
    DB 000h,000h ; 00003B62 add byte ptr [eax], al
    DB 000h,000h ; 00003B64 add byte ptr [eax], al
    DB 000h,000h ; 00003B66 add byte ptr [eax], al
    DB 000h,000h ; 00003B68 add byte ptr [eax], al
    DB 000h,000h ; 00003B6A add byte ptr [eax], al
    DB 000h,000h ; 00003B6C add byte ptr [eax], al
    DB 000h,000h ; 00003B6E add byte ptr [eax], al
    DB 000h,000h ; 00003B70 add byte ptr [eax], al
    DB 000h,000h ; 00003B72 add byte ptr [eax], al
    DB 000h,000h ; 00003B74 add byte ptr [eax], al
    DB 000h,000h ; 00003B76 add byte ptr [eax], al
    DB 000h,000h ; 00003B78 add byte ptr [eax], al
    DB 000h,000h ; 00003B7A add byte ptr [eax], al
    DB 000h,000h ; 00003B7C add byte ptr [eax], al
    DB 000h,000h ; 00003B7E add byte ptr [eax], al
    DB 000h,000h ; 00003B80 add byte ptr [eax], al
    DB 000h,000h ; 00003B82 add byte ptr [eax], al
    DB 000h,000h ; 00003B84 add byte ptr [eax], al
    DB 000h,000h ; 00003B86 add byte ptr [eax], al
    DB 000h,000h ; 00003B88 add byte ptr [eax], al
    DB 000h,000h ; 00003B8A add byte ptr [eax], al
    DB 000h,000h ; 00003B8C add byte ptr [eax], al
    DB 000h,000h ; 00003B8E add byte ptr [eax], al
    DB 000h,000h ; 00003B90 add byte ptr [eax], al
    DB 000h,000h ; 00003B92 add byte ptr [eax], al
    DB 000h,000h ; 00003B94 add byte ptr [eax], al
    DB 000h,000h ; 00003B96 add byte ptr [eax], al
    DB 000h,000h ; 00003B98 add byte ptr [eax], al
    DB 000h,000h ; 00003B9A add byte ptr [eax], al
    DB 000h,000h ; 00003B9C add byte ptr [eax], al
    DB 000h,000h ; 00003B9E add byte ptr [eax], al
    DB 000h,000h ; 00003BA0 add byte ptr [eax], al
    DB 000h,000h ; 00003BA2 add byte ptr [eax], al
    DB 000h,000h ; 00003BA4 add byte ptr [eax], al
    DB 000h,000h ; 00003BA6 add byte ptr [eax], al
    DB 000h,000h ; 00003BA8 add byte ptr [eax], al
    DB 000h,000h ; 00003BAA add byte ptr [eax], al
    DB 000h,000h ; 00003BAC add byte ptr [eax], al
    DB 000h,000h ; 00003BAE add byte ptr [eax], al
    DB 000h,000h ; 00003BB0 add byte ptr [eax], al
    DB 000h,000h ; 00003BB2 add byte ptr [eax], al
    DB 000h,000h ; 00003BB4 add byte ptr [eax], al
    DB 000h,000h ; 00003BB6 add byte ptr [eax], al
    DB 000h,000h ; 00003BB8 add byte ptr [eax], al
    DB 000h,000h ; 00003BBA add byte ptr [eax], al
    DB 000h,000h ; 00003BBC add byte ptr [eax], al
    DB 000h,000h ; 00003BBE add byte ptr [eax], al
    DB 000h,000h ; 00003BC0 add byte ptr [eax], al
    DB 000h,000h ; 00003BC2 add byte ptr [eax], al
    DB 000h,000h ; 00003BC4 add byte ptr [eax], al
    DB 000h,000h ; 00003BC6 add byte ptr [eax], al
    DB 000h,000h ; 00003BC8 add byte ptr [eax], al
    DB 000h,000h ; 00003BCA add byte ptr [eax], al
    DB 000h,000h ; 00003BCC add byte ptr [eax], al
    DB 000h,000h ; 00003BCE add byte ptr [eax], al
    DB 000h,000h ; 00003BD0 add byte ptr [eax], al
    DB 000h,000h ; 00003BD2 add byte ptr [eax], al
    DB 000h,000h ; 00003BD4 add byte ptr [eax], al
    DB 000h,000h ; 00003BD6 add byte ptr [eax], al
    DB 000h,000h ; 00003BD8 add byte ptr [eax], al
    DB 000h,000h ; 00003BDA add byte ptr [eax], al
    DB 000h,000h ; 00003BDC add byte ptr [eax], al
    DB 000h,000h ; 00003BDE add byte ptr [eax], al
    DB 000h,000h ; 00003BE0 add byte ptr [eax], al
    DB 000h,000h ; 00003BE2 add byte ptr [eax], al
    DB 000h,000h ; 00003BE4 add byte ptr [eax], al
    DB 000h,000h ; 00003BE6 add byte ptr [eax], al
    DB 000h,000h ; 00003BE8 add byte ptr [eax], al
    DB 000h,000h ; 00003BEA add byte ptr [eax], al
    DB 000h,000h ; 00003BEC add byte ptr [eax], al
    DB 000h,000h ; 00003BEE add byte ptr [eax], al
    DB 000h,000h ; 00003BF0 add byte ptr [eax], al
    DB 000h,000h ; 00003BF2 add byte ptr [eax], al
    DB 000h,000h ; 00003BF4 add byte ptr [eax], al
    DB 000h,000h ; 00003BF6 add byte ptr [eax], al
    DB 000h,000h ; 00003BF8 add byte ptr [eax], al
    DB 000h,000h ; 00003BFA add byte ptr [eax], al
    DB 000h,000h ; 00003BFC add byte ptr [eax], al
    DB 000h,000h ; 00003BFE add byte ptr [eax], al
END

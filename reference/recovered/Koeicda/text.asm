; Recovered x86 instruction source for Koeicda.dll.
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
    DB 083h,0ECh,054h ; 00001010 sub esp, 0x54
    DB 08Dh,044h,024h,010h ; 00001013 lea eax, [esp + 0x10]
    DB 050h ; 00001017 push eax
    DB 0FFh,015h,008h,060h,000h,010h ; 00001018 call dword ptr [0x10006008]
    DB 08Bh,044h,024h,05Ch ; 0000101E mov eax, dword ptr [esp + 0x5c]
    DB 08Dh,00Ch,024h ; 00001022 lea ecx, [esp]
    DB 051h ; 00001025 push ecx
    DB 08Bh,04Ch,024h,05Ch ; 00001026 mov ecx, dword ptr [esp + 0x5c]
    DB 08Dh,054h,024h,014h ; 0000102A lea edx, [esp + 0x14]
    DB 052h ; 0000102E push edx
    DB 06Ah,000h ; 0000102F push 0
    DB 06Ah,000h ; 00001031 push 0
    DB 06Ah,000h ; 00001033 push 0
    DB 06Ah,000h ; 00001035 push 0
    DB 06Ah,000h ; 00001037 push 0
    DB 06Ah,000h ; 00001039 push 0
    DB 050h ; 0000103B push eax
    DB 051h ; 0000103C push ecx
    DB 066h,0C7h,044h,024h,068h,000h,000h ; 0000103D mov word ptr [esp + 0x68], 0
    DB 0FFh,015h,004h,060h,000h,010h ; 00001044 call dword ptr [0x10006004]
    DB 085h,0C0h ; 0000104A test eax, eax
    DB 075h,006h ; 0000104C jne 0x1054
    DB 032h,0C0h ; 0000104E xor al, al
    DB 083h,0C4h,054h ; 00001050 add esp, 0x54
    DB 0C3h ; 00001053 ret
    DB 08Bh,014h,024h ; 00001054 mov edx, dword ptr [esp]
    DB 056h ; 00001057 push esi
    DB 06Ah,0FFh ; 00001058 push -1
    DB 052h ; 0000105A push edx
    DB 0FFh,015h,0F4h,060h,000h,010h ; 0000105B call dword ptr [0x100060f4]
    DB 08Bh,044h,024h,008h ; 00001061 mov eax, dword ptr [esp + 8]
    DB 08Bh,035h,000h,060h,000h,010h ; 00001065 mov esi, dword ptr [0x10006000]
    DB 050h ; 0000106B push eax
    DB 0FFh,0D6h ; 0000106C call esi
    DB 08Bh,04Ch,024h,004h ; 0000106E mov ecx, dword ptr [esp + 4]
    DB 051h ; 00001072 push ecx
    DB 0FFh,0D6h ; 00001073 call esi
    DB 0B0h,001h ; 00001075 mov al, 1
    DB 05Eh ; 00001077 pop esi
    DB 083h,0C4h,054h ; 00001078 add esp, 0x54
    DB 0C3h ; 0000107B ret
    DB 0CCh ; 0000107C int3
    DB 0CCh ; 0000107D int3
    DB 0CCh ; 0000107E int3
    DB 0CCh ; 0000107F int3
    DB 0A1h,004h,089h,000h,010h ; 00001080 mov eax, dword ptr [0x10008904]
    DB 085h,0C0h ; 00001085 test eax, eax
    DB 075h,062h ; 00001087 jne 0x10eb
    DB 056h ; 00001089 push esi
    DB 08Bh,035h,0F0h,060h,000h,010h ; 0000108A mov esi, dword ptr [0x100060f0]
    DB 068h,050h,061h,000h,010h ; 00001090 push 0x10006150
    DB 068h,03Ch,061h,000h,010h ; 00001095 push 0x1000613c
    DB 0FFh,0D6h ; 0000109A call esi
    DB 085h,0C0h ; 0000109C test eax, eax
    DB 0A3h,004h,089h,000h,010h ; 0000109E mov dword ptr [0x10008904], eax
    DB 075h,045h ; 000010A3 jne 0x10ea
    DB 0A1h,030h,080h,000h,010h ; 000010A5 mov eax, dword ptr [0x10008030]
    DB 085h,0C0h ; 000010AA test eax, eax
    DB 074h,030h ; 000010AC je 0x10de
    DB 06Ah,000h ; 000010AE push 0
    DB 068h,030h,061h,000h,010h ; 000010B0 push 0x10006130
    DB 0E8h,056h,0FFh,0FFh,0FFh ; 000010B5 call 0x1010
    DB 083h,0C4h,008h ; 000010BA add esp, 8
    DB 084h,0C0h ; 000010BD test al, al
    DB 074h,01Dh ; 000010BF je 0x10de
    DB 068h,050h,061h,000h,010h ; 000010C1 push 0x10006150
    DB 068h,01Ch,061h,000h,010h ; 000010C6 push 0x1000611c
    DB 0C7h,005h,030h,080h,000h,010h,000h,000h,000h,000h ; 000010CB mov dword ptr [0x10008030], 0
    DB 0FFh,0D6h ; 000010D5 call esi
    DB 0A3h,004h,089h,000h,010h ; 000010D7 mov dword ptr [0x10008904], eax
    DB 05Eh ; 000010DC pop esi
    DB 0C3h ; 000010DD ret
    DB 0C7h,005h,030h,080h,000h,010h,000h,000h,000h,000h ; 000010DE mov dword ptr [0x10008030], 0
    DB 033h,0C0h ; 000010E8 xor eax, eax
    DB 05Eh ; 000010EA pop esi
    DB 0C3h ; 000010EB ret
    DB 0CCh ; 000010EC int3
    DB 0CCh ; 000010ED int3
    DB 0CCh ; 000010EE int3
    DB 0CCh ; 000010EF int3
    DB 0E8h,08Bh,0FFh,0FFh,0FFh ; 000010F0 call 0x1080
    DB 085h,0C0h ; 000010F5 test eax, eax
    DB 074h,010h ; 000010F7 je 0x1109
    DB 06Ah,000h ; 000010F9 push 0
    DB 06Ah,000h ; 000010FB push 0
    DB 068h,082h,019h,000h,000h ; 000010FD push 0x1982
    DB 050h ; 00001102 push eax
    DB 0FFh,015h,0F8h,060h,000h,010h ; 00001103 call dword ptr [0x100060f8]
    DB 0B8h,001h,000h,000h,000h ; 00001109 mov eax, 1
    DB 0C3h ; 0000110E ret
    DB 0CCh ; 0000110F int3
    DB 0E8h,06Bh,0FFh,0FFh,0FFh ; 00001110 call 0x1080
    DB 085h,0C0h ; 00001115 test eax, eax
    DB 074h,013h ; 00001117 je 0x112c
    DB 08Bh,04Ch,024h,008h ; 00001119 mov ecx, dword ptr [esp + 8]
    DB 06Ah,000h ; 0000111D push 0
    DB 051h ; 0000111F push ecx
    DB 068h,079h,019h,000h,000h ; 00001120 push 0x1979
    DB 050h ; 00001125 push eax
    DB 0FFh,015h,0F8h,060h,000h,010h ; 00001126 call dword ptr [0x100060f8]
    DB 0B8h,001h,000h,000h,000h ; 0000112C mov eax, 1
    DB 0C3h ; 00001131 ret
    DB 0CCh ; 00001132 int3
    DB 0CCh ; 00001133 int3
    DB 0CCh ; 00001134 int3
    DB 0CCh ; 00001135 int3
    DB 0CCh ; 00001136 int3
    DB 0CCh ; 00001137 int3
    DB 0CCh ; 00001138 int3
    DB 0CCh ; 00001139 int3
    DB 0CCh ; 0000113A int3
    DB 0CCh ; 0000113B int3
    DB 0CCh ; 0000113C int3
    DB 0CCh ; 0000113D int3
    DB 0CCh ; 0000113E int3
    DB 0CCh ; 0000113F int3
    DB 0E8h,03Bh,0FFh,0FFh,0FFh ; 00001140 call 0x1080
    DB 085h,0C0h ; 00001145 test eax, eax
    DB 074h,010h ; 00001147 je 0x1159
    DB 06Ah,000h ; 00001149 push 0
    DB 06Ah,000h ; 0000114B push 0
    DB 068h,083h,019h,000h,000h ; 0000114D push 0x1983
    DB 050h ; 00001152 push eax
    DB 0FFh,015h,0F8h,060h,000h,010h ; 00001153 call dword ptr [0x100060f8]
    DB 0B8h,001h,000h,000h,000h ; 00001159 mov eax, 1
    DB 0C3h ; 0000115E ret
    DB 0CCh ; 0000115F int3
    DB 0E8h,01Bh,0FFh,0FFh,0FFh ; 00001160 call 0x1080
    DB 085h,0C0h ; 00001165 test eax, eax
    DB 074h,010h ; 00001167 je 0x1179
    DB 06Ah,000h ; 00001169 push 0
    DB 06Ah,000h ; 0000116B push 0
    DB 068h,080h,019h,000h,000h ; 0000116D push 0x1980
    DB 050h ; 00001172 push eax
    DB 0FFh,015h,0F8h,060h,000h,010h ; 00001173 call dword ptr [0x100060f8]
    DB 0B8h,001h,000h,000h,000h ; 00001179 mov eax, 1
    DB 0C3h ; 0000117E ret
    DB 0CCh ; 0000117F int3
    DB 0B8h,001h,000h,000h,000h ; 00001180 mov eax, 1
    DB 0C3h ; 00001185 ret
    DB 055h ; 00001186 push ebp
    DB 08Bh,0ECh ; 00001187 mov ebp, esp
    DB 08Bh,045h,00Ch ; 00001189 mov eax, dword ptr [ebp + 0xc]
    DB 083h,0F8h,001h ; 0000118C cmp eax, 1
    DB 056h ; 0000118F push esi
    DB 00Fh,085h,0E0h,000h,000h,000h ; 00001190 jne 0x1276
    DB 0B8h,094h,000h,000h,000h ; 00001196 mov eax, 0x94
    DB 0E8h,020h,010h,000h,000h ; 0000119B call 0x21c0
    DB 08Bh,0F4h ; 000011A0 mov esi, esp
    DB 056h ; 000011A2 push esi
    DB 0C7h,006h,094h,000h,000h,000h ; 000011A3 mov dword ptr [esi], 0x94
    DB 0FFh,015h,018h,060h,000h,010h ; 000011A9 call dword ptr [0x10006018]
    DB 085h,0C0h ; 000011AF test eax, eax
    DB 00Fh,084h,034h,001h,000h,000h ; 000011B1 je 0x12eb
    DB 08Bh,04Eh,010h ; 000011B7 mov ecx, dword ptr [esi + 0x10]
    DB 089h,00Dh,020h,089h,000h,010h ; 000011BA mov dword ptr [0x10008920], ecx
    DB 08Bh,046h,004h ; 000011C0 mov eax, dword ptr [esi + 4]
    DB 0A3h,02Ch,089h,000h,010h ; 000011C3 mov dword ptr [0x1000892c], eax
    DB 08Bh,056h,008h ; 000011C8 mov edx, dword ptr [esi + 8]
    DB 089h,015h,030h,089h,000h,010h ; 000011CB mov dword ptr [0x10008930], edx
    DB 08Bh,076h,00Ch ; 000011D1 mov esi, dword ptr [esi + 0xc]
    DB 081h,0E6h,0FFh,07Fh,000h,000h ; 000011D4 and esi, 0x7fff
    DB 083h,0F9h,002h ; 000011DA cmp ecx, 2
    DB 089h,035h,024h,089h,000h,010h ; 000011DD mov dword ptr [0x10008924], esi
    DB 074h,00Ch ; 000011E3 je 0x11f1
    DB 081h,0CEh,000h,080h,000h,000h ; 000011E5 or esi, 0x8000
    DB 089h,035h,024h,089h,000h,010h ; 000011EB mov dword ptr [0x10008924], esi
    DB 0C1h,0E0h,008h ; 000011F1 shl eax, 8
    DB 003h,0C2h ; 000011F4 add eax, edx
    DB 06Ah,001h ; 000011F6 push 1
    DB 0A3h,028h,089h,000h,010h ; 000011F8 mov dword ptr [0x10008928], eax
    DB 0E8h,0E1h,00Eh,000h,000h ; 000011FD call 0x20e3
    DB 085h,0C0h ; 00001202 test eax, eax
    DB 059h ; 00001204 pop ecx
    DB 00Fh,084h,0E0h,000h,000h,000h ; 00001205 je 0x12eb
    DB 0E8h,0D5h,005h,000h,000h ; 0000120B call 0x17e5
    DB 085h,0C0h ; 00001210 test eax, eax
    DB 075h,00Ah ; 00001212 jne 0x121e
    DB 0E8h,01Bh,00Fh,000h,000h ; 00001214 call 0x2134
    DB 0E9h,0CDh,000h,000h,000h ; 00001219 jmp 0x12eb
    DB 0E8h,01Eh,00Eh,000h,000h ; 0000121E call 0x2041
    DB 0FFh,015h,014h,060h,000h,010h ; 00001223 call dword ptr [0x10006014]
    DB 0A3h,034h,091h,000h,010h ; 00001229 mov dword ptr [0x10009134], eax
    DB 0E8h,0ECh,00Ch,000h,000h ; 0000122E call 0x1f1f
    DB 0A3h,00Ch,089h,000h,010h ; 00001233 mov dword ptr [0x1000890c], eax
    DB 0E8h,0C3h,007h,000h,000h ; 00001238 call 0x1a00
    DB 085h,0C0h ; 0000123D test eax, eax
    DB 07Ch,02Eh ; 0000123F jl 0x126f
    DB 0E8h,037h,00Ch,000h,000h ; 00001241 call 0x1e7d
    DB 085h,0C0h ; 00001246 test eax, eax
    DB 07Ch,020h ; 00001248 jl 0x126a
    DB 0E8h,0FBh,009h,000h,000h ; 0000124A call 0x1c4a
    DB 085h,0C0h ; 0000124F test eax, eax
    DB 07Ch,017h ; 00001251 jl 0x126a
    DB 06Ah,000h ; 00001253 push 0
    DB 0E8h,01Eh,002h,000h,000h ; 00001255 call 0x1478
    DB 085h,0C0h ; 0000125A test eax, eax
    DB 059h ; 0000125C pop ecx
    DB 075h,00Bh ; 0000125D jne 0x126a
    DB 0FFh,005h,008h,089h,000h,010h ; 0000125F inc dword ptr [0x10008908]
    DB 0E9h,092h,000h,000h,000h ; 00001265 jmp 0x12fc
    DB 0E8h,08Fh,009h,000h,000h ; 0000126A call 0x1bfe
    DB 0E8h,05Ah,003h,000h,000h ; 0000126F call 0x15ce
    DB 0EBh,09Eh ; 00001274 jmp 0x1214
    DB 085h,0C0h ; 00001276 test eax, eax
    DB 075h,02Ch ; 00001278 jne 0x12a6
    DB 039h,005h,008h,089h,000h,010h ; 0000127A cmp dword ptr [0x10008908], eax
    DB 07Eh,069h ; 00001280 jle 0x12eb
    DB 0FFh,00Dh,008h,089h,000h,010h ; 00001282 dec dword ptr [0x10008908]
    DB 039h,005h,05Ch,089h,000h,010h ; 00001288 cmp dword ptr [0x1000895c], eax
    DB 075h,005h ; 0000128E jne 0x1295
    DB 0E8h,021h,003h,000h,000h ; 00001290 call 0x15b6
    DB 0E8h,064h,009h,000h,000h ; 00001295 call 0x1bfe
    DB 0E8h,02Fh,003h,000h,000h ; 0000129A call 0x15ce
    DB 0E8h,090h,00Eh,000h,000h ; 0000129F call 0x2134
    DB 0EBh,056h ; 000012A4 jmp 0x12fc
    DB 083h,0F8h,002h ; 000012A6 cmp eax, 2
    DB 075h,044h ; 000012A9 jne 0x12ef
    DB 068h,08Ch,000h,000h,000h ; 000012AB push 0x8c
    DB 06Ah,001h ; 000012B0 push 1
    DB 0E8h,08Eh,006h,000h,000h ; 000012B2 call 0x1945
    DB 08Bh,0F0h ; 000012B7 mov esi, eax
    DB 085h,0F6h ; 000012B9 test esi, esi
    DB 059h ; 000012BB pop ecx
    DB 059h ; 000012BC pop ecx
    DB 074h,02Ch ; 000012BD je 0x12eb
    DB 056h ; 000012BF push esi
    DB 0FFh,035h,038h,080h,000h,010h ; 000012C0 push dword ptr [0x10008038]
    DB 0FFh,015h,06Ch,089h,000h,010h ; 000012C6 call dword ptr [0x1000896c]
    DB 085h,0C0h ; 000012CC test eax, eax
    DB 056h ; 000012CE push esi
    DB 074h,014h ; 000012CF je 0x12e5
    DB 0E8h,015h,003h,000h,000h ; 000012D1 call 0x15eb
    DB 059h ; 000012D6 pop ecx
    DB 0FFh,015h,010h,060h,000h,010h ; 000012D7 call dword ptr [0x10006010]
    DB 083h,04Eh,004h,0FFh ; 000012DD or dword ptr [esi + 4], 0xffffffff
    DB 089h,006h ; 000012E1 mov dword ptr [esi], eax
    DB 0EBh,017h ; 000012E3 jmp 0x12fc
    DB 0E8h,0EAh,005h,000h,000h ; 000012E5 call 0x18d4
    DB 059h ; 000012EA pop ecx
    DB 033h,0C0h ; 000012EB xor eax, eax
    DB 0EBh,010h ; 000012ED jmp 0x12ff
    DB 083h,0F8h,003h ; 000012EF cmp eax, 3
    DB 075h,008h ; 000012F2 jne 0x12fc
    DB 06Ah,000h ; 000012F4 push 0
    DB 0E8h,0BBh,004h,000h,000h ; 000012F6 call 0x17b6
    DB 059h ; 000012FB pop ecx
    DB 033h,0C0h ; 000012FC xor eax, eax
    DB 040h ; 000012FE inc eax
    DB 08Dh,065h,0FCh ; 000012FF lea esp, [ebp - 4]
    DB 05Eh ; 00001302 pop esi
    DB 05Dh ; 00001303 pop ebp
    DB 0C2h,00Ch,000h ; 00001304 ret 0xc
    DB 06Ah,00Ch ; 00001307 push 0xc
    DB 068h,058h,061h,000h,010h ; 00001309 push 0x10006158
    DB 0E8h,069h,010h,000h,000h ; 0000130E call 0x237c
    DB 033h,0C0h ; 00001313 xor eax, eax
    DB 040h ; 00001315 inc eax
    DB 089h,045h,0E4h ; 00001316 mov dword ptr [ebp - 0x1c], eax
    DB 08Bh,075h,00Ch ; 00001319 mov esi, dword ptr [ebp + 0xc]
    DB 033h,0FFh ; 0000131C xor edi, edi
    DB 03Bh,0F7h ; 0000131E cmp esi, edi
    DB 075h,00Ch ; 00001320 jne 0x132e
    DB 039h,03Dh,008h,089h,000h,010h ; 00001322 cmp dword ptr [0x10008908], edi
    DB 00Fh,084h,0B3h,000h,000h,000h ; 00001328 je 0x13e1
    DB 089h,07Dh,0FCh ; 0000132E mov dword ptr [ebp - 4], edi
    DB 03Bh,0F0h ; 00001331 cmp esi, eax
    DB 074h,005h ; 00001333 je 0x133a
    DB 083h,0FEh,002h ; 00001335 cmp esi, 2
    DB 075h,031h ; 00001338 jne 0x136b
    DB 0A1h,038h,091h,000h,010h ; 0000133A mov eax, dword ptr [0x10009138]
    DB 03Bh,0C7h ; 0000133F cmp eax, edi
    DB 074h,00Ch ; 00001341 je 0x134f
    DB 0FFh,075h,010h ; 00001343 push dword ptr [ebp + 0x10]
    DB 056h ; 00001346 push esi
    DB 0FFh,075h,008h ; 00001347 push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 0000134A call eax
    DB 089h,045h,0E4h ; 0000134C mov dword ptr [ebp - 0x1c], eax
    DB 039h,07Dh,0E4h ; 0000134F cmp dword ptr [ebp - 0x1c], edi
    DB 00Fh,084h,085h,000h,000h,000h ; 00001352 je 0x13dd
    DB 0FFh,075h,010h ; 00001358 push dword ptr [ebp + 0x10]
    DB 056h ; 0000135B push esi
    DB 0FFh,075h,008h ; 0000135C push dword ptr [ebp + 8]
    DB 0E8h,022h,0FEh,0FFh,0FFh ; 0000135F call 0x1186
    DB 089h,045h,0E4h ; 00001364 mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C7h ; 00001367 cmp eax, edi
    DB 074h,072h ; 00001369 je 0x13dd
    DB 08Bh,05Dh,010h ; 0000136B mov ebx, dword ptr [ebp + 0x10]
    DB 053h ; 0000136E push ebx
    DB 056h ; 0000136F push esi
    DB 0FFh,075h,008h ; 00001370 push dword ptr [ebp + 8]
    DB 0E8h,088h,0FCh,0FFh,0FFh ; 00001373 call 0x1000
    DB 089h,045h,0E4h ; 00001378 mov dword ptr [ebp - 0x1c], eax
    DB 083h,0FEh,001h ; 0000137B cmp esi, 1
    DB 075h,00Eh ; 0000137E jne 0x138e
    DB 03Bh,0C7h ; 00001380 cmp eax, edi
    DB 075h,00Ah ; 00001382 jne 0x138e
    DB 053h ; 00001384 push ebx
    DB 057h ; 00001385 push edi
    DB 0FFh,075h,008h ; 00001386 push dword ptr [ebp + 8]
    DB 0E8h,0F8h,0FDh,0FFh,0FFh ; 00001389 call 0x1186
    DB 03Bh,0F7h ; 0000138E cmp esi, edi
    DB 074h,005h ; 00001390 je 0x1397
    DB 083h,0FEh,003h ; 00001392 cmp esi, 3
    DB 075h,029h ; 00001395 jne 0x13c0
    DB 053h ; 00001397 push ebx
    DB 056h ; 00001398 push esi
    DB 0FFh,075h,008h ; 00001399 push dword ptr [ebp + 8]
    DB 0E8h,0E5h,0FDh,0FFh,0FFh ; 0000139C call 0x1186
    DB 085h,0C0h ; 000013A1 test eax, eax
    DB 075h,003h ; 000013A3 jne 0x13a8
    DB 089h,07Dh,0E4h ; 000013A5 mov dword ptr [ebp - 0x1c], edi
    DB 039h,07Dh,0E4h ; 000013A8 cmp dword ptr [ebp - 0x1c], edi
    DB 074h,013h ; 000013AB je 0x13c0
    DB 0A1h,038h,091h,000h,010h ; 000013AD mov eax, dword ptr [0x10009138]
    DB 03Bh,0C7h ; 000013B2 cmp eax, edi
    DB 074h,00Ah ; 000013B4 je 0x13c0
    DB 053h ; 000013B6 push ebx
    DB 056h ; 000013B7 push esi
    DB 0FFh,075h,008h ; 000013B8 push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 000013BB call eax
    DB 089h,045h,0E4h ; 000013BD mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 000013C0 or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,045h,0E4h ; 000013C4 mov eax, dword ptr [ebp - 0x1c]
    DB 0EBh,01Ah ; 000013C7 jmp 0x13e3
    DB 08Bh,045h,0ECh ; 000013C9 mov eax, dword ptr [ebp - 0x14]
    DB 08Bh,008h ; 000013CC mov ecx, dword ptr [eax]
    DB 08Bh,009h ; 000013CE mov ecx, dword ptr [ecx]
    DB 050h ; 000013D0 push eax
    DB 051h ; 000013D1 push ecx
    DB 0E8h,08Ah,00Fh,000h,000h ; 000013D2 call 0x2361
    DB 059h ; 000013D7 pop ecx
    DB 059h ; 000013D8 pop ecx
    DB 0C3h ; 000013D9 ret
    DB 08Bh,065h,0E8h ; 000013DA mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 000013DD or dword ptr [ebp - 4], 0xffffffff
    DB 033h,0C0h ; 000013E1 xor eax, eax
    DB 0E8h,0CFh,00Fh,000h,000h ; 000013E3 call 0x23b7
    DB 0C2h,00Ch,000h ; 000013E8 ret 0xc
    DB 0A1h,014h,089h,000h,010h ; 000013EB mov eax, dword ptr [0x10008914]
    DB 083h,0F8h,001h ; 000013F0 cmp eax, 1
    DB 074h,00Dh ; 000013F3 je 0x1402
    DB 085h,0C0h ; 000013F5 test eax, eax
    DB 075h,00Eh ; 000013F7 jne 0x1407
    DB 083h,03Dh,018h,089h,000h,010h,001h ; 000013F9 cmp dword ptr [0x10008918], 1
    DB 075h,005h ; 00001400 jne 0x1407
    DB 0E8h,041h,012h,000h,000h ; 00001402 call 0x2648
    DB 0FFh,074h,024h,004h ; 00001407 push dword ptr [esp + 4]
    DB 0E8h,0C1h,010h,000h,000h ; 0000140B call 0x24d1
    DB 068h,0FFh,000h,000h,000h ; 00001410 push 0xff
    DB 0FFh,015h,034h,080h,000h,010h ; 00001415 call dword ptr [0x10008034]
    DB 059h ; 0000141B pop ecx
    DB 059h ; 0000141C pop ecx
    DB 0C3h ; 0000141D ret
    DB 068h,074h,061h,000h,010h ; 0000141E push 0x10006174
    DB 0FFh,015h,024h,060h,000h,010h ; 00001423 call dword ptr [0x10006024]
    DB 085h,0C0h ; 00001429 test eax, eax
    DB 074h,016h ; 0000142B je 0x1443
    DB 068h,064h,061h,000h,010h ; 0000142D push 0x10006164
    DB 050h ; 00001432 push eax
    DB 0FFh,015h,020h,060h,000h,010h ; 00001433 call dword ptr [0x10006020]
    DB 085h,0C0h ; 00001439 test eax, eax
    DB 074h,006h ; 0000143B je 0x1443
    DB 0FFh,074h,024h,004h ; 0000143D push dword ptr [esp + 4]
    DB 0FFh,0D0h ; 00001441 call eax
    DB 0FFh,074h,024h,004h ; 00001443 push dword ptr [esp + 4]
    DB 0FFh,015h,01Ch,060h,000h,010h ; 00001447 call dword ptr [0x1000601c]
    DB 0CCh ; 0000144D int3
    DB 06Ah,008h ; 0000144E push 8
    DB 0E8h,07Fh,013h,000h,000h ; 00001450 call 0x27d4
    DB 059h ; 00001455 pop ecx
    DB 0C3h ; 00001456 ret
    DB 06Ah,008h ; 00001457 push 8
    DB 0E8h,0C1h,012h,000h,000h ; 00001459 call 0x271f
    DB 059h ; 0000145E pop ecx
    DB 0C3h ; 0000145F ret
    DB 056h ; 00001460 push esi
    DB 08Bh,0F0h ; 00001461 mov esi, eax
    DB 0EBh,00Bh ; 00001463 jmp 0x1470
    DB 08Bh,006h ; 00001465 mov eax, dword ptr [esi]
    DB 085h,0C0h ; 00001467 test eax, eax
    DB 074h,002h ; 00001469 je 0x146d
    DB 0FFh,0D0h ; 0000146B call eax
    DB 083h,0C6h,004h ; 0000146D add esi, 4
    DB 03Bh,074h,024h,008h ; 00001470 cmp esi, dword ptr [esp + 8]
    DB 072h,0EFh ; 00001474 jb 0x1465
    DB 05Eh ; 00001476 pop esi
    DB 0C3h ; 00001477 ret
    DB 0A1h,030h,091h,000h,010h ; 00001478 mov eax, dword ptr [0x10009130]
    DB 085h,0C0h ; 0000147D test eax, eax
    DB 074h,007h ; 0000147F je 0x1488
    DB 0FFh,074h,024h,004h ; 00001481 push dword ptr [esp + 4]
    DB 0FFh,0D0h ; 00001485 call eax
    DB 059h ; 00001487 pop ecx
    DB 056h ; 00001488 push esi
    DB 057h ; 00001489 push edi
    DB 0B9h,00Ch,080h,000h,010h ; 0000148A mov ecx, 0x1000800c
    DB 0BFh,018h,080h,000h,010h ; 0000148F mov edi, 0x10008018
    DB 033h,0C0h ; 00001494 xor eax, eax
    DB 03Bh,0CFh ; 00001496 cmp ecx, edi
    DB 08Bh,0F1h ; 00001498 mov esi, ecx
    DB 073h,017h ; 0000149A jae 0x14b3
    DB 085h,0C0h ; 0000149C test eax, eax
    DB 075h,03Fh ; 0000149E jne 0x14df
    DB 08Bh,00Eh ; 000014A0 mov ecx, dword ptr [esi]
    DB 085h,0C9h ; 000014A2 test ecx, ecx
    DB 074h,002h ; 000014A4 je 0x14a8
    DB 0FFh,0D1h ; 000014A6 call ecx
    DB 083h,0C6h,004h ; 000014A8 add esi, 4
    DB 03Bh,0F7h ; 000014AB cmp esi, edi
    DB 072h,0EDh ; 000014AD jb 0x149c
    DB 085h,0C0h ; 000014AF test eax, eax
    DB 075h,02Ch ; 000014B1 jne 0x14df
    DB 068h,085h,020h,000h,010h ; 000014B3 push 0x10002085
    DB 0E8h,028h,014h,000h,000h ; 000014B8 call 0x28e5
    DB 0BEh,000h,080h,000h,010h ; 000014BD mov esi, 0x10008000
    DB 08Bh,0C6h ; 000014C2 mov eax, esi
    DB 0BFh,008h,080h,000h,010h ; 000014C4 mov edi, 0x10008008
    DB 03Bh,0C7h ; 000014C9 cmp eax, edi
    DB 059h ; 000014CB pop ecx
    DB 073h,00Fh ; 000014CC jae 0x14dd
    DB 08Bh,006h ; 000014CE mov eax, dword ptr [esi]
    DB 085h,0C0h ; 000014D0 test eax, eax
    DB 074h,002h ; 000014D2 je 0x14d6
    DB 0FFh,0D0h ; 000014D4 call eax
    DB 083h,0C6h,004h ; 000014D6 add esi, 4
    DB 03Bh,0F7h ; 000014D9 cmp esi, edi
    DB 072h,0F1h ; 000014DB jb 0x14ce
    DB 033h,0C0h ; 000014DD xor eax, eax
    DB 05Fh ; 000014DF pop edi
    DB 05Eh ; 000014E0 pop esi
    DB 0C3h ; 000014E1 ret
    DB 06Ah,008h ; 000014E2 push 8
    DB 068h,080h,061h,000h,010h ; 000014E4 push 0x10006180
    DB 0E8h,08Eh,00Eh,000h,000h ; 000014E9 call 0x237c
    DB 06Ah,008h ; 000014EE push 8
    DB 0E8h,0DFh,012h,000h,000h ; 000014F0 call 0x27d4
    DB 059h ; 000014F5 pop ecx
    DB 033h,0FFh ; 000014F6 xor edi, edi
    DB 089h,07Dh,0FCh ; 000014F8 mov dword ptr [ebp - 4], edi
    DB 033h,0F6h ; 000014FB xor esi, esi
    DB 046h ; 000014FD inc esi
    DB 039h,035h,060h,089h,000h,010h ; 000014FE cmp dword ptr [0x10008960], esi
    DB 075h,010h ; 00001504 jne 0x1516
    DB 0FFh,075h,008h ; 00001506 push dword ptr [ebp + 8]
    DB 0FFh,015h,02Ch,060h,000h,010h ; 00001509 call dword ptr [0x1000602c]
    DB 050h ; 0000150F push eax
    DB 0FFh,015h,028h,060h,000h,010h ; 00001510 call dword ptr [0x10006028]
    DB 089h,035h,05Ch,089h,000h,010h ; 00001516 mov dword ptr [0x1000895c], esi
    DB 08Ah,045h,010h ; 0000151C mov al, byte ptr [ebp + 0x10]
    DB 0A2h,058h,089h,000h,010h ; 0000151F mov byte ptr [0x10008958], al
    DB 039h,07Dh,00Ch ; 00001524 cmp dword ptr [ebp + 0xc], edi
    DB 075h,037h ; 00001527 jne 0x1560
    DB 039h,03Dh,028h,091h,000h,010h ; 00001529 cmp dword ptr [0x10009128], edi
    DB 074h,01Fh ; 0000152F je 0x1550
    DB 0A1h,024h,091h,000h,010h ; 00001531 mov eax, dword ptr [0x10009124]
    DB 083h,0E8h,004h ; 00001536 sub eax, 4
    DB 0A3h,024h,091h,000h,010h ; 00001539 mov dword ptr [0x10009124], eax
    DB 03Bh,005h,028h,091h,000h,010h ; 0000153E cmp eax, dword ptr [0x10009128]
    DB 072h,00Ah ; 00001544 jb 0x1550
    DB 08Bh,000h ; 00001546 mov eax, dword ptr [eax]
    DB 03Bh,0C7h ; 00001548 cmp eax, edi
    DB 074h,0E5h ; 0000154A je 0x1531
    DB 0FFh,0D0h ; 0000154C call eax
    DB 0EBh,0E1h ; 0000154E jmp 0x1531
    DB 068h,020h,080h,000h,010h ; 00001550 push 0x10008020
    DB 0B8h,01Ch,080h,000h,010h ; 00001555 mov eax, 0x1000801c
    DB 0E8h,001h,0FFh,0FFh,0FFh ; 0000155A call 0x1460
    DB 059h ; 0000155F pop ecx
    DB 068h,028h,080h,000h,010h ; 00001560 push 0x10008028
    DB 0B8h,024h,080h,000h,010h ; 00001565 mov eax, 0x10008024
    DB 0E8h,0F1h,0FEh,0FFh,0FFh ; 0000156A call 0x1460
    DB 059h ; 0000156F pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00001570 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,018h,000h,000h,000h ; 00001574 call 0x1591
    DB 039h,07Dh,010h ; 00001579 cmp dword ptr [ebp + 0x10], edi
    DB 075h,021h ; 0000157C jne 0x159f
    DB 089h,035h,060h,089h,000h,010h ; 0000157E mov dword ptr [0x10008960], esi
    DB 0FFh,075h,008h ; 00001584 push dword ptr [ebp + 8]
    DB 0E8h,092h,0FEh,0FFh,0FFh ; 00001587 call 0x141e
    DB 033h,0FFh ; 0000158C xor edi, edi
    DB 033h,0F6h ; 0000158E xor esi, esi
    DB 046h ; 00001590 inc esi
    DB 039h,07Dh,010h ; 00001591 cmp dword ptr [ebp + 0x10], edi
    DB 074h,008h ; 00001594 je 0x159e
    DB 06Ah,008h ; 00001596 push 8
    DB 0E8h,082h,011h,000h,000h ; 00001598 call 0x271f
    DB 059h ; 0000159D pop ecx
    DB 0C3h ; 0000159E ret
    DB 0E8h,013h,00Eh,000h,000h ; 0000159F call 0x23b7
    DB 0C3h ; 000015A4 ret
    DB 06Ah,000h ; 000015A5 push 0
    DB 06Ah,001h ; 000015A7 push 1
    DB 0FFh,074h,024h,00Ch ; 000015A9 push dword ptr [esp + 0xc]
    DB 0E8h,030h,0FFh,0FFh,0FFh ; 000015AD call 0x14e2
    DB 083h,0C4h,00Ch ; 000015B2 add esp, 0xc
    DB 0C3h ; 000015B5 ret
    DB 06Ah,001h ; 000015B6 push 1
    DB 06Ah,000h ; 000015B8 push 0
    DB 06Ah,000h ; 000015BA push 0
    DB 0E8h,021h,0FFh,0FFh,0FFh ; 000015BC call 0x14e2
    DB 083h,0C4h,00Ch ; 000015C1 add esp, 0xc
    DB 0C3h ; 000015C4 ret
    DB 0FFh,015h,030h,060h,000h,010h ; 000015C5 call dword ptr [0x10006030]
    DB 0C2h,004h,000h ; 000015CB ret 4
    DB 0A1h,038h,080h,000h,010h ; 000015CE mov eax, dword ptr [0x10008038]
    DB 083h,0F8h,0FFh ; 000015D3 cmp eax, -1
    DB 074h,00Eh ; 000015D6 je 0x15e6
    DB 050h ; 000015D8 push eax
    DB 0FFh,015h,070h,089h,000h,010h ; 000015D9 call dword ptr [0x10008970]
    DB 083h,00Dh,038h,080h,000h,010h,0FFh ; 000015DF or dword ptr [0x10008038], 0xffffffff
    DB 0E9h,0DFh,010h,000h,000h ; 000015E6 jmp 0x26ca
    DB 08Bh,044h,024h,004h ; 000015EB mov eax, dword ptr [esp + 4]
    DB 0C7h,040h,054h,070h,080h,000h,010h ; 000015EF mov dword ptr [eax + 0x54], 0x10008070
    DB 0C7h,040h,014h,001h,000h,000h,000h ; 000015F6 mov dword ptr [eax + 0x14], 1
    DB 0C3h ; 000015FD ret
    DB 053h ; 000015FE push ebx
    DB 056h ; 000015FF push esi
    DB 0FFh,015h,038h,060h,000h,010h ; 00001600 call dword ptr [0x10006038]
    DB 0FFh,035h,038h,080h,000h,010h ; 00001606 push dword ptr [0x10008038]
    DB 08Bh,0D8h ; 0000160C mov ebx, eax
    DB 0FFh,015h,068h,089h,000h,010h ; 0000160E call dword ptr [0x10008968]
    DB 08Bh,0F0h ; 00001614 mov esi, eax
    DB 085h,0F6h ; 00001616 test esi, esi
    DB 075h,049h ; 00001618 jne 0x1663
    DB 068h,08Ch,000h,000h,000h ; 0000161A push 0x8c
    DB 06Ah,001h ; 0000161F push 1
    DB 0E8h,01Fh,003h,000h,000h ; 00001621 call 0x1945
    DB 08Bh,0F0h ; 00001626 mov esi, eax
    DB 085h,0F6h ; 00001628 test esi, esi
    DB 059h ; 0000162A pop ecx
    DB 059h ; 0000162B pop ecx
    DB 074h,02Dh ; 0000162C je 0x165b
    DB 056h ; 0000162E push esi
    DB 0FFh,035h,038h,080h,000h,010h ; 0000162F push dword ptr [0x10008038]
    DB 0FFh,015h,06Ch,089h,000h,010h ; 00001635 call dword ptr [0x1000896c]
    DB 085h,0C0h ; 0000163B test eax, eax
    DB 074h,01Ch ; 0000163D je 0x165b
    DB 0C7h,046h,054h,070h,080h,000h,010h ; 0000163F mov dword ptr [esi + 0x54], 0x10008070
    DB 0C7h,046h,014h,001h,000h,000h,000h ; 00001646 mov dword ptr [esi + 0x14], 1
    DB 0FFh,015h,010h,060h,000h,010h ; 0000164D call dword ptr [0x10006010]
    DB 083h,04Eh,004h,0FFh ; 00001653 or dword ptr [esi + 4], 0xffffffff
    DB 089h,006h ; 00001657 mov dword ptr [esi], eax
    DB 0EBh,008h ; 00001659 jmp 0x1663
    DB 06Ah,010h ; 0000165B push 0x10
    DB 0E8h,089h,0FDh,0FFh,0FFh ; 0000165D call 0x13eb
    DB 059h ; 00001662 pop ecx
    DB 053h ; 00001663 push ebx
    DB 0FFh,015h,034h,060h,000h,010h ; 00001664 call dword ptr [0x10006034]
    DB 08Bh,0C6h ; 0000166A mov eax, esi
    DB 05Eh ; 0000166C pop esi
    DB 05Bh ; 0000166D pop ebx
    DB 0C3h ; 0000166E ret
    DB 06Ah,010h ; 0000166F push 0x10
    DB 068h,090h,061h,000h,010h ; 00001671 push 0x10006190
    DB 0E8h,001h,00Dh,000h,000h ; 00001676 call 0x237c
    DB 08Bh,075h,008h ; 0000167B mov esi, dword ptr [ebp + 8]
    DB 033h,0FFh ; 0000167E xor edi, edi
    DB 03Bh,0F7h ; 00001680 cmp esi, edi
    DB 00Fh,084h,00Ch,001h,000h,000h ; 00001682 je 0x1794
    DB 08Bh,046h,024h ; 00001688 mov eax, dword ptr [esi + 0x24]
    DB 03Bh,0C7h ; 0000168B cmp eax, edi
    DB 074h,007h ; 0000168D je 0x1696
    DB 050h ; 0000168F push eax
    DB 0E8h,03Fh,002h,000h,000h ; 00001690 call 0x18d4
    DB 059h ; 00001695 pop ecx
    DB 08Bh,046h,02Ch ; 00001696 mov eax, dword ptr [esi + 0x2c]
    DB 03Bh,0C7h ; 00001699 cmp eax, edi
    DB 074h,007h ; 0000169B je 0x16a4
    DB 050h ; 0000169D push eax
    DB 0E8h,031h,002h,000h,000h ; 0000169E call 0x18d4
    DB 059h ; 000016A3 pop ecx
    DB 08Bh,046h,034h ; 000016A4 mov eax, dword ptr [esi + 0x34]
    DB 03Bh,0C7h ; 000016A7 cmp eax, edi
    DB 074h,007h ; 000016A9 je 0x16b2
    DB 050h ; 000016AB push eax
    DB 0E8h,023h,002h,000h,000h ; 000016AC call 0x18d4
    DB 059h ; 000016B1 pop ecx
    DB 08Bh,046h,03Ch ; 000016B2 mov eax, dword ptr [esi + 0x3c]
    DB 03Bh,0C7h ; 000016B5 cmp eax, edi
    DB 074h,007h ; 000016B7 je 0x16c0
    DB 050h ; 000016B9 push eax
    DB 0E8h,015h,002h,000h,000h ; 000016BA call 0x18d4
    DB 059h ; 000016BF pop ecx
    DB 08Bh,046h,044h ; 000016C0 mov eax, dword ptr [esi + 0x44]
    DB 03Bh,0C7h ; 000016C3 cmp eax, edi
    DB 074h,007h ; 000016C5 je 0x16ce
    DB 050h ; 000016C7 push eax
    DB 0E8h,007h,002h,000h,000h ; 000016C8 call 0x18d4
    DB 059h ; 000016CD pop ecx
    DB 08Bh,046h,048h ; 000016CE mov eax, dword ptr [esi + 0x48]
    DB 03Bh,0C7h ; 000016D1 cmp eax, edi
    DB 074h,007h ; 000016D3 je 0x16dc
    DB 050h ; 000016D5 push eax
    DB 0E8h,0F9h,001h,000h,000h ; 000016D6 call 0x18d4
    DB 059h ; 000016DB pop ecx
    DB 08Bh,046h,054h ; 000016DC mov eax, dword ptr [esi + 0x54]
    DB 03Dh,070h,080h,000h,010h ; 000016DF cmp eax, 0x10008070
    DB 074h,007h ; 000016E4 je 0x16ed
    DB 050h ; 000016E6 push eax
    DB 0E8h,0E8h,001h,000h,000h ; 000016E7 call 0x18d4
    DB 059h ; 000016EC pop ecx
    DB 06Ah,00Dh ; 000016ED push 0xd
    DB 0E8h,0E0h,010h,000h,000h ; 000016EF call 0x27d4
    DB 059h ; 000016F4 pop ecx
    DB 089h,07Dh,0FCh ; 000016F5 mov dword ptr [ebp - 4], edi
    DB 08Bh,046h,060h ; 000016F8 mov eax, dword ptr [esi + 0x60]
    DB 089h,045h,0E4h ; 000016FB mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C7h ; 000016FE cmp eax, edi
    DB 074h,013h ; 00001700 je 0x1715
    DB 0FFh,008h ; 00001702 dec dword ptr [eax]
    DB 075h,00Fh ; 00001704 jne 0x1715
    DB 03Bh,005h,0D0h,08Dh,000h,010h ; 00001706 cmp eax, dword ptr [0x10008dd0]
    DB 074h,007h ; 0000170C je 0x1715
    DB 050h ; 0000170E push eax
    DB 0E8h,0C0h,001h,000h,000h ; 0000170F call 0x18d4
    DB 059h ; 00001714 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00001715 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,083h,000h,000h,000h ; 00001719 call 0x17a1
    DB 06Ah,00Ch ; 0000171E push 0xc
    DB 0E8h,0AFh,010h,000h,000h ; 00001720 call 0x27d4
    DB 059h ; 00001725 pop ecx
    DB 0C7h,045h,0FCh,001h,000h,000h,000h ; 00001726 mov dword ptr [ebp - 4], 1
    DB 08Bh,046h,064h ; 0000172D mov eax, dword ptr [esi + 0x64]
    DB 089h,045h,0E0h ; 00001730 mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C7h ; 00001733 cmp eax, edi
    DB 074h,04Dh ; 00001735 je 0x1784
    DB 0FFh,008h ; 00001737 dec dword ptr [eax]
    DB 039h,078h,02Ch ; 00001739 cmp dword ptr [eax + 0x2c], edi
    DB 074h,005h ; 0000173C je 0x1743
    DB 08Bh,048h,02Ch ; 0000173E mov ecx, dword ptr [eax + 0x2c]
    DB 0FFh,009h ; 00001741 dec dword ptr [ecx]
    DB 039h,078h,034h ; 00001743 cmp dword ptr [eax + 0x34], edi
    DB 074h,005h ; 00001746 je 0x174d
    DB 08Bh,048h,034h ; 00001748 mov ecx, dword ptr [eax + 0x34]
    DB 0FFh,009h ; 0000174B dec dword ptr [ecx]
    DB 039h,078h,030h ; 0000174D cmp dword ptr [eax + 0x30], edi
    DB 074h,005h ; 00001750 je 0x1757
    DB 08Bh,048h,030h ; 00001752 mov ecx, dword ptr [eax + 0x30]
    DB 0FFh,009h ; 00001755 dec dword ptr [ecx]
    DB 039h,078h,040h ; 00001757 cmp dword ptr [eax + 0x40], edi
    DB 074h,005h ; 0000175A je 0x1761
    DB 08Bh,048h,040h ; 0000175C mov ecx, dword ptr [eax + 0x40]
    DB 0FFh,009h ; 0000175F dec dword ptr [ecx]
    DB 08Bh,048h,04Ch ; 00001761 mov ecx, dword ptr [eax + 0x4c]
    DB 0FFh,089h,0B4h,000h,000h,000h ; 00001764 dec dword ptr [ecx + 0xb4]
    DB 03Bh,005h,00Ch,083h,000h,010h ; 0000176A cmp eax, dword ptr [0x1000830c]
    DB 074h,012h ; 00001770 je 0x1784
    DB 03Dh,0B8h,082h,000h,010h ; 00001772 cmp eax, 0x100082b8
    DB 074h,00Bh ; 00001777 je 0x1784
    DB 039h,038h ; 00001779 cmp dword ptr [eax], edi
    DB 075h,007h ; 0000177B jne 0x1784
    DB 050h ; 0000177D push eax
    DB 0E8h,074h,011h,000h,000h ; 0000177E call 0x28f7
    DB 059h ; 00001783 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00001784 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,020h,000h,000h,000h ; 00001788 call 0x17ad
    DB 056h ; 0000178D push esi
    DB 0E8h,041h,001h,000h,000h ; 0000178E call 0x18d4
    DB 059h ; 00001793 pop ecx
    DB 0E8h,01Eh,00Ch,000h,000h ; 00001794 call 0x23b7
    DB 0C2h,004h,000h ; 00001799 ret 4
    DB 033h,0FFh ; 0000179C xor edi, edi
    DB 08Bh,075h,008h ; 0000179E mov esi, dword ptr [ebp + 8]
    DB 06Ah,00Dh ; 000017A1 push 0xd
    DB 0E8h,077h,00Fh,000h,000h ; 000017A3 call 0x271f
    DB 059h ; 000017A8 pop ecx
    DB 0C3h ; 000017A9 ret
    DB 08Bh,075h,008h ; 000017AA mov esi, dword ptr [ebp + 8]
    DB 06Ah,00Ch ; 000017AD push 0xc
    DB 0E8h,06Bh,00Fh,000h,000h ; 000017AF call 0x271f
    DB 059h ; 000017B4 pop ecx
    DB 0C3h ; 000017B5 ret
    DB 08Bh,00Dh,038h,080h,000h,010h ; 000017B6 mov ecx, dword ptr [0x10008038]
    DB 083h,0F9h,0FFh ; 000017BC cmp ecx, -1
    DB 074h,023h ; 000017BF je 0x17e4
    DB 08Bh,044h,024h,004h ; 000017C1 mov eax, dword ptr [esp + 4]
    DB 085h,0C0h ; 000017C5 test eax, eax
    DB 075h,007h ; 000017C7 jne 0x17d0
    DB 051h ; 000017C9 push ecx
    DB 0FFh,015h,068h,089h,000h,010h ; 000017CA call dword ptr [0x10008968]
    DB 050h ; 000017D0 push eax
    DB 0E8h,099h,0FEh,0FFh,0FFh ; 000017D1 call 0x166f
    DB 06Ah,000h ; 000017D6 push 0
    DB 0FFh,035h,038h,080h,000h,010h ; 000017D8 push dword ptr [0x10008038]
    DB 0FFh,015h,06Ch,089h,000h,010h ; 000017DE call dword ptr [0x1000896c]
    DB 0C3h ; 000017E4 ret
    DB 0E8h,097h,00Eh,000h,000h ; 000017E5 call 0x2681
    DB 085h,0C0h ; 000017EA test eax, eax
    DB 075h,008h ; 000017EC jne 0x17f6
    DB 0E8h,0DBh,0FDh,0FFh,0FFh ; 000017EE call 0x15ce
    DB 033h,0C0h ; 000017F3 xor eax, eax
    DB 0C3h ; 000017F5 ret
    DB 056h ; 000017F6 push esi
    DB 057h ; 000017F7 push edi
    DB 068h,0D4h,061h,000h,010h ; 000017F8 push 0x100061d4
    DB 0FFh,015h,024h,060h,000h,010h ; 000017FD call dword ptr [0x10006024]
    DB 08Bh,0F8h ; 00001803 mov edi, eax
    DB 085h,0FFh ; 00001805 test edi, edi
    DB 074h,06Bh ; 00001807 je 0x1874
    DB 08Bh,035h,020h,060h,000h,010h ; 00001809 mov esi, dword ptr [0x10006020]
    DB 068h,0C8h,061h,000h,010h ; 0000180F push 0x100061c8
    DB 057h ; 00001814 push edi
    DB 0FFh,0D6h ; 00001815 call esi
    DB 068h,0BCh,061h,000h,010h ; 00001817 push 0x100061bc
    DB 057h ; 0000181C push edi
    DB 0A3h,064h,089h,000h,010h ; 0000181D mov dword ptr [0x10008964], eax
    DB 0FFh,0D6h ; 00001822 call esi
    DB 068h,0B0h,061h,000h,010h ; 00001824 push 0x100061b0
    DB 057h ; 00001829 push edi
    DB 0A3h,068h,089h,000h,010h ; 0000182A mov dword ptr [0x10008968], eax
    DB 0FFh,0D6h ; 0000182F call esi
    DB 068h,0A8h,061h,000h,010h ; 00001831 push 0x100061a8
    DB 057h ; 00001836 push edi
    DB 0A3h,06Ch,089h,000h,010h ; 00001837 mov dword ptr [0x1000896c], eax
    DB 0FFh,0D6h ; 0000183C call esi
    DB 083h,03Dh,068h,089h,000h,010h,000h ; 0000183E cmp dword ptr [0x10008968], 0
    DB 0A3h,070h,089h,000h,010h ; 00001845 mov dword ptr [0x10008970], eax
    DB 075h,028h ; 0000184A jne 0x1874
    DB 0A1h,044h,060h,000h,010h ; 0000184C mov eax, dword ptr [0x10006044]
    DB 0A3h,068h,089h,000h,010h ; 00001851 mov dword ptr [0x10008968], eax
    DB 0A1h,040h,060h,000h,010h ; 00001856 mov eax, dword ptr [0x10006040]
    DB 0A3h,06Ch,089h,000h,010h ; 0000185B mov dword ptr [0x1000896c], eax
    DB 0A1h,03Ch,060h,000h,010h ; 00001860 mov eax, dword ptr [0x1000603c]
    DB 0C7h,005h,064h,089h,000h,010h,0C5h,015h,000h,010h ; 00001865 mov dword ptr [0x10008964], 0x100015c5
    DB 0A3h,070h,089h,000h,010h ; 0000186F mov dword ptr [0x10008970], eax
    DB 068h,06Fh,016h,000h,010h ; 00001874 push 0x1000166f
    DB 0FFh,015h,064h,089h,000h,010h ; 00001879 call dword ptr [0x10008964]
    DB 083h,0F8h,0FFh ; 0000187F cmp eax, -1
    DB 0A3h,038h,080h,000h,010h ; 00001882 mov dword ptr [0x10008038], eax
    DB 074h,041h ; 00001887 je 0x18ca
    DB 033h,0FFh ; 00001889 xor edi, edi
    DB 068h,08Ch,000h,000h,000h ; 0000188B push 0x8c
    DB 047h ; 00001890 inc edi
    DB 057h ; 00001891 push edi
    DB 0E8h,0AEh,000h,000h,000h ; 00001892 call 0x1945
    DB 08Bh,0F0h ; 00001897 mov esi, eax
    DB 085h,0F6h ; 00001899 test esi, esi
    DB 059h ; 0000189B pop ecx
    DB 059h ; 0000189C pop ecx
    DB 074h,02Bh ; 0000189D je 0x18ca
    DB 056h ; 0000189F push esi
    DB 0FFh,035h,038h,080h,000h,010h ; 000018A0 push dword ptr [0x10008038]
    DB 0FFh,015h,06Ch,089h,000h,010h ; 000018A6 call dword ptr [0x1000896c]
    DB 085h,0C0h ; 000018AC test eax, eax
    DB 074h,01Ah ; 000018AE je 0x18ca
    DB 0C7h,046h,054h,070h,080h,000h,010h ; 000018B0 mov dword ptr [esi + 0x54], 0x10008070
    DB 089h,07Eh,014h ; 000018B7 mov dword ptr [esi + 0x14], edi
    DB 0FFh,015h,010h,060h,000h,010h ; 000018BA call dword ptr [0x10006010]
    DB 083h,04Eh,004h,0FFh ; 000018C0 or dword ptr [esi + 4], 0xffffffff
    DB 089h,006h ; 000018C4 mov dword ptr [esi], eax
    DB 08Bh,0C7h ; 000018C6 mov eax, edi
    DB 0EBh,007h ; 000018C8 jmp 0x18d1
    DB 0E8h,0FFh,0FCh,0FFh,0FFh ; 000018CA call 0x15ce
    DB 033h,0C0h ; 000018CF xor eax, eax
    DB 05Fh ; 000018D1 pop edi
    DB 05Eh ; 000018D2 pop esi
    DB 0C3h ; 000018D3 ret
    DB 06Ah,00Ch ; 000018D4 push 0xc
    DB 068h,0E8h,061h,000h,010h ; 000018D6 push 0x100061e8
    DB 0E8h,09Ch,00Ah,000h,000h ; 000018DB call 0x237c
    DB 08Bh,075h,008h ; 000018E0 mov esi, dword ptr [ebp + 8]
    DB 085h,0F6h ; 000018E3 test esi, esi
    DB 074h,058h ; 000018E5 je 0x193f
    DB 083h,03Dh,004h,090h,000h,010h,003h ; 000018E7 cmp dword ptr [0x10009004], 3
    DB 075h,040h ; 000018EE jne 0x1930
    DB 06Ah,004h ; 000018F0 push 4
    DB 0E8h,0DDh,00Eh,000h,000h ; 000018F2 call 0x27d4
    DB 059h ; 000018F7 pop ecx
    DB 083h,065h,0FCh,000h ; 000018F8 and dword ptr [ebp - 4], 0
    DB 056h ; 000018FC push esi
    DB 0E8h,0EBh,016h,000h,000h ; 000018FD call 0x2fed
    DB 059h ; 00001902 pop ecx
    DB 089h,045h,0E4h ; 00001903 mov dword ptr [ebp - 0x1c], eax
    DB 085h,0C0h ; 00001906 test eax, eax
    DB 074h,009h ; 00001908 je 0x1913
    DB 056h ; 0000190A push esi
    DB 050h ; 0000190B push eax
    DB 0E8h,007h,017h,000h,000h ; 0000190C call 0x3018
    DB 059h ; 00001911 pop ecx
    DB 059h ; 00001912 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00001913 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,00Bh,000h,000h,000h ; 00001917 call 0x1927
    DB 083h,07Dh,0E4h,000h ; 0000191C cmp dword ptr [ebp - 0x1c], 0
    DB 075h,01Dh ; 00001920 jne 0x193f
    DB 0FFh,075h,008h ; 00001922 push dword ptr [ebp + 8]
    DB 0EBh,00Ah ; 00001925 jmp 0x1931
    DB 06Ah,004h ; 00001927 push 4
    DB 0E8h,0F1h,00Dh,000h,000h ; 00001929 call 0x271f
    DB 059h ; 0000192E pop ecx
    DB 0C3h ; 0000192F ret
    DB 056h ; 00001930 push esi
    DB 06Ah,000h ; 00001931 push 0
    DB 0FFh,035h,000h,090h,000h,010h ; 00001933 push dword ptr [0x10009000]
    DB 0FFh,015h,048h,060h,000h,010h ; 00001939 call dword ptr [0x10006048]
    DB 0E8h,073h,00Ah,000h,000h ; 0000193F call 0x23b7
    DB 0C3h ; 00001944 ret
    DB 06Ah,010h ; 00001945 push 0x10
    DB 068h,0F8h,061h,000h,010h ; 00001947 push 0x100061f8
    DB 0E8h,02Bh,00Ah,000h,000h ; 0000194C call 0x237c
    DB 08Bh,075h,008h ; 00001951 mov esi, dword ptr [ebp + 8]
    DB 00Fh,0AFh,075h,00Ch ; 00001954 imul esi, dword ptr [ebp + 0xc]
    DB 089h,075h,0E0h ; 00001958 mov dword ptr [ebp - 0x20], esi
    DB 085h,0F6h ; 0000195B test esi, esi
    DB 075h,001h ; 0000195D jne 0x1960
    DB 046h ; 0000195F inc esi
    DB 033h,0FFh ; 00001960 xor edi, edi
    DB 089h,07Dh,0E4h ; 00001962 mov dword ptr [ebp - 0x1c], edi
    DB 083h,0FEh,0E0h ; 00001965 cmp esi, -0x20
    DB 077h,065h ; 00001968 ja 0x19cf
    DB 083h,03Dh,004h,090h,000h,010h,003h ; 0000196A cmp dword ptr [0x10009004], 3
    DB 075h,047h ; 00001971 jne 0x19ba
    DB 083h,0C6h,00Fh ; 00001973 add esi, 0xf
    DB 083h,0E6h,0F0h ; 00001976 and esi, 0xfffffff0
    DB 089h,075h,00Ch ; 00001979 mov dword ptr [ebp + 0xc], esi
    DB 08Bh,05Dh,0E0h ; 0000197C mov ebx, dword ptr [ebp - 0x20]
    DB 03Bh,01Dh,0BCh,08Dh,000h,010h ; 0000197F cmp ebx, dword ptr [0x10008dbc]
    DB 077h,033h ; 00001985 ja 0x19ba
    DB 06Ah,004h ; 00001987 push 4
    DB 0E8h,046h,00Eh,000h,000h ; 00001989 call 0x27d4
    DB 059h ; 0000198E pop ecx
    DB 021h,07Dh,0FCh ; 0000198F and dword ptr [ebp - 4], edi
    DB 053h ; 00001992 push ebx
    DB 0E8h,034h,01Eh,000h,000h ; 00001993 call 0x37cc
    DB 059h ; 00001998 pop ecx
    DB 089h,045h,0E4h ; 00001999 mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 0000199C or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,04Ah,000h,000h,000h ; 000019A0 call 0x19ef
    DB 08Bh,07Dh,0E4h ; 000019A5 mov edi, dword ptr [ebp - 0x1c]
    DB 085h,0FFh ; 000019A8 test edi, edi
    DB 074h,012h ; 000019AA je 0x19be
    DB 0FFh,075h,0E0h ; 000019AC push dword ptr [ebp - 0x20]
    DB 06Ah,000h ; 000019AF push 0
    DB 057h ; 000019B1 push edi
    DB 0E8h,039h,021h,000h,000h ; 000019B2 call 0x3af0
    DB 083h,0C4h,00Ch ; 000019B7 add esp, 0xc
    DB 085h,0FFh ; 000019BA test edi, edi
    DB 075h,03Ah ; 000019BC jne 0x19f8
    DB 056h ; 000019BE push esi
    DB 06Ah,008h ; 000019BF push 8
    DB 0FFh,035h,000h,090h,000h,010h ; 000019C1 push dword ptr [0x10009000]
    DB 0FFh,015h,04Ch,060h,000h,010h ; 000019C7 call dword ptr [0x1000604c]
    DB 08Bh,0F8h ; 000019CD mov edi, eax
    DB 085h,0FFh ; 000019CF test edi, edi
    DB 075h,025h ; 000019D1 jne 0x19f8
    DB 039h,03Dh,0ECh,08Bh,000h,010h ; 000019D3 cmp dword ptr [0x10008bec], edi
    DB 074h,01Dh ; 000019D9 je 0x19f8
    DB 056h ; 000019DB push esi
    DB 0E8h,0E7h,020h,000h,000h ; 000019DC call 0x3ac8
    DB 059h ; 000019E1 pop ecx
    DB 085h,0C0h ; 000019E2 test eax, eax
    DB 00Fh,085h,076h,0FFh,0FFh,0FFh ; 000019E4 jne 0x1960
    DB 0EBh,00Eh ; 000019EA jmp 0x19fa
    DB 08Bh,075h,00Ch ; 000019EC mov esi, dword ptr [ebp + 0xc]
    DB 06Ah,004h ; 000019EF push 4
    DB 0E8h,029h,00Dh,000h,000h ; 000019F1 call 0x271f
    DB 059h ; 000019F6 pop ecx
    DB 0C3h ; 000019F7 ret
    DB 08Bh,0C7h ; 000019F8 mov eax, edi
    DB 0E8h,0B8h,009h,000h,000h ; 000019FA call 0x23b7
    DB 0C3h ; 000019FF ret
    DB 083h,0ECh,048h ; 00001A00 sub esp, 0x48
    DB 053h ; 00001A03 push ebx
    DB 0BBh,080h,004h,000h,000h ; 00001A04 mov ebx, 0x480
    DB 053h ; 00001A09 push ebx
    DB 0E8h,083h,022h,000h,000h ; 00001A0A call 0x3c92
    DB 085h,0C0h ; 00001A0F test eax, eax
    DB 059h ; 00001A11 pop ecx
    DB 075h,008h ; 00001A12 jne 0x1a1c
    DB 083h,0C8h,0FFh ; 00001A14 or eax, 0xffffffff
    DB 0E9h,0DDh,001h,000h,000h ; 00001A17 jmp 0x1bf9
    DB 0A3h,020h,090h,000h,010h ; 00001A1C mov dword ptr [0x10009020], eax
    DB 0C7h,005h,008h,090h,000h,010h,020h,000h,000h,000h ; 00001A21 mov dword ptr [0x10009008], 0x20
    DB 08Dh,088h,080h,004h,000h,000h ; 00001A2B lea ecx, [eax + 0x480]
    DB 0EBh,01Eh ; 00001A31 jmp 0x1a51
    DB 083h,008h,0FFh ; 00001A33 or dword ptr [eax], 0xffffffff
    DB 083h,060h,008h,000h ; 00001A36 and dword ptr [eax + 8], 0
    DB 0C6h,040h,004h,000h ; 00001A3A mov byte ptr [eax + 4], 0
    DB 0C6h,040h,005h,00Ah ; 00001A3E mov byte ptr [eax + 5], 0xa
    DB 08Bh,00Dh,020h,090h,000h,010h ; 00001A42 mov ecx, dword ptr [0x10009020]
    DB 083h,0C0h,024h ; 00001A48 add eax, 0x24
    DB 081h,0C1h,080h,004h,000h,000h ; 00001A4B add ecx, 0x480
    DB 03Bh,0C1h ; 00001A51 cmp eax, ecx
    DB 072h,0DEh ; 00001A53 jb 0x1a33
    DB 055h ; 00001A55 push ebp
    DB 056h ; 00001A56 push esi
    DB 057h ; 00001A57 push edi
    DB 08Dh,044h,024h,014h ; 00001A58 lea eax, [esp + 0x14]
    DB 050h ; 00001A5C push eax
    DB 0FFh,015h,008h,060h,000h,010h ; 00001A5D call dword ptr [0x10006008]
    DB 066h,083h,07Ch,024h,046h,000h ; 00001A63 cmp word ptr [esp + 0x46], 0
    DB 00Fh,084h,0E9h,000h,000h,000h ; 00001A69 je 0x1b58
    DB 08Bh,044h,024h,048h ; 00001A6F mov eax, dword ptr [esp + 0x48]
    DB 085h,0C0h ; 00001A73 test eax, eax
    DB 00Fh,084h,0DDh,000h,000h,000h ; 00001A75 je 0x1b58
    DB 08Bh,038h ; 00001A7B mov edi, dword ptr [eax]
    DB 08Dh,068h,004h ; 00001A7D lea ebp, [eax + 4]
    DB 08Dh,004h,02Fh ; 00001A80 lea eax, [edi + ebp]
    DB 089h,044h,024h,010h ; 00001A83 mov dword ptr [esp + 0x10], eax
    DB 0B8h,000h,008h,000h,000h ; 00001A87 mov eax, 0x800
    DB 03Bh,0F8h ; 00001A8C cmp edi, eax
    DB 07Ch,002h ; 00001A8E jl 0x1a92
    DB 08Bh,0F8h ; 00001A90 mov edi, eax
    DB 039h,03Dh,008h,090h,000h,010h ; 00001A92 cmp dword ptr [0x10009008], edi
    DB 07Dh,04Eh ; 00001A98 jge 0x1ae8
    DB 0BEh,024h,090h,000h,010h ; 00001A9A mov esi, 0x10009024
    DB 053h ; 00001A9F push ebx
    DB 0E8h,0EDh,021h,000h,000h ; 00001AA0 call 0x3c92
    DB 085h,0C0h ; 00001AA5 test eax, eax
    DB 059h ; 00001AA7 pop ecx
    DB 074h,038h ; 00001AA8 je 0x1ae2
    DB 083h,005h,008h,090h,000h,010h,020h ; 00001AAA add dword ptr [0x10009008], 0x20
    DB 089h,006h ; 00001AB1 mov dword ptr [esi], eax
    DB 08Dh,088h,080h,004h,000h,000h ; 00001AB3 lea ecx, [eax + 0x480]
    DB 0EBh,016h ; 00001AB9 jmp 0x1ad1
    DB 083h,008h,0FFh ; 00001ABB or dword ptr [eax], 0xffffffff
    DB 083h,060h,008h,000h ; 00001ABE and dword ptr [eax + 8], 0
    DB 0C6h,040h,004h,000h ; 00001AC2 mov byte ptr [eax + 4], 0
    DB 0C6h,040h,005h,00Ah ; 00001AC6 mov byte ptr [eax + 5], 0xa
    DB 08Bh,00Eh ; 00001ACA mov ecx, dword ptr [esi]
    DB 083h,0C0h,024h ; 00001ACC add eax, 0x24
    DB 003h,0CBh ; 00001ACF add ecx, ebx
    DB 03Bh,0C1h ; 00001AD1 cmp eax, ecx
    DB 072h,0E6h ; 00001AD3 jb 0x1abb
    DB 083h,0C6h,004h ; 00001AD5 add esi, 4
    DB 039h,03Dh,008h,090h,000h,010h ; 00001AD8 cmp dword ptr [0x10009008], edi
    DB 07Ch,0BFh ; 00001ADE jl 0x1a9f
    DB 0EBh,006h ; 00001AE0 jmp 0x1ae8
    DB 08Bh,03Dh,008h,090h,000h,010h ; 00001AE2 mov edi, dword ptr [0x10009008]
    DB 033h,0DBh ; 00001AE8 xor ebx, ebx
    DB 085h,0FFh ; 00001AEA test edi, edi
    DB 07Eh,06Ah ; 00001AEC jle 0x1b58
    DB 08Bh,044h,024h,010h ; 00001AEE mov eax, dword ptr [esp + 0x10]
    DB 08Bh,000h ; 00001AF2 mov eax, dword ptr [eax]
    DB 083h,0F8h,0FFh ; 00001AF4 cmp eax, -1
    DB 074h,054h ; 00001AF7 je 0x1b4d
    DB 08Ah,04Dh,000h ; 00001AF9 mov cl, byte ptr [ebp]
    DB 0F6h,0C1h,001h ; 00001AFC test cl, 1
    DB 074h,04Ch ; 00001AFF je 0x1b4d
    DB 0F6h,0C1h,008h ; 00001B01 test cl, 8
    DB 075h,00Bh ; 00001B04 jne 0x1b11
    DB 050h ; 00001B06 push eax
    DB 0FFh,015h,058h,060h,000h,010h ; 00001B07 call dword ptr [0x10006058]
    DB 085h,0C0h ; 00001B0D test eax, eax
    DB 074h,03Ch ; 00001B0F je 0x1b4d
    DB 08Bh,0CBh ; 00001B11 mov ecx, ebx
    DB 08Bh,0C3h ; 00001B13 mov eax, ebx
    DB 083h,0E0h,01Fh ; 00001B15 and eax, 0x1f
    DB 08Dh,004h,0C0h ; 00001B18 lea eax, [eax + eax*8]
    DB 0C1h,0F9h,005h ; 00001B1B sar ecx, 5
    DB 08Bh,00Ch,08Dh,020h,090h,000h,010h ; 00001B1E mov ecx, dword ptr [ecx*4 + 0x10009020]
    DB 08Dh,034h,081h ; 00001B25 lea esi, [ecx + eax*4]
    DB 08Bh,044h,024h,010h ; 00001B28 mov eax, dword ptr [esp + 0x10]
    DB 08Bh,000h ; 00001B2C mov eax, dword ptr [eax]
    DB 089h,006h ; 00001B2E mov dword ptr [esi], eax
    DB 08Ah,045h,000h ; 00001B30 mov al, byte ptr [ebp]
    DB 088h,046h,004h ; 00001B33 mov byte ptr [esi + 4], al
    DB 08Dh,046h,00Ch ; 00001B36 lea eax, [esi + 0xc]
    DB 068h,0A0h,00Fh,000h,000h ; 00001B39 push 0xfa0
    DB 050h ; 00001B3E push eax
    DB 0E8h,01Ch,020h,000h,000h ; 00001B3F call 0x3b60
    DB 085h,0C0h ; 00001B44 test eax, eax
    DB 059h ; 00001B46 pop ecx
    DB 059h ; 00001B47 pop ecx
    DB 074h,02Eh ; 00001B48 je 0x1b78
    DB 0FFh,046h,008h ; 00001B4A inc dword ptr [esi + 8]
    DB 083h,044h,024h,010h,004h ; 00001B4D add dword ptr [esp + 0x10], 4
    DB 043h ; 00001B52 inc ebx
    DB 045h ; 00001B53 inc ebp
    DB 03Bh,0DFh ; 00001B54 cmp ebx, edi
    DB 07Ch,096h ; 00001B56 jl 0x1aee
    DB 033h,0DBh ; 00001B58 xor ebx, ebx
    DB 08Bh,00Dh,020h,090h,000h,010h ; 00001B5A mov ecx, dword ptr [0x10009020]
    DB 08Dh,004h,0DBh ; 00001B60 lea eax, [ebx + ebx*8]
    DB 08Dh,034h,081h ; 00001B63 lea esi, [ecx + eax*4]
    DB 083h,03Eh,0FFh ; 00001B66 cmp dword ptr [esi], -1
    DB 075h,06Fh ; 00001B69 jne 0x1bda
    DB 085h,0DBh ; 00001B6B test ebx, ebx
    DB 0C6h,046h,004h,081h ; 00001B6D mov byte ptr [esi + 4], 0x81
    DB 075h,00Ah ; 00001B71 jne 0x1b7d
    DB 06Ah,0F6h ; 00001B73 push -0xa
    DB 058h ; 00001B75 pop eax
    DB 0EBh,00Fh ; 00001B76 jmp 0x1b87
    DB 083h,0C8h,0FFh ; 00001B78 or eax, 0xffffffff
    DB 0EBh,079h ; 00001B7B jmp 0x1bf6
    DB 08Bh,0C3h ; 00001B7D mov eax, ebx
    DB 048h ; 00001B7F dec eax
    DB 0F7h,0D8h ; 00001B80 neg eax
    DB 01Bh,0C0h ; 00001B82 sbb eax, eax
    DB 083h,0C0h,0F5h ; 00001B84 add eax, -0xb
    DB 050h ; 00001B87 push eax
    DB 0FFh,015h,054h,060h,000h,010h ; 00001B88 call dword ptr [0x10006054]
    DB 08Bh,0F8h ; 00001B8E mov edi, eax
    DB 083h,0FFh,0FFh ; 00001B90 cmp edi, -1
    DB 074h,03Fh ; 00001B93 je 0x1bd4
    DB 057h ; 00001B95 push edi
    DB 0FFh,015h,058h,060h,000h,010h ; 00001B96 call dword ptr [0x10006058]
    DB 085h,0C0h ; 00001B9C test eax, eax
    DB 074h,034h ; 00001B9E je 0x1bd4
    DB 025h,0FFh,000h,000h,000h ; 00001BA0 and eax, 0xff
    DB 083h,0F8h,002h ; 00001BA5 cmp eax, 2
    DB 089h,03Eh ; 00001BA8 mov dword ptr [esi], edi
    DB 075h,006h ; 00001BAA jne 0x1bb2
    DB 080h,04Eh,004h,040h ; 00001BAC or byte ptr [esi + 4], 0x40
    DB 0EBh,009h ; 00001BB0 jmp 0x1bbb
    DB 083h,0F8h,003h ; 00001BB2 cmp eax, 3
    DB 075h,004h ; 00001BB5 jne 0x1bbb
    DB 080h,04Eh,004h,008h ; 00001BB7 or byte ptr [esi + 4], 8
    DB 08Dh,046h,00Ch ; 00001BBB lea eax, [esi + 0xc]
    DB 068h,0A0h,00Fh,000h,000h ; 00001BBE push 0xfa0
    DB 050h ; 00001BC3 push eax
    DB 0E8h,097h,01Fh,000h,000h ; 00001BC4 call 0x3b60
    DB 085h,0C0h ; 00001BC9 test eax, eax
    DB 059h ; 00001BCB pop ecx
    DB 059h ; 00001BCC pop ecx
    DB 074h,0A9h ; 00001BCD je 0x1b78
    DB 0FFh,046h,008h ; 00001BCF inc dword ptr [esi + 8]
    DB 0EBh,00Ah ; 00001BD2 jmp 0x1bde
    DB 080h,04Eh,004h,040h ; 00001BD4 or byte ptr [esi + 4], 0x40
    DB 0EBh,004h ; 00001BD8 jmp 0x1bde
    DB 080h,04Eh,004h,080h ; 00001BDA or byte ptr [esi + 4], 0x80
    DB 043h ; 00001BDE inc ebx
    DB 083h,0FBh,003h ; 00001BDF cmp ebx, 3
    DB 00Fh,08Ch,072h,0FFh,0FFh,0FFh ; 00001BE2 jl 0x1b5a
    DB 0FFh,035h,008h,090h,000h,010h ; 00001BE8 push dword ptr [0x10009008]
    DB 0FFh,015h,050h,060h,000h,010h ; 00001BEE call dword ptr [0x10006050]
    DB 033h,0C0h ; 00001BF4 xor eax, eax
    DB 05Fh ; 00001BF6 pop edi
    DB 05Eh ; 00001BF7 pop esi
    DB 05Dh ; 00001BF8 pop ebp
    DB 05Bh ; 00001BF9 pop ebx
    DB 083h,0C4h,048h ; 00001BFA add esp, 0x48
    DB 0C3h ; 00001BFD ret
    DB 056h ; 00001BFE push esi
    DB 057h ; 00001BFF push edi
    DB 0BEh,020h,090h,000h,010h ; 00001C00 mov esi, 0x10009020
    DB 08Bh,03Eh ; 00001C05 mov edi, dword ptr [esi]
    DB 085h,0FFh ; 00001C07 test edi, edi
    DB 074h,031h ; 00001C09 je 0x1c3c
    DB 08Dh,087h,080h,004h,000h,000h ; 00001C0B lea eax, [edi + 0x480]
    DB 0EBh,01Ah ; 00001C11 jmp 0x1c2d
    DB 083h,07Fh,008h,000h ; 00001C13 cmp dword ptr [edi + 8], 0
    DB 074h,00Ah ; 00001C17 je 0x1c23
    DB 08Dh,047h,00Ch ; 00001C19 lea eax, [edi + 0xc]
    DB 050h ; 00001C1C push eax
    DB 0FFh,015h,05Ch,060h,000h,010h ; 00001C1D call dword ptr [0x1000605c]
    DB 08Bh,006h ; 00001C23 mov eax, dword ptr [esi]
    DB 083h,0C7h,024h ; 00001C25 add edi, 0x24
    DB 005h,080h,004h,000h,000h ; 00001C28 add eax, 0x480
    DB 03Bh,0F8h ; 00001C2D cmp edi, eax
    DB 072h,0E2h ; 00001C2F jb 0x1c13
    DB 0FFh,036h ; 00001C31 push dword ptr [esi]
    DB 0E8h,09Ch,0FCh,0FFh,0FFh ; 00001C33 call 0x18d4
    DB 083h,026h,000h ; 00001C38 and dword ptr [esi], 0
    DB 059h ; 00001C3B pop ecx
    DB 083h,0C6h,004h ; 00001C3C add esi, 4
    DB 081h,0FEh,020h,091h,000h,010h ; 00001C3F cmp esi, 0x10009120
    DB 07Ch,0BEh ; 00001C45 jl 0x1c05
    DB 05Fh ; 00001C47 pop edi
    DB 05Eh ; 00001C48 pop esi
    DB 0C3h ; 00001C49 ret
    DB 053h ; 00001C4A push ebx
    DB 033h,0DBh ; 00001C4B xor ebx, ebx
    DB 039h,01Dh,02Ch,091h,000h,010h ; 00001C4D cmp dword ptr [0x1000912c], ebx
    DB 056h ; 00001C53 push esi
    DB 057h ; 00001C54 push edi
    DB 075h,005h ; 00001C55 jne 0x1c5c
    DB 0E8h,02Bh,013h,000h,000h ; 00001C57 call 0x2f87
    DB 08Bh,035h,00Ch,089h,000h,010h ; 00001C5C mov esi, dword ptr [0x1000890c]
    DB 033h,0FFh ; 00001C62 xor edi, edi
    DB 03Bh,0F3h ; 00001C64 cmp esi, ebx
    DB 075h,012h ; 00001C66 jne 0x1c7a
    DB 0EBh,030h ; 00001C68 jmp 0x1c9a
    DB 03Ch,03Dh ; 00001C6A cmp al, 0x3d
    DB 074h,001h ; 00001C6C je 0x1c6f
    DB 047h ; 00001C6E inc edi
    DB 056h ; 00001C6F push esi
    DB 0E8h,03Bh,021h,000h,000h ; 00001C70 call 0x3db0
    DB 059h ; 00001C75 pop ecx
    DB 08Dh,074h,006h,001h ; 00001C76 lea esi, [esi + eax + 1]
    DB 08Ah,006h ; 00001C7A mov al, byte ptr [esi]
    DB 03Ah,0C3h ; 00001C7C cmp al, bl
    DB 075h,0EAh ; 00001C7E jne 0x1c6a
    DB 08Dh,004h,0BDh,004h,000h,000h,000h ; 00001C80 lea eax, [edi*4 + 4]
    DB 050h ; 00001C87 push eax
    DB 0E8h,005h,020h,000h,000h ; 00001C88 call 0x3c92
    DB 08Bh,0F8h ; 00001C8D mov edi, eax
    DB 03Bh,0FBh ; 00001C8F cmp edi, ebx
    DB 059h ; 00001C91 pop ecx
    DB 089h,03Dh,040h,089h,000h,010h ; 00001C92 mov dword ptr [0x10008940], edi
    DB 075h,005h ; 00001C98 jne 0x1c9f
    DB 083h,0C8h,0FFh ; 00001C9A or eax, 0xffffffff
    DB 0EBh,058h ; 00001C9D jmp 0x1cf7
    DB 08Bh,035h,00Ch,089h,000h,010h ; 00001C9F mov esi, dword ptr [0x1000890c]
    DB 055h ; 00001CA5 push ebp
    DB 0EBh,02Ah ; 00001CA6 jmp 0x1cd2
    DB 056h ; 00001CA8 push esi
    DB 0E8h,002h,021h,000h,000h ; 00001CA9 call 0x3db0
    DB 08Bh,0E8h ; 00001CAE mov ebp, eax
    DB 045h ; 00001CB0 inc ebp
    DB 080h,03Eh,03Dh ; 00001CB1 cmp byte ptr [esi], 0x3d
    DB 059h ; 00001CB4 pop ecx
    DB 074h,019h ; 00001CB5 je 0x1cd0
    DB 055h ; 00001CB7 push ebp
    DB 0E8h,0D5h,01Fh,000h,000h ; 00001CB8 call 0x3c92
    DB 03Bh,0C3h ; 00001CBD cmp eax, ebx
    DB 059h ; 00001CBF pop ecx
    DB 089h,007h ; 00001CC0 mov dword ptr [edi], eax
    DB 074h,037h ; 00001CC2 je 0x1cfb
    DB 056h ; 00001CC4 push esi
    DB 050h ; 00001CC5 push eax
    DB 0E8h,0E5h,01Fh,000h,000h ; 00001CC6 call 0x3cb0
    DB 059h ; 00001CCB pop ecx
    DB 059h ; 00001CCC pop ecx
    DB 083h,0C7h,004h ; 00001CCD add edi, 4
    DB 003h,0F5h ; 00001CD0 add esi, ebp
    DB 038h,01Eh ; 00001CD2 cmp byte ptr [esi], bl
    DB 075h,0D2h ; 00001CD4 jne 0x1ca8
    DB 0FFh,035h,00Ch,089h,000h,010h ; 00001CD6 push dword ptr [0x1000890c]
    DB 0E8h,0F3h,0FBh,0FFh,0FFh ; 00001CDC call 0x18d4
    DB 089h,01Dh,00Ch,089h,000h,010h ; 00001CE1 mov dword ptr [0x1000890c], ebx
    DB 089h,01Fh ; 00001CE7 mov dword ptr [edi], ebx
    DB 0C7h,005h,020h,091h,000h,010h,001h,000h,000h,000h ; 00001CE9 mov dword ptr [0x10009120], 1
    DB 033h,0C0h ; 00001CF3 xor eax, eax
    DB 059h ; 00001CF5 pop ecx
    DB 05Dh ; 00001CF6 pop ebp
    DB 05Fh ; 00001CF7 pop edi
    DB 05Eh ; 00001CF8 pop esi
    DB 05Bh ; 00001CF9 pop ebx
    DB 0C3h ; 00001CFA ret
    DB 0FFh,035h,040h,089h,000h,010h ; 00001CFB push dword ptr [0x10008940]
    DB 0E8h,0CEh,0FBh,0FFh,0FFh ; 00001D01 call 0x18d4
    DB 089h,01Dh,040h,089h,000h,010h ; 00001D06 mov dword ptr [0x10008940], ebx
    DB 083h,0C8h,0FFh ; 00001D0C or eax, 0xffffffff
    DB 0EBh,0E4h ; 00001D0F jmp 0x1cf5
    DB 055h ; 00001D11 push ebp
    DB 08Bh,0ECh ; 00001D12 mov ebp, esp
    DB 051h ; 00001D14 push ecx
    DB 053h ; 00001D15 push ebx
    DB 08Bh,05Dh,00Ch ; 00001D16 mov ebx, dword ptr [ebp + 0xc]
    DB 033h,0D2h ; 00001D19 xor edx, edx
    DB 039h,055h,008h ; 00001D1B cmp dword ptr [ebp + 8], edx
    DB 057h ; 00001D1E push edi
    DB 089h,016h ; 00001D1F mov dword ptr [esi], edx
    DB 08Bh,0F9h ; 00001D21 mov edi, ecx
    DB 0C7h,003h,001h,000h,000h,000h ; 00001D23 mov dword ptr [ebx], 1
    DB 074h,009h ; 00001D29 je 0x1d34
    DB 08Bh,04Dh,008h ; 00001D2B mov ecx, dword ptr [ebp + 8]
    DB 083h,045h,008h,004h ; 00001D2E add dword ptr [ebp + 8], 4
    DB 089h,039h ; 00001D32 mov dword ptr [ecx], edi
    DB 080h,038h,022h ; 00001D34 cmp byte ptr [eax], 0x22
    DB 075h,00Eh ; 00001D37 jne 0x1d47
    DB 033h,0C9h ; 00001D39 xor ecx, ecx
    DB 085h,0D2h ; 00001D3B test edx, edx
    DB 00Fh,094h,0C1h ; 00001D3D sete cl
    DB 040h ; 00001D40 inc eax
    DB 08Bh,0D1h ; 00001D41 mov edx, ecx
    DB 0B1h,022h ; 00001D43 mov cl, 0x22
    DB 0EBh,02Dh ; 00001D45 jmp 0x1d74
    DB 0FFh,006h ; 00001D47 inc dword ptr [esi]
    DB 085h,0FFh ; 00001D49 test edi, edi
    DB 074h,005h ; 00001D4B je 0x1d52
    DB 08Ah,008h ; 00001D4D mov cl, byte ptr [eax]
    DB 088h,00Fh ; 00001D4F mov byte ptr [edi], cl
    DB 047h ; 00001D51 inc edi
    DB 08Ah,008h ; 00001D52 mov cl, byte ptr [eax]
    DB 00Fh,0B6h,0D9h ; 00001D54 movzx ebx, cl
    DB 040h ; 00001D57 inc eax
    DB 0F6h,083h,0E1h,08Dh,000h,010h,004h ; 00001D58 test byte ptr [ebx + 0x10008de1], 4
    DB 074h,00Ch ; 00001D5F je 0x1d6d
    DB 0FFh,006h ; 00001D61 inc dword ptr [esi]
    DB 085h,0FFh ; 00001D63 test edi, edi
    DB 074h,005h ; 00001D65 je 0x1d6c
    DB 08Ah,018h ; 00001D67 mov bl, byte ptr [eax]
    DB 088h,01Fh ; 00001D69 mov byte ptr [edi], bl
    DB 047h ; 00001D6B inc edi
    DB 040h ; 00001D6C inc eax
    DB 084h,0C9h ; 00001D6D test cl, cl
    DB 08Bh,05Dh,00Ch ; 00001D6F mov ebx, dword ptr [ebp + 0xc]
    DB 074h,032h ; 00001D72 je 0x1da6
    DB 085h,0D2h ; 00001D74 test edx, edx
    DB 075h,0BCh ; 00001D76 jne 0x1d34
    DB 080h,0F9h,020h ; 00001D78 cmp cl, 0x20
    DB 074h,005h ; 00001D7B je 0x1d82
    DB 080h,0F9h,009h ; 00001D7D cmp cl, 9
    DB 075h,0B2h ; 00001D80 jne 0x1d34
    DB 085h,0FFh ; 00001D82 test edi, edi
    DB 074h,004h ; 00001D84 je 0x1d8a
    DB 0C6h,047h,0FFh,000h ; 00001D86 mov byte ptr [edi - 1], 0
    DB 083h,065h,0FCh,000h ; 00001D8A and dword ptr [ebp - 4], 0
    DB 080h,038h,000h ; 00001D8E cmp byte ptr [eax], 0
    DB 00Fh,084h,0D6h,000h,000h,000h ; 00001D91 je 0x1e6d
    DB 08Ah,008h ; 00001D97 mov cl, byte ptr [eax]
    DB 080h,0F9h,020h ; 00001D99 cmp cl, 0x20
    DB 074h,005h ; 00001D9C je 0x1da3
    DB 080h,0F9h,009h ; 00001D9E cmp cl, 9
    DB 075h,006h ; 00001DA1 jne 0x1da9
    DB 040h ; 00001DA3 inc eax
    DB 0EBh,0F1h ; 00001DA4 jmp 0x1d97
    DB 048h ; 00001DA6 dec eax
    DB 0EBh,0E1h ; 00001DA7 jmp 0x1d8a
    DB 080h,038h,000h ; 00001DA9 cmp byte ptr [eax], 0
    DB 00Fh,084h,0BBh,000h,000h,000h ; 00001DAC je 0x1e6d
    DB 083h,07Dh,008h,000h ; 00001DB2 cmp dword ptr [ebp + 8], 0
    DB 074h,009h ; 00001DB6 je 0x1dc1
    DB 08Bh,04Dh,008h ; 00001DB8 mov ecx, dword ptr [ebp + 8]
    DB 083h,045h,008h,004h ; 00001DBB add dword ptr [ebp + 8], 4
    DB 089h,039h ; 00001DBF mov dword ptr [ecx], edi
    DB 0FFh,003h ; 00001DC1 inc dword ptr [ebx]
    DB 033h,0DBh ; 00001DC3 xor ebx, ebx
    DB 043h ; 00001DC5 inc ebx
    DB 033h,0D2h ; 00001DC6 xor edx, edx
    DB 0EBh,002h ; 00001DC8 jmp 0x1dcc
    DB 040h ; 00001DCA inc eax
    DB 042h ; 00001DCB inc edx
    DB 080h,038h,05Ch ; 00001DCC cmp byte ptr [eax], 0x5c
    DB 074h,0F9h ; 00001DCF je 0x1dca
    DB 080h,038h,022h ; 00001DD1 cmp byte ptr [eax], 0x22
    DB 075h,026h ; 00001DD4 jne 0x1dfc
    DB 0F6h,0C2h,001h ; 00001DD6 test dl, 1
    DB 075h,01Fh ; 00001DD9 jne 0x1dfa
    DB 083h,07Dh,0FCh,000h ; 00001DDB cmp dword ptr [ebp - 4], 0
    DB 074h,00Ch ; 00001DDF je 0x1ded
    DB 08Dh,048h,001h ; 00001DE1 lea ecx, [eax + 1]
    DB 080h,039h,022h ; 00001DE4 cmp byte ptr [ecx], 0x22
    DB 075h,004h ; 00001DE7 jne 0x1ded
    DB 08Bh,0C1h ; 00001DE9 mov eax, ecx
    DB 0EBh,002h ; 00001DEB jmp 0x1def
    DB 033h,0DBh ; 00001DED xor ebx, ebx
    DB 033h,0C9h ; 00001DEF xor ecx, ecx
    DB 039h,04Dh,0FCh ; 00001DF1 cmp dword ptr [ebp - 4], ecx
    DB 00Fh,094h,0C1h ; 00001DF4 sete cl
    DB 089h,04Dh,0FCh ; 00001DF7 mov dword ptr [ebp - 4], ecx
    DB 0D1h,0EAh ; 00001DFA shr edx, 1
    DB 085h,0D2h ; 00001DFC test edx, edx
    DB 074h,00Dh ; 00001DFE je 0x1e0d
    DB 085h,0FFh ; 00001E00 test edi, edi
    DB 074h,004h ; 00001E02 je 0x1e08
    DB 0C6h,007h,05Ch ; 00001E04 mov byte ptr [edi], 0x5c
    DB 047h ; 00001E07 inc edi
    DB 0FFh,006h ; 00001E08 inc dword ptr [esi]
    DB 04Ah ; 00001E0A dec edx
    DB 075h,0F3h ; 00001E0B jne 0x1e00
    DB 08Ah,008h ; 00001E0D mov cl, byte ptr [eax]
    DB 084h,0C9h ; 00001E0F test cl, cl
    DB 074h,048h ; 00001E11 je 0x1e5b
    DB 083h,07Dh,0FCh,000h ; 00001E13 cmp dword ptr [ebp - 4], 0
    DB 075h,00Ah ; 00001E17 jne 0x1e23
    DB 080h,0F9h,020h ; 00001E19 cmp cl, 0x20
    DB 074h,03Dh ; 00001E1C je 0x1e5b
    DB 080h,0F9h,009h ; 00001E1E cmp cl, 9
    DB 074h,038h ; 00001E21 je 0x1e5b
    DB 085h,0DBh ; 00001E23 test ebx, ebx
    DB 074h,02Eh ; 00001E25 je 0x1e55
    DB 085h,0FFh ; 00001E27 test edi, edi
    DB 074h,019h ; 00001E29 je 0x1e44
    DB 00Fh,0B6h,0D1h ; 00001E2B movzx edx, cl
    DB 0F6h,082h,0E1h,08Dh,000h,010h,004h ; 00001E2E test byte ptr [edx + 0x10008de1], 4
    DB 074h,006h ; 00001E35 je 0x1e3d
    DB 088h,00Fh ; 00001E37 mov byte ptr [edi], cl
    DB 047h ; 00001E39 inc edi
    DB 040h ; 00001E3A inc eax
    DB 0FFh,006h ; 00001E3B inc dword ptr [esi]
    DB 08Ah,008h ; 00001E3D mov cl, byte ptr [eax]
    DB 088h,00Fh ; 00001E3F mov byte ptr [edi], cl
    DB 047h ; 00001E41 inc edi
    DB 0EBh,00Fh ; 00001E42 jmp 0x1e53
    DB 00Fh,0B6h,0C9h ; 00001E44 movzx ecx, cl
    DB 0F6h,081h,0E1h,08Dh,000h,010h,004h ; 00001E47 test byte ptr [ecx + 0x10008de1], 4
    DB 074h,003h ; 00001E4E je 0x1e53
    DB 040h ; 00001E50 inc eax
    DB 0FFh,006h ; 00001E51 inc dword ptr [esi]
    DB 0FFh,006h ; 00001E53 inc dword ptr [esi]
    DB 040h ; 00001E55 inc eax
    DB 0E9h,068h,0FFh,0FFh,0FFh ; 00001E56 jmp 0x1dc3
    DB 085h,0FFh ; 00001E5B test edi, edi
    DB 074h,004h ; 00001E5D je 0x1e63
    DB 0C6h,007h,000h ; 00001E5F mov byte ptr [edi], 0
    DB 047h ; 00001E62 inc edi
    DB 0FFh,006h ; 00001E63 inc dword ptr [esi]
    DB 08Bh,05Dh,00Ch ; 00001E65 mov ebx, dword ptr [ebp + 0xc]
    DB 0E9h,021h,0FFh,0FFh,0FFh ; 00001E68 jmp 0x1d8e
    DB 08Bh,045h,008h ; 00001E6D mov eax, dword ptr [ebp + 8]
    DB 085h,0C0h ; 00001E70 test eax, eax
    DB 074h,003h ; 00001E72 je 0x1e77
    DB 083h,020h,000h ; 00001E74 and dword ptr [eax], 0
    DB 0FFh,003h ; 00001E77 inc dword ptr [ebx]
    DB 05Fh ; 00001E79 pop edi
    DB 05Bh ; 00001E7A pop ebx
    DB 0C9h ; 00001E7B leave
    DB 0C3h ; 00001E7C ret
    DB 055h ; 00001E7D push ebp
    DB 08Bh,0ECh ; 00001E7E mov ebp, esp
    DB 051h ; 00001E80 push ecx
    DB 051h ; 00001E81 push ecx
    DB 053h ; 00001E82 push ebx
    DB 056h ; 00001E83 push esi
    DB 057h ; 00001E84 push edi
    DB 033h,0FFh ; 00001E85 xor edi, edi
    DB 039h,03Dh,02Ch,091h,000h,010h ; 00001E87 cmp dword ptr [0x1000912c], edi
    DB 075h,005h ; 00001E8D jne 0x1e94
    DB 0E8h,0F3h,010h,000h,000h ; 00001E8F call 0x2f87
    DB 068h,004h,001h,000h,000h ; 00001E94 push 0x104
    DB 0BEh,078h,089h,000h,010h ; 00001E99 mov esi, 0x10008978
    DB 056h ; 00001E9E push esi
    DB 057h ; 00001E9F push edi
    DB 0C6h,005h,07Ch,08Ah,000h,010h,000h ; 00001EA0 mov byte ptr [0x10008a7c], 0
    DB 0FFh,015h,060h,060h,000h,010h ; 00001EA7 call dword ptr [0x10006060]
    DB 0A1h,034h,091h,000h,010h ; 00001EAD mov eax, dword ptr [0x10009134]
    DB 03Bh,0C7h ; 00001EB2 cmp eax, edi
    DB 089h,035h,050h,089h,000h,010h ; 00001EB4 mov dword ptr [0x10008950], esi
    DB 074h,007h ; 00001EBA je 0x1ec3
    DB 080h,038h,000h ; 00001EBC cmp byte ptr [eax], 0
    DB 08Bh,0D8h ; 00001EBF mov ebx, eax
    DB 075h,002h ; 00001EC1 jne 0x1ec5
    DB 08Bh,0DEh ; 00001EC3 mov ebx, esi
    DB 08Dh,045h,0FCh ; 00001EC5 lea eax, [ebp - 4]
    DB 050h ; 00001EC8 push eax
    DB 057h ; 00001EC9 push edi
    DB 08Dh,075h,0F8h ; 00001ECA lea esi, [ebp - 8]
    DB 033h,0C9h ; 00001ECD xor ecx, ecx
    DB 08Bh,0C3h ; 00001ECF mov eax, ebx
    DB 0E8h,03Bh,0FEh,0FFh,0FFh ; 00001ED1 call 0x1d11
    DB 08Bh,075h,0FCh ; 00001ED6 mov esi, dword ptr [ebp - 4]
    DB 08Bh,045h,0F8h ; 00001ED9 mov eax, dword ptr [ebp - 8]
    DB 0C1h,0E6h,002h ; 00001EDC shl esi, 2
    DB 003h,0C6h ; 00001EDF add eax, esi
    DB 050h ; 00001EE1 push eax
    DB 0E8h,0ABh,01Dh,000h,000h ; 00001EE2 call 0x3c92
    DB 08Bh,0F8h ; 00001EE7 mov edi, eax
    DB 083h,0C4h,00Ch ; 00001EE9 add esp, 0xc
    DB 085h,0FFh ; 00001EEC test edi, edi
    DB 075h,005h ; 00001EEE jne 0x1ef5
    DB 083h,0C8h,0FFh ; 00001EF0 or eax, 0xffffffff
    DB 0EBh,025h ; 00001EF3 jmp 0x1f1a
    DB 08Dh,045h,0FCh ; 00001EF5 lea eax, [ebp - 4]
    DB 050h ; 00001EF8 push eax
    DB 08Dh,00Ch,03Eh ; 00001EF9 lea ecx, [esi + edi]
    DB 057h ; 00001EFC push edi
    DB 08Dh,075h,0F8h ; 00001EFD lea esi, [ebp - 8]
    DB 08Bh,0C3h ; 00001F00 mov eax, ebx
    DB 0E8h,00Ah,0FEh,0FFh,0FFh ; 00001F02 call 0x1d11
    DB 08Bh,045h,0FCh ; 00001F07 mov eax, dword ptr [ebp - 4]
    DB 048h ; 00001F0A dec eax
    DB 059h ; 00001F0B pop ecx
    DB 0A3h,034h,089h,000h,010h ; 00001F0C mov dword ptr [0x10008934], eax
    DB 059h ; 00001F11 pop ecx
    DB 089h,03Dh,038h,089h,000h,010h ; 00001F12 mov dword ptr [0x10008938], edi
    DB 033h,0C0h ; 00001F18 xor eax, eax
    DB 05Fh ; 00001F1A pop edi
    DB 05Eh ; 00001F1B pop esi
    DB 05Bh ; 00001F1C pop ebx
    DB 0C9h ; 00001F1D leave
    DB 0C3h ; 00001F1E ret
    DB 051h ; 00001F1F push ecx
    DB 051h ; 00001F20 push ecx
    DB 0A1h,080h,08Ah,000h,010h ; 00001F21 mov eax, dword ptr [0x10008a80]
    DB 053h ; 00001F26 push ebx
    DB 055h ; 00001F27 push ebp
    DB 056h ; 00001F28 push esi
    DB 057h ; 00001F29 push edi
    DB 08Bh,03Dh,074h,060h,000h,010h ; 00001F2A mov edi, dword ptr [0x10006074]
    DB 033h,0DBh ; 00001F30 xor ebx, ebx
    DB 033h,0F6h ; 00001F32 xor esi, esi
    DB 03Bh,0C3h ; 00001F34 cmp eax, ebx
    DB 06Ah,002h ; 00001F36 push 2
    DB 05Dh ; 00001F38 pop ebp
    DB 075h,02Dh ; 00001F39 jne 0x1f68
    DB 0FFh,0D7h ; 00001F3B call edi
    DB 08Bh,0F0h ; 00001F3D mov esi, eax
    DB 03Bh,0F3h ; 00001F3F cmp esi, ebx
    DB 074h,00Ch ; 00001F41 je 0x1f4f
    DB 0C7h,005h,080h,08Ah,000h,010h,001h,000h,000h,000h ; 00001F43 mov dword ptr [0x10008a80], 1
    DB 0EBh,01Eh ; 00001F4D jmp 0x1f6d
    DB 0FFh,015h,038h,060h,000h,010h ; 00001F4F call dword ptr [0x10006038]
    DB 083h,0F8h,078h ; 00001F55 cmp eax, 0x78
    DB 075h,009h ; 00001F58 jne 0x1f63
    DB 08Bh,0C5h ; 00001F5A mov eax, ebp
    DB 0A3h,080h,08Ah,000h,010h ; 00001F5C mov dword ptr [0x10008a80], eax
    DB 0EBh,005h ; 00001F61 jmp 0x1f68
    DB 0A1h,080h,08Ah,000h,010h ; 00001F63 mov eax, dword ptr [0x10008a80]
    DB 083h,0F8h,001h ; 00001F68 cmp eax, 1
    DB 075h,07Dh ; 00001F6B jne 0x1fea
    DB 03Bh,0F3h ; 00001F6D cmp esi, ebx
    DB 075h,008h ; 00001F6F jne 0x1f79
    DB 0FFh,0D7h ; 00001F71 call edi
    DB 08Bh,0F0h ; 00001F73 mov esi, eax
    DB 03Bh,0F3h ; 00001F75 cmp esi, ebx
    DB 074h,079h ; 00001F77 je 0x1ff2
    DB 066h,039h,01Eh ; 00001F79 cmp word ptr [esi], bx
    DB 08Bh,0C6h ; 00001F7C mov eax, esi
    DB 074h,00Eh ; 00001F7E je 0x1f8e
    DB 003h,0C5h ; 00001F80 add eax, ebp
    DB 066h,039h,018h ; 00001F82 cmp word ptr [eax], bx
    DB 075h,0F9h ; 00001F85 jne 0x1f80
    DB 003h,0C5h ; 00001F87 add eax, ebp
    DB 066h,039h,018h ; 00001F89 cmp word ptr [eax], bx
    DB 075h,0F2h ; 00001F8C jne 0x1f80
    DB 08Bh,03Dh,070h,060h,000h,010h ; 00001F8E mov edi, dword ptr [0x10006070]
    DB 053h ; 00001F94 push ebx
    DB 053h ; 00001F95 push ebx
    DB 053h ; 00001F96 push ebx
    DB 02Bh,0C6h ; 00001F97 sub eax, esi
    DB 053h ; 00001F99 push ebx
    DB 0D1h,0F8h ; 00001F9A sar eax, 1
    DB 040h ; 00001F9C inc eax
    DB 050h ; 00001F9D push eax
    DB 056h ; 00001F9E push esi
    DB 053h ; 00001F9F push ebx
    DB 053h ; 00001FA0 push ebx
    DB 089h,044h,024h,034h ; 00001FA1 mov dword ptr [esp + 0x34], eax
    DB 0FFh,0D7h ; 00001FA5 call edi
    DB 08Bh,0E8h ; 00001FA7 mov ebp, eax
    DB 03Bh,0EBh ; 00001FA9 cmp ebp, ebx
    DB 074h,032h ; 00001FAB je 0x1fdf
    DB 055h ; 00001FAD push ebp
    DB 0E8h,0DFh,01Ch,000h,000h ; 00001FAE call 0x3c92
    DB 03Bh,0C3h ; 00001FB3 cmp eax, ebx
    DB 059h ; 00001FB5 pop ecx
    DB 089h,044h,024h,010h ; 00001FB6 mov dword ptr [esp + 0x10], eax
    DB 074h,023h ; 00001FBA je 0x1fdf
    DB 053h ; 00001FBC push ebx
    DB 053h ; 00001FBD push ebx
    DB 055h ; 00001FBE push ebp
    DB 050h ; 00001FBF push eax
    DB 0FFh,074h,024h,024h ; 00001FC0 push dword ptr [esp + 0x24]
    DB 056h ; 00001FC4 push esi
    DB 053h ; 00001FC5 push ebx
    DB 053h ; 00001FC6 push ebx
    DB 0FFh,0D7h ; 00001FC7 call edi
    DB 085h,0C0h ; 00001FC9 test eax, eax
    DB 075h,00Eh ; 00001FCB jne 0x1fdb
    DB 0FFh,074h,024h,010h ; 00001FCD push dword ptr [esp + 0x10]
    DB 0E8h,0FEh,0F8h,0FFh,0FFh ; 00001FD1 call 0x18d4
    DB 059h ; 00001FD6 pop ecx
    DB 089h,05Ch,024h,010h ; 00001FD7 mov dword ptr [esp + 0x10], ebx
    DB 08Bh,05Ch,024h,010h ; 00001FDB mov ebx, dword ptr [esp + 0x10]
    DB 056h ; 00001FDF push esi
    DB 0FFh,015h,06Ch,060h,000h,010h ; 00001FE0 call dword ptr [0x1000606c]
    DB 08Bh,0C3h ; 00001FE6 mov eax, ebx
    DB 0EBh,050h ; 00001FE8 jmp 0x203a
    DB 03Bh,0C5h ; 00001FEA cmp eax, ebp
    DB 074h,008h ; 00001FEC je 0x1ff6
    DB 03Bh,0C3h ; 00001FEE cmp eax, ebx
    DB 074h,004h ; 00001FF0 je 0x1ff6
    DB 033h,0C0h ; 00001FF2 xor eax, eax
    DB 0EBh,044h ; 00001FF4 jmp 0x203a
    DB 0FFh,015h,068h,060h,000h,010h ; 00001FF6 call dword ptr [0x10006068]
    DB 08Bh,0F0h ; 00001FFC mov esi, eax
    DB 03Bh,0F3h ; 00001FFE cmp esi, ebx
    DB 074h,0F0h ; 00002000 je 0x1ff2
    DB 038h,01Eh ; 00002002 cmp byte ptr [esi], bl
    DB 074h,00Ah ; 00002004 je 0x2010
    DB 040h ; 00002006 inc eax
    DB 038h,018h ; 00002007 cmp byte ptr [eax], bl
    DB 075h,0FBh ; 00002009 jne 0x2006
    DB 040h ; 0000200B inc eax
    DB 038h,018h ; 0000200C cmp byte ptr [eax], bl
    DB 075h,0F6h ; 0000200E jne 0x2006
    DB 02Bh,0C6h ; 00002010 sub eax, esi
    DB 040h ; 00002012 inc eax
    DB 08Bh,0E8h ; 00002013 mov ebp, eax
    DB 055h ; 00002015 push ebp
    DB 0E8h,077h,01Ch,000h,000h ; 00002016 call 0x3c92
    DB 08Bh,0F8h ; 0000201B mov edi, eax
    DB 03Bh,0FBh ; 0000201D cmp edi, ebx
    DB 059h ; 0000201F pop ecx
    DB 075h,004h ; 00002020 jne 0x2026
    DB 033h,0FFh ; 00002022 xor edi, edi
    DB 0EBh,00Bh ; 00002024 jmp 0x2031
    DB 055h ; 00002026 push ebp
    DB 056h ; 00002027 push esi
    DB 057h ; 00002028 push edi
    DB 0E8h,012h,01Eh,000h,000h ; 00002029 call 0x3e40
    DB 083h,0C4h,00Ch ; 0000202E add esp, 0xc
    DB 056h ; 00002031 push esi
    DB 0FFh,015h,064h,060h,000h,010h ; 00002032 call dword ptr [0x10006064]
    DB 08Bh,0C7h ; 00002038 mov eax, edi
    DB 05Fh ; 0000203A pop edi
    DB 05Eh ; 0000203B pop esi
    DB 05Dh ; 0000203C pop ebp
    DB 05Bh ; 0000203D pop ebx
    DB 059h ; 0000203E pop ecx
    DB 059h ; 0000203F pop ecx
    DB 0C3h ; 00002040 ret
    DB 06Ah,00Ch ; 00002041 push 0xc
    DB 068h,008h,062h,000h,010h ; 00002043 push 0x10006208
    DB 0E8h,02Fh,003h,000h,000h ; 00002048 call 0x237c
    DB 0C7h,045h,0E4h,0DCh,071h,000h,010h ; 0000204D mov dword ptr [ebp - 0x1c], 0x100071dc
    DB 081h,07Dh,0E4h,0DCh,071h,000h,010h ; 00002054 cmp dword ptr [ebp - 0x1c], 0x100071dc
    DB 073h,022h ; 0000205B jae 0x207f
    DB 083h,065h,0FCh,000h ; 0000205D and dword ptr [ebp - 4], 0
    DB 08Bh,045h,0E4h ; 00002061 mov eax, dword ptr [ebp - 0x1c]
    DB 08Bh,000h ; 00002064 mov eax, dword ptr [eax]
    DB 085h,0C0h ; 00002066 test eax, eax
    DB 074h,00Bh ; 00002068 je 0x2075
    DB 0FFh,0D0h ; 0000206A call eax
    DB 0EBh,007h ; 0000206C jmp 0x2075
    DB 033h,0C0h ; 0000206E xor eax, eax
    DB 040h ; 00002070 inc eax
    DB 0C3h ; 00002071 ret
    DB 08Bh,065h,0E8h ; 00002072 mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 00002075 or dword ptr [ebp - 4], 0xffffffff
    DB 083h,045h,0E4h,004h ; 00002079 add dword ptr [ebp - 0x1c], 4
    DB 0EBh,0D5h ; 0000207D jmp 0x2054
    DB 0E8h,033h,003h,000h,000h ; 0000207F call 0x23b7
    DB 0C3h ; 00002084 ret
    DB 06Ah,00Ch ; 00002085 push 0xc
    DB 068h,018h,062h,000h,010h ; 00002087 push 0x10006218
    DB 0E8h,0EBh,002h,000h,000h ; 0000208C call 0x237c
    DB 0C7h,045h,0E4h,0E4h,071h,000h,010h ; 00002091 mov dword ptr [ebp - 0x1c], 0x100071e4
    DB 081h,07Dh,0E4h,0E4h,071h,000h,010h ; 00002098 cmp dword ptr [ebp - 0x1c], 0x100071e4
    DB 073h,022h ; 0000209F jae 0x20c3
    DB 083h,065h,0FCh,000h ; 000020A1 and dword ptr [ebp - 4], 0
    DB 08Bh,045h,0E4h ; 000020A5 mov eax, dword ptr [ebp - 0x1c]
    DB 08Bh,000h ; 000020A8 mov eax, dword ptr [eax]
    DB 085h,0C0h ; 000020AA test eax, eax
    DB 074h,00Bh ; 000020AC je 0x20b9
    DB 0FFh,0D0h ; 000020AE call eax
    DB 0EBh,007h ; 000020B0 jmp 0x20b9
    DB 033h,0C0h ; 000020B2 xor eax, eax
    DB 040h ; 000020B4 inc eax
    DB 0C3h ; 000020B5 ret
    DB 08Bh,065h,0E8h ; 000020B6 mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 000020B9 or dword ptr [ebp - 4], 0xffffffff
    DB 083h,045h,0E4h,004h ; 000020BD add dword ptr [ebp - 0x1c], 4
    DB 0EBh,0D5h ; 000020C1 jmp 0x2098
    DB 0E8h,0EFh,002h,000h,000h ; 000020C3 call 0x23b7
    DB 0C3h ; 000020C8 ret
    DB 083h,03Dh,020h,089h,000h,010h,002h ; 000020C9 cmp dword ptr [0x10008920], 2
    DB 075h,00Dh ; 000020D0 jne 0x20df
    DB 083h,03Dh,02Ch,089h,000h,010h,005h ; 000020D2 cmp dword ptr [0x1000892c], 5
    DB 072h,004h ; 000020D9 jb 0x20df
    DB 033h,0C0h ; 000020DB xor eax, eax
    DB 040h ; 000020DD inc eax
    DB 0C3h ; 000020DE ret
    DB 06Ah,003h ; 000020DF push 3
    DB 058h ; 000020E1 pop eax
    DB 0C3h ; 000020E2 ret
    DB 033h,0C0h ; 000020E3 xor eax, eax
    DB 039h,044h,024h,004h ; 000020E5 cmp dword ptr [esp + 4], eax
    DB 06Ah,000h ; 000020E9 push 0
    DB 00Fh,094h,0C0h ; 000020EB sete al
    DB 068h,000h,010h,000h,000h ; 000020EE push 0x1000
    DB 050h ; 000020F3 push eax
    DB 0FFh,015h,07Ch,060h,000h,010h ; 000020F4 call dword ptr [0x1000607c]
    DB 085h,0C0h ; 000020FA test eax, eax
    DB 0A3h,000h,090h,000h,010h ; 000020FC mov dword ptr [0x10009000], eax
    DB 074h,02Ah ; 00002101 je 0x212d
    DB 0E8h,0C1h,0FFh,0FFh,0FFh ; 00002103 call 0x20c9
    DB 083h,0F8h,003h ; 00002108 cmp eax, 3
    DB 0A3h,004h,090h,000h,010h ; 0000210B mov dword ptr [0x10009004], eax
    DB 075h,01Eh ; 00002110 jne 0x2130
    DB 068h,0F8h,003h,000h,000h ; 00002112 push 0x3f8
    DB 0E8h,089h,00Eh,000h,000h ; 00002117 call 0x2fa5
    DB 085h,0C0h ; 0000211C test eax, eax
    DB 059h ; 0000211E pop ecx
    DB 075h,00Fh ; 0000211F jne 0x2130
    DB 0FFh,035h,000h,090h,000h,010h ; 00002121 push dword ptr [0x10009000]
    DB 0FFh,015h,078h,060h,000h,010h ; 00002127 call dword ptr [0x10006078]
    DB 033h,0C0h ; 0000212D xor eax, eax
    DB 0C3h ; 0000212F ret
    DB 033h,0C0h ; 00002130 xor eax, eax
    DB 040h ; 00002132 inc eax
    DB 0C3h ; 00002133 ret
    DB 083h,03Dh,004h,090h,000h,010h,003h ; 00002134 cmp dword ptr [0x10009004], 3
    DB 075h,069h ; 0000213B jne 0x21a6
    DB 053h ; 0000213D push ebx
    DB 033h,0DBh ; 0000213E xor ebx, ebx
    DB 039h,01Dh,0B4h,08Dh,000h,010h ; 00002140 cmp dword ptr [0x10008db4], ebx
    DB 055h ; 00002146 push ebp
    DB 08Bh,02Dh,048h,060h,000h,010h ; 00002147 mov ebp, dword ptr [0x10006048]
    DB 07Eh,045h ; 0000214D jle 0x2194
    DB 056h ; 0000214F push esi
    DB 08Bh,035h,0B8h,08Dh,000h,010h ; 00002150 mov esi, dword ptr [0x10008db8]
    DB 057h ; 00002156 push edi
    DB 08Bh,03Dh,080h,060h,000h,010h ; 00002157 mov edi, dword ptr [0x10006080]
    DB 083h,0C6h,00Ch ; 0000215D add esi, 0xc
    DB 068h,000h,040h,000h,000h ; 00002160 push 0x4000
    DB 068h,000h,000h,010h,000h ; 00002165 push 0x100000
    DB 0FFh,036h ; 0000216A push dword ptr [esi]
    DB 0FFh,0D7h ; 0000216C call edi
    DB 068h,000h,080h,000h,000h ; 0000216E push 0x8000
    DB 06Ah,000h ; 00002173 push 0
    DB 0FFh,036h ; 00002175 push dword ptr [esi]
    DB 0FFh,0D7h ; 00002177 call edi
    DB 0FFh,076h,004h ; 00002179 push dword ptr [esi + 4]
    DB 06Ah,000h ; 0000217C push 0
    DB 0FFh,035h,000h,090h,000h,010h ; 0000217E push dword ptr [0x10009000]
    DB 0FFh,0D5h ; 00002184 call ebp
    DB 083h,0C6h,014h ; 00002186 add esi, 0x14
    DB 043h ; 00002189 inc ebx
    DB 03Bh,01Dh,0B4h,08Dh,000h,010h ; 0000218A cmp ebx, dword ptr [0x10008db4]
    DB 07Ch,0CEh ; 00002190 jl 0x2160
    DB 05Fh ; 00002192 pop edi
    DB 05Eh ; 00002193 pop esi
    DB 0FFh,035h,0B8h,08Dh,000h,010h ; 00002194 push dword ptr [0x10008db8]
    DB 06Ah,000h ; 0000219A push 0
    DB 0FFh,035h,000h,090h,000h,010h ; 0000219C push dword ptr [0x10009000]
    DB 0FFh,0D5h ; 000021A2 call ebp
    DB 05Dh ; 000021A4 pop ebp
    DB 05Bh ; 000021A5 pop ebx
    DB 0FFh,035h,000h,090h,000h,010h ; 000021A6 push dword ptr [0x10009000]
    DB 0FFh,015h,078h,060h,000h,010h ; 000021AC call dword ptr [0x10006078]
    DB 0C3h ; 000021B2 ret
    DB 0CCh ; 000021B3 int3
    DB 0CCh ; 000021B4 int3
    DB 0CCh ; 000021B5 int3
    DB 0CCh ; 000021B6 int3
    DB 0CCh ; 000021B7 int3
    DB 0CCh ; 000021B8 int3
    DB 0CCh ; 000021B9 int3
    DB 0CCh ; 000021BA int3
    DB 0CCh ; 000021BB int3
    DB 0CCh ; 000021BC int3
    DB 0CCh ; 000021BD int3
    DB 0CCh ; 000021BE int3
    DB 0CCh ; 000021BF int3
    DB 03Dh,000h,010h,000h,000h ; 000021C0 cmp eax, 0x1000
    DB 073h,00Eh ; 000021C5 jae 0x21d5
    DB 0F7h,0D8h ; 000021C7 neg eax
    DB 003h,0C4h ; 000021C9 add eax, esp
    DB 083h,0C0h,004h ; 000021CB add eax, 4
    DB 085h,000h ; 000021CE test dword ptr [eax], eax
    DB 094h ; 000021D0 xchg esp, eax
    DB 08Bh,000h ; 000021D1 mov eax, dword ptr [eax]
    DB 050h ; 000021D3 push eax
    DB 0C3h ; 000021D4 ret
    DB 051h ; 000021D5 push ecx
    DB 08Dh,04Ch,024h,008h ; 000021D6 lea ecx, [esp + 8]
    DB 081h,0E9h,000h,010h,000h,000h ; 000021DA sub ecx, 0x1000
    DB 02Dh,000h,010h,000h,000h ; 000021E0 sub eax, 0x1000
    DB 085h,001h ; 000021E5 test dword ptr [ecx], eax
    DB 03Dh,000h,010h,000h,000h ; 000021E7 cmp eax, 0x1000
    DB 073h,0ECh ; 000021EC jae 0x21da
    DB 02Bh,0C8h ; 000021EE sub ecx, eax
    DB 08Bh,0C4h ; 000021F0 mov eax, esp
    DB 085h,001h ; 000021F2 test dword ptr [ecx], eax
    DB 08Bh,0E1h ; 000021F4 mov esp, ecx
    DB 08Bh,008h ; 000021F6 mov ecx, dword ptr [eax]
    DB 08Bh,040h,004h ; 000021F8 mov eax, dword ptr [eax + 4]
    DB 050h ; 000021FB push eax
    DB 0C3h ; 000021FC ret
    DB 055h ; 000021FD push ebp
    DB 08Bh,0ECh ; 000021FE mov ebp, esp
    DB 051h ; 00002200 push ecx
    DB 053h ; 00002201 push ebx
    DB 056h ; 00002202 push esi
    DB 057h ; 00002203 push edi
    DB 0E8h,0F5h,0F3h,0FFh,0FFh ; 00002204 call 0x15fe
    DB 08Bh,07Dh,008h ; 00002209 mov edi, dword ptr [ebp + 8]
    DB 08Bh,0F0h ; 0000220C mov esi, eax
    DB 08Bh,056h,054h ; 0000220E mov edx, dword ptr [esi + 0x54]
    DB 0A1h,0F4h,080h,000h,010h ; 00002211 mov eax, dword ptr [0x100080f4]
    DB 08Bh,0CAh ; 00002216 mov ecx, edx
    DB 039h,039h ; 00002218 cmp dword ptr [ecx], edi
    DB 074h,00Dh ; 0000221A je 0x2229
    DB 08Dh,01Ch,040h ; 0000221C lea ebx, [eax + eax*2]
    DB 083h,0C1h,00Ch ; 0000221F add ecx, 0xc
    DB 08Dh,01Ch,09Ah ; 00002222 lea ebx, [edx + ebx*4]
    DB 03Bh,0CBh ; 00002225 cmp ecx, ebx
    DB 072h,0EFh ; 00002227 jb 0x2218
    DB 08Dh,004h,040h ; 00002229 lea eax, [eax + eax*2]
    DB 08Dh,004h,082h ; 0000222C lea eax, [edx + eax*4]
    DB 03Bh,0C8h ; 0000222F cmp ecx, eax
    DB 073h,004h ; 00002231 jae 0x2237
    DB 039h,039h ; 00002233 cmp dword ptr [ecx], edi
    DB 074h,002h ; 00002235 je 0x2239
    DB 033h,0C9h ; 00002237 xor ecx, ecx
    DB 085h,0C9h ; 00002239 test ecx, ecx
    DB 00Fh,084h,012h,001h,000h,000h ; 0000223B je 0x2353
    DB 08Bh,059h,008h ; 00002241 mov ebx, dword ptr [ecx + 8]
    DB 085h,0DBh ; 00002244 test ebx, ebx
    DB 089h,05Dh,008h ; 00002246 mov dword ptr [ebp + 8], ebx
    DB 00Fh,084h,004h,001h,000h,000h ; 00002249 je 0x2353
    DB 083h,0FBh,005h ; 0000224F cmp ebx, 5
    DB 075h,00Ch ; 00002252 jne 0x2260
    DB 083h,061h,008h,000h ; 00002254 and dword ptr [ecx + 8], 0
    DB 033h,0C0h ; 00002258 xor eax, eax
    DB 040h ; 0000225A inc eax
    DB 0E9h,0FCh,000h,000h,000h ; 0000225B jmp 0x235c
    DB 083h,0FBh,001h ; 00002260 cmp ebx, 1
    DB 00Fh,084h,0E5h,000h,000h,000h ; 00002263 je 0x234e
    DB 08Bh,046h,058h ; 00002269 mov eax, dword ptr [esi + 0x58]
    DB 089h,045h,0FCh ; 0000226C mov dword ptr [ebp - 4], eax
    DB 08Bh,045h,00Ch ; 0000226F mov eax, dword ptr [ebp + 0xc]
    DB 089h,046h,058h ; 00002272 mov dword ptr [esi + 0x58], eax
    DB 08Bh,041h,004h ; 00002275 mov eax, dword ptr [ecx + 4]
    DB 083h,0F8h,008h ; 00002278 cmp eax, 8
    DB 00Fh,085h,0BFh,000h,000h,000h ; 0000227B jne 0x2340
    DB 08Bh,015h,0E8h,080h,000h,010h ; 00002281 mov edx, dword ptr [0x100080e8]
    DB 0A1h,0ECh,080h,000h,010h ; 00002287 mov eax, dword ptr [0x100080ec]
    DB 003h,0C2h ; 0000228C add eax, edx
    DB 03Bh,0D0h ; 0000228E cmp edx, eax
    DB 07Dh,027h ; 00002290 jge 0x22b9
    DB 08Dh,004h,052h ; 00002292 lea eax, [edx + edx*2]
    DB 0C1h,0E0h,002h ; 00002295 shl eax, 2
    DB 08Bh,07Eh,054h ; 00002298 mov edi, dword ptr [esi + 0x54]
    DB 083h,064h,038h,008h,000h ; 0000229B and dword ptr [eax + edi + 8], 0
    DB 08Bh,03Dh,0E8h,080h,000h,010h ; 000022A0 mov edi, dword ptr [0x100080e8]
    DB 08Bh,01Dh,0ECh,080h,000h,010h ; 000022A6 mov ebx, dword ptr [0x100080ec]
    DB 042h ; 000022AC inc edx
    DB 003h,0DFh ; 000022AD add ebx, edi
    DB 083h,0C0h,00Ch ; 000022AF add eax, 0xc
    DB 03Bh,0D3h ; 000022B2 cmp edx, ebx
    DB 07Ch,0E2h ; 000022B4 jl 0x2298
    DB 08Bh,05Dh,008h ; 000022B6 mov ebx, dword ptr [ebp + 8]
    DB 08Bh,009h ; 000022B9 mov ecx, dword ptr [ecx]
    DB 081h,0F9h,08Eh,000h,000h,0C0h ; 000022BB cmp ecx, 0xc000008e
    DB 08Bh,07Eh,05Ch ; 000022C1 mov edi, dword ptr [esi + 0x5c]
    DB 075h,009h ; 000022C4 jne 0x22cf
    DB 0C7h,046h,05Ch,083h,000h,000h,000h ; 000022C6 mov dword ptr [esi + 0x5c], 0x83
    DB 0EBh,064h ; 000022CD jmp 0x2333
    DB 081h,0F9h,090h,000h,000h,0C0h ; 000022CF cmp ecx, 0xc0000090
    DB 075h,009h ; 000022D5 jne 0x22e0
    DB 0C7h,046h,05Ch,081h,000h,000h,000h ; 000022D7 mov dword ptr [esi + 0x5c], 0x81
    DB 0EBh,053h ; 000022DE jmp 0x2333
    DB 081h,0F9h,091h,000h,000h,0C0h ; 000022E0 cmp ecx, 0xc0000091
    DB 075h,009h ; 000022E6 jne 0x22f1
    DB 0C7h,046h,05Ch,084h,000h,000h,000h ; 000022E8 mov dword ptr [esi + 0x5c], 0x84
    DB 0EBh,042h ; 000022EF jmp 0x2333
    DB 081h,0F9h,093h,000h,000h,0C0h ; 000022F1 cmp ecx, 0xc0000093
    DB 075h,009h ; 000022F7 jne 0x2302
    DB 0C7h,046h,05Ch,085h,000h,000h,000h ; 000022F9 mov dword ptr [esi + 0x5c], 0x85
    DB 0EBh,031h ; 00002300 jmp 0x2333
    DB 081h,0F9h,08Dh,000h,000h,0C0h ; 00002302 cmp ecx, 0xc000008d
    DB 075h,009h ; 00002308 jne 0x2313
    DB 0C7h,046h,05Ch,082h,000h,000h,000h ; 0000230A mov dword ptr [esi + 0x5c], 0x82
    DB 0EBh,020h ; 00002311 jmp 0x2333
    DB 081h,0F9h,08Fh,000h,000h,0C0h ; 00002313 cmp ecx, 0xc000008f
    DB 075h,009h ; 00002319 jne 0x2324
    DB 0C7h,046h,05Ch,086h,000h,000h,000h ; 0000231B mov dword ptr [esi + 0x5c], 0x86
    DB 0EBh,00Fh ; 00002322 jmp 0x2333
    DB 081h,0F9h,092h,000h,000h,0C0h ; 00002324 cmp ecx, 0xc0000092
    DB 075h,007h ; 0000232A jne 0x2333
    DB 0C7h,046h,05Ch,08Ah,000h,000h,000h ; 0000232C mov dword ptr [esi + 0x5c], 0x8a
    DB 0FFh,076h,05Ch ; 00002333 push dword ptr [esi + 0x5c]
    DB 06Ah,008h ; 00002336 push 8
    DB 0FFh,0D3h ; 00002338 call ebx
    DB 059h ; 0000233A pop ecx
    DB 089h,07Eh,05Ch ; 0000233B mov dword ptr [esi + 0x5c], edi
    DB 0EBh,007h ; 0000233E jmp 0x2347
    DB 083h,061h,008h,000h ; 00002340 and dword ptr [ecx + 8], 0
    DB 050h ; 00002344 push eax
    DB 0FFh,0D3h ; 00002345 call ebx
    DB 08Bh,045h,0FCh ; 00002347 mov eax, dword ptr [ebp - 4]
    DB 059h ; 0000234A pop ecx
    DB 089h,046h,058h ; 0000234B mov dword ptr [esi + 0x58], eax
    DB 083h,0C8h,0FFh ; 0000234E or eax, 0xffffffff
    DB 0EBh,009h ; 00002351 jmp 0x235c
    DB 0FFh,075h,00Ch ; 00002353 push dword ptr [ebp + 0xc]
    DB 0FFh,015h,084h,060h,000h,010h ; 00002356 call dword ptr [0x10006084]
    DB 05Fh ; 0000235C pop edi
    DB 05Eh ; 0000235D pop esi
    DB 05Bh ; 0000235E pop ebx
    DB 0C9h ; 0000235F leave
    DB 0C3h ; 00002360 ret
    DB 0B8h,063h,073h,06Dh,0E0h ; 00002361 mov eax, 0xe06d7363
    DB 039h,044h,024h,004h ; 00002366 cmp dword ptr [esp + 4], eax
    DB 075h,00Dh ; 0000236A jne 0x2379
    DB 0FFh,074h,024h,008h ; 0000236C push dword ptr [esp + 8]
    DB 050h ; 00002370 push eax
    DB 0E8h,087h,0FEh,0FFh,0FFh ; 00002371 call 0x21fd
    DB 059h ; 00002376 pop ecx
    DB 059h ; 00002377 pop ecx
    DB 0C3h ; 00002378 ret
    DB 033h,0C0h ; 00002379 xor eax, eax
    DB 0C3h ; 0000237B ret
    DB 068h,0D0h,023h,000h,010h ; 0000237C push 0x100023d0
    DB 064h,0A1h,000h,000h,000h,000h ; 00002381 mov eax, dword ptr fs:[0]
    DB 050h ; 00002387 push eax
    DB 08Bh,044h,024h,010h ; 00002388 mov eax, dword ptr [esp + 0x10]
    DB 089h,06Ch,024h,010h ; 0000238C mov dword ptr [esp + 0x10], ebp
    DB 08Dh,06Ch,024h,010h ; 00002390 lea ebp, [esp + 0x10]
    DB 02Bh,0E0h ; 00002394 sub esp, eax
    DB 053h ; 00002396 push ebx
    DB 056h ; 00002397 push esi
    DB 057h ; 00002398 push edi
    DB 08Bh,045h,0F8h ; 00002399 mov eax, dword ptr [ebp - 8]
    DB 089h,065h,0E8h ; 0000239C mov dword ptr [ebp - 0x18], esp
    DB 050h ; 0000239F push eax
    DB 08Bh,045h,0FCh ; 000023A0 mov eax, dword ptr [ebp - 4]
    DB 0C7h,045h,0FCh,0FFh,0FFh,0FFh,0FFh ; 000023A3 mov dword ptr [ebp - 4], 0xffffffff
    DB 089h,045h,0F8h ; 000023AA mov dword ptr [ebp - 8], eax
    DB 08Dh,045h,0F0h ; 000023AD lea eax, [ebp - 0x10]
    DB 064h,0A3h,000h,000h,000h,000h ; 000023B0 mov dword ptr fs:[0], eax
    DB 0C3h ; 000023B6 ret
    DB 08Bh,04Dh,0F0h ; 000023B7 mov ecx, dword ptr [ebp - 0x10]
    DB 064h,089h,00Dh,000h,000h,000h,000h ; 000023BA mov dword ptr fs:[0], ecx
    DB 059h ; 000023C1 pop ecx
    DB 05Fh ; 000023C2 pop edi
    DB 05Eh ; 000023C3 pop esi
    DB 05Bh ; 000023C4 pop ebx
    DB 0C9h ; 000023C5 leave
    DB 051h ; 000023C6 push ecx
    DB 0C3h ; 000023C7 ret
    DB 056h ; 000023C8 push esi
    DB 043h ; 000023C9 inc ebx
    DB 032h,030h ; 000023CA xor dh, byte ptr [eax]
    DB 058h ; 000023CC pop eax
    DB 043h ; 000023CD inc ebx
    DB 030h,030h ; 000023CE xor byte ptr [eax], dh
    DB 055h ; 000023D0 push ebp
    DB 08Bh,0ECh ; 000023D1 mov ebp, esp
    DB 083h,0ECh,008h ; 000023D3 sub esp, 8
    DB 053h ; 000023D6 push ebx
    DB 056h ; 000023D7 push esi
    DB 057h ; 000023D8 push edi
    DB 055h ; 000023D9 push ebp
    DB 0FCh ; 000023DA cld
    DB 08Bh,05Dh,00Ch ; 000023DB mov ebx, dword ptr [ebp + 0xc]
    DB 08Bh,045h,008h ; 000023DE mov eax, dword ptr [ebp + 8]
    DB 0F7h,040h,004h,006h,000h,000h,000h ; 000023E1 test dword ptr [eax + 4], 6
    DB 00Fh,085h,0ABh,000h,000h,000h ; 000023E8 jne 0x2499
    DB 089h,045h,0F8h ; 000023EE mov dword ptr [ebp - 8], eax
    DB 08Bh,045h,010h ; 000023F1 mov eax, dword ptr [ebp + 0x10]
    DB 089h,045h,0FCh ; 000023F4 mov dword ptr [ebp - 4], eax
    DB 08Dh,045h,0F8h ; 000023F7 lea eax, [ebp - 8]
    DB 089h,043h,0FCh ; 000023FA mov dword ptr [ebx - 4], eax
    DB 08Bh,073h,00Ch ; 000023FD mov esi, dword ptr [ebx + 0xc]
    DB 08Bh,07Bh,008h ; 00002400 mov edi, dword ptr [ebx + 8]
    DB 053h ; 00002403 push ebx
    DB 0E8h,065h,01Eh,000h,000h ; 00002404 call 0x426e
    DB 083h,0C4h,004h ; 00002409 add esp, 4
    DB 00Bh,0C0h ; 0000240C or eax, eax
    DB 074h,07Bh ; 0000240E je 0x248b
    DB 083h,0FEh,0FFh ; 00002410 cmp esi, -1
    DB 074h,07Dh ; 00002413 je 0x2492
    DB 08Dh,00Ch,076h ; 00002415 lea ecx, [esi + esi*2]
    DB 08Bh,044h,08Fh,004h ; 00002418 mov eax, dword ptr [edi + ecx*4 + 4]
    DB 00Bh,0C0h ; 0000241C or eax, eax
    DB 074h,059h ; 0000241E je 0x2479
    DB 056h ; 00002420 push esi
    DB 055h ; 00002421 push ebp
    DB 08Dh,06Bh,010h ; 00002422 lea ebp, [ebx + 0x10]
    DB 033h,0DBh ; 00002425 xor ebx, ebx
    DB 033h,0C9h ; 00002427 xor ecx, ecx
    DB 033h,0D2h ; 00002429 xor edx, edx
    DB 033h,0F6h ; 0000242B xor esi, esi
    DB 033h,0FFh ; 0000242D xor edi, edi
    DB 0FFh,0D0h ; 0000242F call eax
    DB 05Dh ; 00002431 pop ebp
    DB 05Eh ; 00002432 pop esi
    DB 08Bh,05Dh,00Ch ; 00002433 mov ebx, dword ptr [ebp + 0xc]
    DB 00Bh,0C0h ; 00002436 or eax, eax
    DB 074h,03Fh ; 00002438 je 0x2479
    DB 078h,048h ; 0000243A js 0x2484
    DB 08Bh,07Bh,008h ; 0000243C mov edi, dword ptr [ebx + 8]
    DB 053h ; 0000243F push ebx
    DB 0E8h,03Bh,01Dh,000h,000h ; 00002440 call 0x4180
    DB 083h,0C4h,004h ; 00002445 add esp, 4
    DB 08Dh,06Bh,010h ; 00002448 lea ebp, [ebx + 0x10]
    DB 056h ; 0000244B push esi
    DB 053h ; 0000244C push ebx
    DB 0E8h,070h,01Dh,000h,000h ; 0000244D call 0x41c2
    DB 083h,0C4h,008h ; 00002452 add esp, 8
    DB 08Dh,00Ch,076h ; 00002455 lea ecx, [esi + esi*2]
    DB 06Ah,001h ; 00002458 push 1
    DB 08Bh,044h,08Fh,008h ; 0000245A mov eax, dword ptr [edi + ecx*4 + 8]
    DB 0E8h,0F3h,01Dh,000h,000h ; 0000245E call 0x4256
    DB 08Bh,004h,08Fh ; 00002463 mov eax, dword ptr [edi + ecx*4]
    DB 089h,043h,00Ch ; 00002466 mov dword ptr [ebx + 0xc], eax
    DB 08Bh,044h,08Fh,008h ; 00002469 mov eax, dword ptr [edi + ecx*4 + 8]
    DB 033h,0DBh ; 0000246D xor ebx, ebx
    DB 033h,0C9h ; 0000246F xor ecx, ecx
    DB 033h,0D2h ; 00002471 xor edx, edx
    DB 033h,0F6h ; 00002473 xor esi, esi
    DB 033h,0FFh ; 00002475 xor edi, edi
    DB 0FFh,0D0h ; 00002477 call eax
    DB 08Bh,07Bh,008h ; 00002479 mov edi, dword ptr [ebx + 8]
    DB 08Dh,00Ch,076h ; 0000247C lea ecx, [esi + esi*2]
    DB 08Bh,034h,08Fh ; 0000247F mov esi, dword ptr [edi + ecx*4]
    DB 0EBh,08Ch ; 00002482 jmp 0x2410
    DB 0B8h,000h,000h,000h,000h ; 00002484 mov eax, 0
    DB 0EBh,023h ; 00002489 jmp 0x24ae
    DB 08Bh,045h,008h ; 0000248B mov eax, dword ptr [ebp + 8]
    DB 083h,048h,004h,008h ; 0000248E or dword ptr [eax + 4], 8
    DB 0B8h,001h,000h,000h,000h ; 00002492 mov eax, 1
    DB 0EBh,015h ; 00002497 jmp 0x24ae
    DB 055h ; 00002499 push ebp
    DB 08Dh,06Bh,010h ; 0000249A lea ebp, [ebx + 0x10]
    DB 06Ah,0FFh ; 0000249D push -1
    DB 053h ; 0000249F push ebx
    DB 0E8h,01Dh,01Dh,000h,000h ; 000024A0 call 0x41c2
    DB 083h,0C4h,008h ; 000024A5 add esp, 8
    DB 05Dh ; 000024A8 pop ebp
    DB 0B8h,001h,000h,000h,000h ; 000024A9 mov eax, 1
    DB 05Dh ; 000024AE pop ebp
    DB 05Fh ; 000024AF pop edi
    DB 05Eh ; 000024B0 pop esi
    DB 05Bh ; 000024B1 pop ebx
    DB 08Bh,0E5h ; 000024B2 mov esp, ebp
    DB 05Dh ; 000024B4 pop ebp
    DB 0C3h ; 000024B5 ret
    DB 055h ; 000024B6 push ebp
    DB 08Bh,04Ch,024h,008h ; 000024B7 mov ecx, dword ptr [esp + 8]
    DB 08Bh,029h ; 000024BB mov ebp, dword ptr [ecx]
    DB 08Bh,041h,01Ch ; 000024BD mov eax, dword ptr [ecx + 0x1c]
    DB 050h ; 000024C0 push eax
    DB 08Bh,041h,018h ; 000024C1 mov eax, dword ptr [ecx + 0x18]
    DB 050h ; 000024C4 push eax
    DB 0E8h,0F8h,01Ch,000h,000h ; 000024C5 call 0x41c2
    DB 083h,0C4h,008h ; 000024CA add esp, 8
    DB 05Dh ; 000024CD pop ebp
    DB 0C2h,004h,000h ; 000024CE ret 4
    DB 055h ; 000024D1 push ebp
    DB 08Dh,0ACh,024h,074h,0FFh,0FFh,0FFh ; 000024D2 lea ebp, [esp - 0x8c]
    DB 081h,0ECh,00Ch,001h,000h,000h ; 000024D9 sub esp, 0x10c
    DB 0A1h,050h,085h,000h,010h ; 000024DF mov eax, dword ptr [0x10008550]
    DB 08Bh,08Dh,094h,000h,000h,000h ; 000024E4 mov ecx, dword ptr [ebp + 0x94]
    DB 053h ; 000024EA push ebx
    DB 056h ; 000024EB push esi
    DB 089h,085h,088h,000h,000h,000h ; 000024EC mov dword ptr [ebp + 0x88], eax
    DB 033h,0D2h ; 000024F2 xor edx, edx
    DB 057h ; 000024F4 push edi
    DB 033h,0C0h ; 000024F5 xor eax, eax
    DB 03Bh,00Ch,0C5h,0F8h,080h,000h,010h ; 000024F7 cmp ecx, dword ptr [eax*8 + 0x100080f8]
    DB 074h,006h ; 000024FE je 0x2506
    DB 040h ; 00002500 inc eax
    DB 083h,0F8h,013h ; 00002501 cmp eax, 0x13
    DB 072h,0F1h ; 00002504 jb 0x24f7
    DB 08Bh,0F0h ; 00002506 mov esi, eax
    DB 0C1h,0E6h,003h ; 00002508 shl esi, 3
    DB 03Bh,08Eh,0F8h,080h,000h,010h ; 0000250B cmp ecx, dword ptr [esi + 0x100080f8]
    DB 00Fh,085h,015h,001h,000h,000h ; 00002511 jne 0x262c
    DB 0A1h,014h,089h,000h,010h ; 00002517 mov eax, dword ptr [0x10008914]
    DB 083h,0F8h,001h ; 0000251C cmp eax, 1
    DB 00Fh,084h,0DFh,000h,000h,000h ; 0000251F je 0x2604
    DB 03Bh,0C2h ; 00002525 cmp eax, edx
    DB 075h,00Dh ; 00002527 jne 0x2536
    DB 083h,03Dh,018h,089h,000h,010h,001h ; 00002529 cmp dword ptr [0x10008918], 1
    DB 00Fh,084h,0CEh,000h,000h,000h ; 00002530 je 0x2604
    DB 081h,0F9h,0FCh,000h,000h,000h ; 00002536 cmp ecx, 0xfc
    DB 00Fh,084h,0EAh,000h,000h,000h ; 0000253C je 0x262c
    DB 068h,004h,001h,000h,000h ; 00002542 push 0x104
    DB 08Dh,045h,080h ; 00002547 lea eax, [ebp - 0x80]
    DB 050h ; 0000254A push eax
    DB 052h ; 0000254B push edx
    DB 088h,095h,084h,000h,000h,000h ; 0000254C mov byte ptr [ebp + 0x84], dl
    DB 0FFh,015h,060h,060h,000h,010h ; 00002552 call dword ptr [0x10006060]
    DB 085h,0C0h ; 00002558 test eax, eax
    DB 075h,010h ; 0000255A jne 0x256c
    DB 08Dh,045h,080h ; 0000255C lea eax, [ebp - 0x80]
    DB 068h,014h,066h,000h,010h ; 0000255F push 0x10006614
    DB 050h ; 00002564 push eax
    DB 0E8h,046h,017h,000h,000h ; 00002565 call 0x3cb0
    DB 059h ; 0000256A pop ecx
    DB 059h ; 0000256B pop ecx
    DB 08Dh,07Dh,080h ; 0000256C lea edi, [ebp - 0x80]
    DB 08Bh,0C7h ; 0000256F mov eax, edi
    DB 050h ; 00002571 push eax
    DB 0E8h,039h,018h,000h,000h ; 00002572 call 0x3db0
    DB 040h ; 00002577 inc eax
    DB 083h,0F8h,03Ch ; 00002578 cmp eax, 0x3c
    DB 059h ; 0000257B pop ecx
    DB 076h,022h ; 0000257C jbe 0x25a0
    DB 08Bh,0C7h ; 0000257E mov eax, edi
    DB 050h ; 00002580 push eax
    DB 0E8h,02Ah,018h,000h,000h ; 00002581 call 0x3db0
    DB 08Bh,0F8h ; 00002586 mov edi, eax
    DB 08Dh,045h,080h ; 00002588 lea eax, [ebp - 0x80]
    DB 083h,0E8h,03Bh ; 0000258B sub eax, 0x3b
    DB 06Ah,003h ; 0000258E push 3
    DB 003h,0F8h ; 00002590 add edi, eax
    DB 068h,010h,066h,000h,010h ; 00002592 push 0x10006610
    DB 057h ; 00002597 push edi
    DB 0E8h,0F3h,01Fh,000h,000h ; 00002598 call 0x4590
    DB 083h,0C4h,010h ; 0000259D add esp, 0x10
    DB 057h ; 000025A0 push edi
    DB 0E8h,00Ah,018h,000h,000h ; 000025A1 call 0x3db0
    DB 0FFh,0B6h,0FCh,080h,000h,010h ; 000025A6 push dword ptr [esi + 0x100080fc]
    DB 08Bh,0D8h ; 000025AC mov ebx, eax
    DB 0E8h,0FDh,017h,000h,000h ; 000025AE call 0x3db0
    DB 08Dh,044h,003h,01Ch ; 000025B3 lea eax, [ebx + eax + 0x1c]
    DB 059h ; 000025B7 pop ecx
    DB 083h,0C0h,003h ; 000025B8 add eax, 3
    DB 059h ; 000025BB pop ecx
    DB 083h,0E0h,0FCh ; 000025BC and eax, 0xfffffffc
    DB 0E8h,0FCh,0FBh,0FFh,0FFh ; 000025BF call 0x21c0
    DB 08Bh,0DCh ; 000025C4 mov ebx, esp
    DB 068h,0F4h,065h,000h,010h ; 000025C6 push 0x100065f4
    DB 053h ; 000025CB push ebx
    DB 0E8h,0DFh,016h,000h,000h ; 000025CC call 0x3cb0
    DB 057h ; 000025D1 push edi
    DB 053h ; 000025D2 push ebx
    DB 0E8h,0E8h,016h,000h,000h ; 000025D3 call 0x3cc0
    DB 068h,0F0h,065h,000h,010h ; 000025D8 push 0x100065f0
    DB 053h ; 000025DD push ebx
    DB 0E8h,0DDh,016h,000h,000h ; 000025DE call 0x3cc0
    DB 0FFh,0B6h,0FCh,080h,000h,010h ; 000025E3 push dword ptr [esi + 0x100080fc]
    DB 053h ; 000025E9 push ebx
    DB 0E8h,0D1h,016h,000h,000h ; 000025EA call 0x3cc0
    DB 068h,010h,020h,001h,000h ; 000025EF push 0x12010
    DB 068h,0C8h,065h,000h,010h ; 000025F4 push 0x100065c8
    DB 053h ; 000025F9 push ebx
    DB 0E8h,098h,01Eh,000h,000h ; 000025FA call 0x4497
    DB 083h,0C4h,02Ch ; 000025FF add esp, 0x2c
    DB 0EBh,028h ; 00002602 jmp 0x262c
    DB 052h ; 00002604 push edx
    DB 08Dh,085h,094h,000h,000h,000h ; 00002605 lea eax, [ebp + 0x94]
    DB 050h ; 0000260B push eax
    DB 08Dh,0B6h,0FCh,080h,000h,010h ; 0000260C lea esi, [esi + 0x100080fc]
    DB 0FFh,036h ; 00002612 push dword ptr [esi]
    DB 0E8h,097h,017h,000h,000h ; 00002614 call 0x3db0
    DB 059h ; 00002619 pop ecx
    DB 050h ; 0000261A push eax
    DB 0FFh,036h ; 0000261B push dword ptr [esi]
    DB 06Ah,0F4h ; 0000261D push -0xc
    DB 0FFh,015h,054h,060h,000h,010h ; 0000261F call dword ptr [0x10006054]
    DB 050h ; 00002625 push eax
    DB 0FFh,015h,088h,060h,000h,010h ; 00002626 call dword ptr [0x10006088]
    DB 08Dh,0A5h,074h,0FFh,0FFh,0FFh ; 0000262C lea esp, [ebp - 0x8c]
    DB 08Bh,08Dh,088h,000h,000h,000h ; 00002632 mov ecx, dword ptr [ebp + 0x88]
    DB 0E8h,0A8h,020h,000h,000h ; 00002638 call 0x46e5
    DB 05Fh ; 0000263D pop edi
    DB 05Eh ; 0000263E pop esi
    DB 05Bh ; 0000263F pop ebx
    DB 081h,0C5h,08Ch,000h,000h,000h ; 00002640 add ebp, 0x8c
    DB 0C9h ; 00002646 leave
    DB 0C3h ; 00002647 ret
    DB 0A1h,014h,089h,000h,010h ; 00002648 mov eax, dword ptr [0x10008914]
    DB 083h,0F8h,001h ; 0000264D cmp eax, 1
    DB 074h,00Dh ; 00002650 je 0x265f
    DB 085h,0C0h ; 00002652 test eax, eax
    DB 075h,02Ah ; 00002654 jne 0x2680
    DB 083h,03Dh,018h,089h,000h,010h,001h ; 00002656 cmp dword ptr [0x10008918], 1
    DB 075h,021h ; 0000265D jne 0x2680
    DB 068h,0FCh,000h,000h,000h ; 0000265F push 0xfc
    DB 0E8h,068h,0FEh,0FFh,0FFh ; 00002664 call 0x24d1
    DB 0A1h,084h,08Ah,000h,010h ; 00002669 mov eax, dword ptr [0x10008a84]
    DB 085h,0C0h ; 0000266E test eax, eax
    DB 059h ; 00002670 pop ecx
    DB 074h,002h ; 00002671 je 0x2675
    DB 0FFh,0D0h ; 00002673 call eax
    DB 068h,0FFh,000h,000h,000h ; 00002675 push 0xff
    DB 0E8h,052h,0FEh,0FFh,0FFh ; 0000267A call 0x24d1
    DB 059h ; 0000267F pop ecx
    DB 0C3h ; 00002680 ret
    DB 056h ; 00002681 push esi
    DB 057h ; 00002682 push edi
    DB 033h,0F6h ; 00002683 xor esi, esi
    DB 0BFh,088h,08Ah,000h,010h ; 00002685 mov edi, 0x10008a88
    DB 083h,03Ch,0F5h,094h,081h,000h,010h,001h ; 0000268A cmp dword ptr [esi*8 + 0x10008194], 1
    DB 075h,01Eh ; 00002692 jne 0x26b2
    DB 08Dh,004h,0F5h,090h,081h,000h,010h ; 00002694 lea eax, [esi*8 + 0x10008190]
    DB 089h,038h ; 0000269B mov dword ptr [eax], edi
    DB 068h,0A0h,00Fh,000h,000h ; 0000269D push 0xfa0
    DB 0FFh,030h ; 000026A2 push dword ptr [eax]
    DB 083h,0C7h,018h ; 000026A4 add edi, 0x18
    DB 0E8h,0B4h,014h,000h,000h ; 000026A7 call 0x3b60
    DB 085h,0C0h ; 000026AC test eax, eax
    DB 059h ; 000026AE pop ecx
    DB 059h ; 000026AF pop ecx
    DB 074h,00Ch ; 000026B0 je 0x26be
    DB 046h ; 000026B2 inc esi
    DB 083h,0FEh,024h ; 000026B3 cmp esi, 0x24
    DB 07Ch,0D2h ; 000026B6 jl 0x268a
    DB 033h,0C0h ; 000026B8 xor eax, eax
    DB 040h ; 000026BA inc eax
    DB 05Fh ; 000026BB pop edi
    DB 05Eh ; 000026BC pop esi
    DB 0C3h ; 000026BD ret
    DB 083h,024h,0F5h,090h,081h,000h,010h,000h ; 000026BE and dword ptr [esi*8 + 0x10008190], 0
    DB 033h,0C0h ; 000026C6 xor eax, eax
    DB 0EBh,0F1h ; 000026C8 jmp 0x26bb
    DB 053h ; 000026CA push ebx
    DB 08Bh,01Dh,05Ch,060h,000h,010h ; 000026CB mov ebx, dword ptr [0x1000605c]
    DB 056h ; 000026D1 push esi
    DB 0BEh,090h,081h,000h,010h ; 000026D2 mov esi, 0x10008190
    DB 057h ; 000026D7 push edi
    DB 08Bh,03Eh ; 000026D8 mov edi, dword ptr [esi]
    DB 085h,0FFh ; 000026DA test edi, edi
    DB 074h,013h ; 000026DC je 0x26f1
    DB 083h,07Eh,004h,001h ; 000026DE cmp dword ptr [esi + 4], 1
    DB 074h,00Dh ; 000026E2 je 0x26f1
    DB 057h ; 000026E4 push edi
    DB 0FFh,0D3h ; 000026E5 call ebx
    DB 057h ; 000026E7 push edi
    DB 0E8h,0E7h,0F1h,0FFh,0FFh ; 000026E8 call 0x18d4
    DB 083h,026h,000h ; 000026ED and dword ptr [esi], 0
    DB 059h ; 000026F0 pop ecx
    DB 083h,0C6h,008h ; 000026F1 add esi, 8
    DB 081h,0FEh,0B0h,082h,000h,010h ; 000026F4 cmp esi, 0x100082b0
    DB 07Ch,0DCh ; 000026FA jl 0x26d8
    DB 0BEh,090h,081h,000h,010h ; 000026FC mov esi, 0x10008190
    DB 05Fh ; 00002701 pop edi
    DB 08Bh,006h ; 00002702 mov eax, dword ptr [esi]
    DB 085h,0C0h ; 00002704 test eax, eax
    DB 074h,009h ; 00002706 je 0x2711
    DB 083h,07Eh,004h,001h ; 00002708 cmp dword ptr [esi + 4], 1
    DB 075h,003h ; 0000270C jne 0x2711
    DB 050h ; 0000270E push eax
    DB 0FFh,0D3h ; 0000270F call ebx
    DB 083h,0C6h,008h ; 00002711 add esi, 8
    DB 081h,0FEh,0B0h,082h,000h,010h ; 00002714 cmp esi, 0x100082b0
    DB 07Ch,0E6h ; 0000271A jl 0x2702
    DB 05Eh ; 0000271C pop esi
    DB 05Bh ; 0000271D pop ebx
    DB 0C3h ; 0000271E ret
    DB 055h ; 0000271F push ebp
    DB 08Bh,0ECh ; 00002720 mov ebp, esp
    DB 08Bh,045h,008h ; 00002722 mov eax, dword ptr [ebp + 8]
    DB 0FFh,034h,0C5h,090h,081h,000h,010h ; 00002725 push dword ptr [eax*8 + 0x10008190]
    DB 0FFh,015h,08Ch,060h,000h,010h ; 0000272C call dword ptr [0x1000608c]
    DB 05Dh ; 00002732 pop ebp
    DB 0C3h ; 00002733 ret
    DB 06Ah,008h ; 00002734 push 8
    DB 068h,030h,066h,000h,010h ; 00002736 push 0x10006630
    DB 0E8h,03Ch,0FCh,0FFh,0FFh ; 0000273B call 0x237c
    DB 08Bh,075h,008h ; 00002740 mov esi, dword ptr [ebp + 8]
    DB 08Dh,034h,0F5h,090h,081h,000h,010h ; 00002743 lea esi, [esi*8 + 0x10008190]
    DB 033h,0DBh ; 0000274A xor ebx, ebx
    DB 039h,01Eh ; 0000274C cmp dword ptr [esi], ebx
    DB 075h,072h ; 0000274E jne 0x27c2
    DB 06Ah,018h ; 00002750 push 0x18
    DB 0E8h,03Bh,015h,000h,000h ; 00002752 call 0x3c92
    DB 059h ; 00002757 pop ecx
    DB 08Bh,0F8h ; 00002758 mov edi, eax
    DB 03Bh,0FBh ; 0000275A cmp edi, ebx
    DB 075h,00Dh ; 0000275C jne 0x276b
    DB 0E8h,090h,01Fh,000h,000h ; 0000275E call 0x46f3
    DB 0C7h,000h,00Ch,000h,000h,000h ; 00002763 mov dword ptr [eax], 0xc
    DB 0EBh,03Fh ; 00002769 jmp 0x27aa
    DB 06Ah,00Ah ; 0000276B push 0xa
    DB 0E8h,062h,000h,000h,000h ; 0000276D call 0x27d4
    DB 059h ; 00002772 pop ecx
    DB 089h,05Dh,0FCh ; 00002773 mov dword ptr [ebp - 4], ebx
    DB 039h,01Eh ; 00002776 cmp dword ptr [esi], ebx
    DB 075h,038h ; 00002778 jne 0x27b2
    DB 068h,0A0h,00Fh,000h,000h ; 0000277A push 0xfa0
    DB 057h ; 0000277F push edi
    DB 0E8h,0DBh,013h,000h,000h ; 00002780 call 0x3b60
    DB 059h ; 00002785 pop ecx
    DB 059h ; 00002786 pop ecx
    DB 085h,0C0h ; 00002787 test eax, eax
    DB 075h,023h ; 00002789 jne 0x27ae
    DB 057h ; 0000278B push edi
    DB 0E8h,043h,0F1h,0FFh,0FFh ; 0000278C call 0x18d4
    DB 0E8h,05Dh,01Fh,000h,000h ; 00002791 call 0x46f3
    DB 0C7h,000h,00Ch,000h,000h,000h ; 00002796 mov dword ptr [eax], 0xc
    DB 06Ah,0FFh ; 0000279C push -1
    DB 08Dh,045h,0F0h ; 0000279E lea eax, [ebp - 0x10]
    DB 050h ; 000027A1 push eax
    DB 0E8h,01Bh,01Ah,000h,000h ; 000027A2 call 0x41c2
    DB 083h,0C4h,00Ch ; 000027A7 add esp, 0xc
    DB 033h,0C0h ; 000027AA xor eax, eax
    DB 0EBh,017h ; 000027AC jmp 0x27c5
    DB 089h,03Eh ; 000027AE mov dword ptr [esi], edi
    DB 0EBh,007h ; 000027B0 jmp 0x27b9
    DB 057h ; 000027B2 push edi
    DB 0E8h,01Ch,0F1h,0FFh,0FFh ; 000027B3 call 0x18d4
    DB 059h ; 000027B8 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 000027B9 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 000027BD call 0x27cb
    DB 033h,0C0h ; 000027C2 xor eax, eax
    DB 040h ; 000027C4 inc eax
    DB 0E8h,0EDh,0FBh,0FFh,0FFh ; 000027C5 call 0x23b7
    DB 0C3h ; 000027CA ret
    DB 06Ah,00Ah ; 000027CB push 0xa
    DB 0E8h,04Dh,0FFh,0FFh,0FFh ; 000027CD call 0x271f
    DB 059h ; 000027D2 pop ecx
    DB 0C3h ; 000027D3 ret
    DB 055h ; 000027D4 push ebp
    DB 08Bh,0ECh ; 000027D5 mov ebp, esp
    DB 08Bh,045h,008h ; 000027D7 mov eax, dword ptr [ebp + 8]
    DB 056h ; 000027DA push esi
    DB 08Dh,034h,0C5h,090h,081h,000h,010h ; 000027DB lea esi, [eax*8 + 0x10008190]
    DB 083h,03Eh,000h ; 000027E2 cmp dword ptr [esi], 0
    DB 075h,013h ; 000027E5 jne 0x27fa
    DB 050h ; 000027E7 push eax
    DB 0E8h,047h,0FFh,0FFh,0FFh ; 000027E8 call 0x2734
    DB 085h,0C0h ; 000027ED test eax, eax
    DB 059h ; 000027EF pop ecx
    DB 075h,008h ; 000027F0 jne 0x27fa
    DB 06Ah,011h ; 000027F2 push 0x11
    DB 0E8h,0F2h,0EBh,0FFh,0FFh ; 000027F4 call 0x13eb
    DB 059h ; 000027F9 pop ecx
    DB 0FFh,036h ; 000027FA push dword ptr [esi]
    DB 0FFh,015h,090h,060h,000h,010h ; 000027FC call dword ptr [0x10006090]
    DB 05Eh ; 00002802 pop esi
    DB 05Dh ; 00002803 pop ebp
    DB 0C3h ; 00002804 ret
    DB 056h ; 00002805 push esi
    DB 0FFh,035h,028h,091h,000h,010h ; 00002806 push dword ptr [0x10009128]
    DB 0E8h,098h,020h,000h,000h ; 0000280C call 0x48a9
    DB 059h ; 00002811 pop ecx
    DB 08Bh,00Dh,024h,091h,000h,010h ; 00002812 mov ecx, dword ptr [0x10009124]
    DB 08Bh,0F0h ; 00002818 mov esi, eax
    DB 0A1h,028h,091h,000h,010h ; 0000281A mov eax, dword ptr [0x10009128]
    DB 08Bh,0D1h ; 0000281F mov edx, ecx
    DB 02Bh,0D0h ; 00002821 sub edx, eax
    DB 083h,0C2h,004h ; 00002823 add edx, 4
    DB 03Bh,0F2h ; 00002826 cmp esi, edx
    DB 073h,04Eh ; 00002828 jae 0x2878
    DB 0B9h,000h,008h,000h,000h ; 0000282A mov ecx, 0x800
    DB 03Bh,0F1h ; 0000282F cmp esi, ecx
    DB 073h,002h ; 00002831 jae 0x2835
    DB 08Bh,0CEh ; 00002833 mov ecx, esi
    DB 003h,0CEh ; 00002835 add ecx, esi
    DB 051h ; 00002837 push ecx
    DB 050h ; 00002838 push eax
    DB 0E8h,0BEh,01Eh,000h,000h ; 00002839 call 0x46fc
    DB 085h,0C0h ; 0000283E test eax, eax
    DB 059h ; 00002840 pop ecx
    DB 059h ; 00002841 pop ecx
    DB 075h,017h ; 00002842 jne 0x285b
    DB 083h,0C6h,010h ; 00002844 add esi, 0x10
    DB 056h ; 00002847 push esi
    DB 0FFh,035h,028h,091h,000h,010h ; 00002848 push dword ptr [0x10009128]
    DB 0E8h,0A9h,01Eh,000h,000h ; 0000284E call 0x46fc
    DB 085h,0C0h ; 00002853 test eax, eax
    DB 059h ; 00002855 pop ecx
    DB 059h ; 00002856 pop ecx
    DB 075h,002h ; 00002857 jne 0x285b
    DB 05Eh ; 00002859 pop esi
    DB 0C3h ; 0000285A ret
    DB 08Bh,00Dh,024h,091h,000h,010h ; 0000285B mov ecx, dword ptr [0x10009124]
    DB 02Bh,00Dh,028h,091h,000h,010h ; 00002861 sub ecx, dword ptr [0x10009128]
    DB 0A3h,028h,091h,000h,010h ; 00002867 mov dword ptr [0x10009128], eax
    DB 0C1h,0F9h,002h ; 0000286C sar ecx, 2
    DB 08Dh,00Ch,088h ; 0000286F lea ecx, [eax + ecx*4]
    DB 089h,00Dh,024h,091h,000h,010h ; 00002872 mov dword ptr [0x10009124], ecx
    DB 089h,039h ; 00002878 mov dword ptr [ecx], edi
    DB 083h,005h,024h,091h,000h,010h,004h ; 0000287A add dword ptr [0x10009124], 4
    DB 08Bh,0C7h ; 00002881 mov eax, edi
    DB 05Eh ; 00002883 pop esi
    DB 0C3h ; 00002884 ret
    DB 068h,080h,000h,000h,000h ; 00002885 push 0x80
    DB 0E8h,003h,014h,000h,000h ; 0000288A call 0x3c92
    DB 085h,0C0h ; 0000288F test eax, eax
    DB 059h ; 00002891 pop ecx
    DB 0A3h,028h,091h,000h,010h ; 00002892 mov dword ptr [0x10009128], eax
    DB 075h,004h ; 00002897 jne 0x289d
    DB 06Ah,018h ; 00002899 push 0x18
    DB 058h ; 0000289B pop eax
    DB 0C3h ; 0000289C ret
    DB 083h,020h,000h ; 0000289D and dword ptr [eax], 0
    DB 0A1h,028h,091h,000h,010h ; 000028A0 mov eax, dword ptr [0x10009128]
    DB 0A3h,024h,091h,000h,010h ; 000028A5 mov dword ptr [0x10009124], eax
    DB 033h,0C0h ; 000028AA xor eax, eax
    DB 0C3h ; 000028AC ret
    DB 06Ah,00Ch ; 000028AD push 0xc
    DB 068h,040h,066h,000h,010h ; 000028AF push 0x10006640
    DB 0E8h,0C3h,0FAh,0FFh,0FFh ; 000028B4 call 0x237c
    DB 0E8h,090h,0EBh,0FFh,0FFh ; 000028B9 call 0x144e
    DB 083h,065h,0FCh,000h ; 000028BE and dword ptr [ebp - 4], 0
    DB 08Bh,07Dh,008h ; 000028C2 mov edi, dword ptr [ebp + 8]
    DB 0E8h,03Bh,0FFh,0FFh,0FFh ; 000028C5 call 0x2805
    DB 089h,045h,0E4h ; 000028CA mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 000028CD or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 000028D1 call 0x28df
    DB 08Bh,045h,0E4h ; 000028D6 mov eax, dword ptr [ebp - 0x1c]
    DB 0E8h,0D9h,0FAh,0FFh,0FFh ; 000028D9 call 0x23b7
    DB 0C3h ; 000028DE ret
    DB 0E8h,073h,0EBh,0FFh,0FFh ; 000028DF call 0x1457
    DB 0C3h ; 000028E4 ret
    DB 0FFh,074h,024h,004h ; 000028E5 push dword ptr [esp + 4]
    DB 0E8h,0BFh,0FFh,0FFh,0FFh ; 000028E9 call 0x28ad
    DB 0F7h,0D8h ; 000028EE neg eax
    DB 01Bh,0C0h ; 000028F0 sbb eax, eax
    DB 0F7h,0D8h ; 000028F2 neg eax
    DB 059h ; 000028F4 pop ecx
    DB 048h ; 000028F5 dec eax
    DB 0C3h ; 000028F6 ret
    DB 056h ; 000028F7 push esi
    DB 08Bh,074h,024h,008h ; 000028F8 mov esi, dword ptr [esp + 8]
    DB 08Bh,046h,03Ch ; 000028FC mov eax, dword ptr [esi + 0x3c]
    DB 057h ; 000028FF push edi
    DB 033h,0FFh ; 00002900 xor edi, edi
    DB 03Bh,005h,060h,08Ch,000h,010h ; 00002902 cmp eax, dword ptr [0x10008c60]
    DB 074h,063h ; 00002908 je 0x296d
    DB 03Bh,0C7h ; 0000290A cmp eax, edi
    DB 074h,05Fh ; 0000290C je 0x296d
    DB 08Bh,046h,02Ch ; 0000290E mov eax, dword ptr [esi + 0x2c]
    DB 039h,038h ; 00002911 cmp dword ptr [eax], edi
    DB 075h,058h ; 00002913 jne 0x296d
    DB 08Bh,046h,034h ; 00002915 mov eax, dword ptr [esi + 0x34]
    DB 03Bh,0C7h ; 00002918 cmp eax, edi
    DB 074h,01Ch ; 0000291A je 0x2938
    DB 039h,038h ; 0000291C cmp dword ptr [eax], edi
    DB 075h,018h ; 0000291E jne 0x2938
    DB 03Bh,005h,0A8h,08Dh,000h,010h ; 00002920 cmp eax, dword ptr [0x10008da8]
    DB 074h,010h ; 00002926 je 0x2938
    DB 050h ; 00002928 push eax
    DB 0E8h,0A6h,0EFh,0FFh,0FFh ; 00002929 call 0x18d4
    DB 0FFh,076h,03Ch ; 0000292E push dword ptr [esi + 0x3c]
    DB 0E8h,0D8h,021h,000h,000h ; 00002931 call 0x4b0e
    DB 059h ; 00002936 pop ecx
    DB 059h ; 00002937 pop ecx
    DB 08Bh,046h,030h ; 00002938 mov eax, dword ptr [esi + 0x30]
    DB 03Bh,0C7h ; 0000293B cmp eax, edi
    DB 074h,01Ch ; 0000293D je 0x295b
    DB 039h,038h ; 0000293F cmp dword ptr [eax], edi
    DB 075h,018h ; 00002941 jne 0x295b
    DB 03Bh,005h,0ACh,08Dh,000h,010h ; 00002943 cmp eax, dword ptr [0x10008dac]
    DB 074h,010h ; 00002949 je 0x295b
    DB 050h ; 0000294B push eax
    DB 0E8h,083h,0EFh,0FFh,0FFh ; 0000294C call 0x18d4
    DB 0FFh,076h,03Ch ; 00002951 push dword ptr [esi + 0x3c]
    DB 0E8h,056h,021h,000h,000h ; 00002954 call 0x4aaf
    DB 059h ; 00002959 pop ecx
    DB 059h ; 0000295A pop ecx
    DB 0FFh,076h,02Ch ; 0000295B push dword ptr [esi + 0x2c]
    DB 0E8h,071h,0EFh,0FFh,0FFh ; 0000295E call 0x18d4
    DB 0FFh,076h,03Ch ; 00002963 push dword ptr [esi + 0x3c]
    DB 0E8h,069h,0EFh,0FFh,0FFh ; 00002966 call 0x18d4
    DB 059h ; 0000296B pop ecx
    DB 059h ; 0000296C pop ecx
    DB 08Bh,046h,040h ; 0000296D mov eax, dword ptr [esi + 0x40]
    DB 03Bh,005h,0A4h,08Dh,000h,010h ; 00002970 cmp eax, dword ptr [0x10008da4]
    DB 074h,01Eh ; 00002976 je 0x2996
    DB 03Bh,0C7h ; 00002978 cmp eax, edi
    DB 074h,01Ah ; 0000297A je 0x2996
    DB 039h,038h ; 0000297C cmp dword ptr [eax], edi
    DB 075h,016h ; 0000297E jne 0x2996
    DB 050h ; 00002980 push eax
    DB 0E8h,04Eh,0EFh,0FFh,0FFh ; 00002981 call 0x18d4
    DB 08Bh,046h,044h ; 00002986 mov eax, dword ptr [esi + 0x44]
    DB 02Dh,0FEh,000h,000h,000h ; 00002989 sub eax, 0xfe
    DB 050h ; 0000298E push eax
    DB 0E8h,040h,0EFh,0FFh,0FFh ; 0000298F call 0x18d4
    DB 059h ; 00002994 pop ecx
    DB 059h ; 00002995 pop ecx
    DB 08Bh,046h,050h ; 00002996 mov eax, dword ptr [esi + 0x50]
    DB 03Bh,005h,05Ch,08Ch,000h,010h ; 00002999 cmp eax, dword ptr [0x10008c5c]
    DB 074h,01Ch ; 0000299F je 0x29bd
    DB 03Bh,0C7h ; 000029A1 cmp eax, edi
    DB 074h,018h ; 000029A3 je 0x29bd
    DB 039h,0B8h,0B4h,000h,000h,000h ; 000029A5 cmp dword ptr [eax + 0xb4], edi
    DB 075h,010h ; 000029AB jne 0x29bd
    DB 050h ; 000029AD push eax
    DB 0E8h,06Ch,01Fh,000h,000h ; 000029AE call 0x491f
    DB 0FFh,076h,050h ; 000029B3 push dword ptr [esi + 0x50]
    DB 0E8h,019h,0EFh,0FFh,0FFh ; 000029B6 call 0x18d4
    DB 059h ; 000029BB pop ecx
    DB 059h ; 000029BC pop ecx
    DB 056h ; 000029BD push esi
    DB 0E8h,011h,0EFh,0FFh,0FFh ; 000029BE call 0x18d4
    DB 059h ; 000029C3 pop ecx
    DB 05Fh ; 000029C4 pop edi
    DB 05Eh ; 000029C5 pop esi
    DB 0C3h ; 000029C6 ret
    DB 056h ; 000029C7 push esi
    DB 0E8h,031h,0ECh,0FFh,0FFh ; 000029C8 call 0x15fe
    DB 08Bh,0F0h ; 000029CD mov esi, eax
    DB 08Bh,04Eh,064h ; 000029CF mov ecx, dword ptr [esi + 0x64]
    DB 03Bh,00Dh,00Ch,083h,000h,010h ; 000029D2 cmp ecx, dword ptr [0x1000830c]
    DB 00Fh,084h,0A5h,000h,000h,000h ; 000029D8 je 0x2a83
    DB 033h,0D2h ; 000029DE xor edx, edx
    DB 03Bh,0CAh ; 000029E0 cmp ecx, edx
    DB 074h,02Fh ; 000029E2 je 0x2a13
    DB 08Bh,041h,02Ch ; 000029E4 mov eax, dword ptr [ecx + 0x2c]
    DB 0FFh,009h ; 000029E7 dec dword ptr [ecx]
    DB 03Bh,0C2h ; 000029E9 cmp eax, edx
    DB 074h,002h ; 000029EB je 0x29ef
    DB 0FFh,008h ; 000029ED dec dword ptr [eax]
    DB 08Bh,041h,034h ; 000029EF mov eax, dword ptr [ecx + 0x34]
    DB 03Bh,0C2h ; 000029F2 cmp eax, edx
    DB 074h,002h ; 000029F4 je 0x29f8
    DB 0FFh,008h ; 000029F6 dec dword ptr [eax]
    DB 08Bh,041h,030h ; 000029F8 mov eax, dword ptr [ecx + 0x30]
    DB 03Bh,0C2h ; 000029FB cmp eax, edx
    DB 074h,002h ; 000029FD je 0x2a01
    DB 0FFh,008h ; 000029FF dec dword ptr [eax]
    DB 08Bh,041h,040h ; 00002A01 mov eax, dword ptr [ecx + 0x40]
    DB 03Bh,0C2h ; 00002A04 cmp eax, edx
    DB 074h,002h ; 00002A06 je 0x2a0a
    DB 0FFh,008h ; 00002A08 dec dword ptr [eax]
    DB 08Bh,041h,04Ch ; 00002A0A mov eax, dword ptr [ecx + 0x4c]
    DB 0FFh,088h,0B4h,000h,000h,000h ; 00002A0D dec dword ptr [eax + 0xb4]
    DB 0A1h,00Ch,083h,000h,010h ; 00002A13 mov eax, dword ptr [0x1000830c]
    DB 089h,046h,064h ; 00002A18 mov dword ptr [esi + 0x64], eax
    DB 0A1h,00Ch,083h,000h,010h ; 00002A1B mov eax, dword ptr [0x1000830c]
    DB 0FFh,000h ; 00002A20 inc dword ptr [eax]
    DB 0A1h,00Ch,083h,000h,010h ; 00002A22 mov eax, dword ptr [0x1000830c]
    DB 039h,050h,02Ch ; 00002A27 cmp dword ptr [eax + 0x2c], edx
    DB 074h,00Ah ; 00002A2A je 0x2a36
    DB 08Bh,040h,02Ch ; 00002A2C mov eax, dword ptr [eax + 0x2c]
    DB 0FFh,000h ; 00002A2F inc dword ptr [eax]
    DB 0A1h,00Ch,083h,000h,010h ; 00002A31 mov eax, dword ptr [0x1000830c]
    DB 039h,050h,034h ; 00002A36 cmp dword ptr [eax + 0x34], edx
    DB 074h,00Ah ; 00002A39 je 0x2a45
    DB 08Bh,040h,034h ; 00002A3B mov eax, dword ptr [eax + 0x34]
    DB 0FFh,000h ; 00002A3E inc dword ptr [eax]
    DB 0A1h,00Ch,083h,000h,010h ; 00002A40 mov eax, dword ptr [0x1000830c]
    DB 039h,050h,030h ; 00002A45 cmp dword ptr [eax + 0x30], edx
    DB 074h,00Ah ; 00002A48 je 0x2a54
    DB 08Bh,040h,030h ; 00002A4A mov eax, dword ptr [eax + 0x30]
    DB 0FFh,000h ; 00002A4D inc dword ptr [eax]
    DB 0A1h,00Ch,083h,000h,010h ; 00002A4F mov eax, dword ptr [0x1000830c]
    DB 039h,050h,040h ; 00002A54 cmp dword ptr [eax + 0x40], edx
    DB 074h,00Ah ; 00002A57 je 0x2a63
    DB 08Bh,040h,040h ; 00002A59 mov eax, dword ptr [eax + 0x40]
    DB 0FFh,000h ; 00002A5C inc dword ptr [eax]
    DB 0A1h,00Ch,083h,000h,010h ; 00002A5E mov eax, dword ptr [0x1000830c]
    DB 08Bh,040h,04Ch ; 00002A63 mov eax, dword ptr [eax + 0x4c]
    DB 0FFh,080h,0B4h,000h,000h,000h ; 00002A66 inc dword ptr [eax + 0xb4]
    DB 03Bh,0CAh ; 00002A6C cmp ecx, edx
    DB 074h,013h ; 00002A6E je 0x2a83
    DB 039h,011h ; 00002A70 cmp dword ptr [ecx], edx
    DB 075h,00Fh ; 00002A72 jne 0x2a83
    DB 081h,0F9h,0B8h,082h,000h,010h ; 00002A74 cmp ecx, 0x100082b8
    DB 074h,007h ; 00002A7A je 0x2a83
    DB 051h ; 00002A7C push ecx
    DB 0E8h,075h,0FEh,0FFh,0FFh ; 00002A7D call 0x28f7
    DB 059h ; 00002A82 pop ecx
    DB 08Bh,046h,064h ; 00002A83 mov eax, dword ptr [esi + 0x64]
    DB 05Eh ; 00002A86 pop esi
    DB 0C3h ; 00002A87 ret
    DB 06Ah,00Ch ; 00002A88 push 0xc
    DB 068h,0D0h,067h,000h,010h ; 00002A8A push 0x100067d0
    DB 0E8h,0E8h,0F8h,0FFh,0FFh ; 00002A8F call 0x237c
    DB 06Ah,00Ch ; 00002A94 push 0xc
    DB 0E8h,039h,0FDh,0FFh,0FFh ; 00002A96 call 0x27d4
    DB 059h ; 00002A9B pop ecx
    DB 083h,065h,0FCh,000h ; 00002A9C and dword ptr [ebp - 4], 0
    DB 0E8h,022h,0FFh,0FFh,0FFh ; 00002AA0 call 0x29c7
    DB 089h,045h,0E4h ; 00002AA5 mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00002AA8 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 00002AAC call 0x2aba
    DB 08Bh,045h,0E4h ; 00002AB1 mov eax, dword ptr [ebp - 0x1c]
    DB 0E8h,0FEh,0F8h,0FFh,0FFh ; 00002AB4 call 0x23b7
    DB 0C3h ; 00002AB9 ret
    DB 06Ah,00Ch ; 00002ABA push 0xc
    DB 0E8h,05Eh,0FCh,0FFh,0FFh ; 00002ABC call 0x271f
    DB 059h ; 00002AC1 pop ecx
    DB 0C3h ; 00002AC2 ret
    DB 02Dh,0A4h,003h,000h,000h ; 00002AC3 sub eax, 0x3a4
    DB 074h,022h ; 00002AC8 je 0x2aec
    DB 083h,0E8h,004h ; 00002ACA sub eax, 4
    DB 074h,017h ; 00002ACD je 0x2ae6
    DB 083h,0E8h,00Dh ; 00002ACF sub eax, 0xd
    DB 074h,00Ch ; 00002AD2 je 0x2ae0
    DB 048h ; 00002AD4 dec eax
    DB 074h,003h ; 00002AD5 je 0x2ada
    DB 033h,0C0h ; 00002AD7 xor eax, eax
    DB 0C3h ; 00002AD9 ret
    DB 0B8h,004h,004h,000h,000h ; 00002ADA mov eax, 0x404
    DB 0C3h ; 00002ADF ret
    DB 0B8h,012h,004h,000h,000h ; 00002AE0 mov eax, 0x412
    DB 0C3h ; 00002AE5 ret
    DB 0B8h,004h,008h,000h,000h ; 00002AE6 mov eax, 0x804
    DB 0C3h ; 00002AEB ret
    DB 0B8h,011h,004h,000h,000h ; 00002AEC mov eax, 0x411
    DB 0C3h ; 00002AF1 ret
    DB 057h ; 00002AF2 push edi
    DB 06Ah,040h ; 00002AF3 push 0x40
    DB 033h,0C0h ; 00002AF5 xor eax, eax
    DB 059h ; 00002AF7 pop ecx
    DB 0BFh,0E0h,08Dh,000h,010h ; 00002AF8 mov edi, 0x10008de0
    DB 0F3h,0ABh ; 00002AFD rep stosd dword ptr es:[edi], eax
    DB 0AAh ; 00002AFF stosb byte ptr es:[edi], al
    DB 033h,0C0h ; 00002B00 xor eax, eax
    DB 0A3h,0E4h,08Eh,000h,010h ; 00002B02 mov dword ptr [0x10008ee4], eax
    DB 0A3h,0D4h,08Dh,000h,010h ; 00002B07 mov dword ptr [0x10008dd4], eax
    DB 0A3h,0CCh,08Dh,000h,010h ; 00002B0C mov dword ptr [0x10008dcc], eax
    DB 0BFh,0F0h,08Eh,000h,010h ; 00002B11 mov edi, 0x10008ef0
    DB 0ABh ; 00002B16 stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002B17 stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002B18 stosd dword ptr es:[edi], eax
    DB 05Fh ; 00002B19 pop edi
    DB 0C3h ; 00002B1A ret
    DB 055h ; 00002B1B push ebp
    DB 08Bh,0ECh ; 00002B1C mov ebp, esp
    DB 081h,0ECh,018h,005h,000h,000h ; 00002B1E sub esp, 0x518
    DB 0A1h,050h,085h,000h,010h ; 00002B24 mov eax, dword ptr [0x10008550]
    DB 089h,045h,0FCh ; 00002B29 mov dword ptr [ebp - 4], eax
    DB 056h ; 00002B2C push esi
    DB 08Dh,045h,0E8h ; 00002B2D lea eax, [ebp - 0x18]
    DB 050h ; 00002B30 push eax
    DB 0FFh,035h,0E4h,08Eh,000h,010h ; 00002B31 push dword ptr [0x10008ee4]
    DB 0FFh,015h,09Ch,060h,000h,010h ; 00002B37 call dword ptr [0x1000609c]
    DB 083h,0F8h,001h ; 00002B3D cmp eax, 1
    DB 0BEh,000h,001h,000h,000h ; 00002B40 mov esi, 0x100
    DB 00Fh,085h,00Dh,001h,000h,000h ; 00002B45 jne 0x2c58
    DB 033h,0C0h ; 00002B4B xor eax, eax
    DB 088h,084h,005h,0E8h,0FEh,0FFh,0FFh ; 00002B4D mov byte ptr [ebp + eax - 0x118], al
    DB 040h ; 00002B54 inc eax
    DB 03Bh,0C6h ; 00002B55 cmp eax, esi
    DB 072h,0F4h ; 00002B57 jb 0x2b4d
    DB 08Ah,045h,0EEh ; 00002B59 mov al, byte ptr [ebp - 0x12]
    DB 084h,0C0h ; 00002B5C test al, al
    DB 0C6h,085h,0E8h,0FEh,0FFh,0FFh,020h ; 00002B5E mov byte ptr [ebp - 0x118], 0x20
    DB 074h,036h ; 00002B65 je 0x2b9d
    DB 053h ; 00002B67 push ebx
    DB 08Dh,055h,0EFh ; 00002B68 lea edx, [ebp - 0x11]
    DB 057h ; 00002B6B push edi
    DB 00Fh,0B6h,00Ah ; 00002B6C movzx ecx, byte ptr [edx]
    DB 00Fh,0B6h,0C0h ; 00002B6F movzx eax, al
    DB 03Bh,0C1h ; 00002B72 cmp eax, ecx
    DB 077h,01Dh ; 00002B74 ja 0x2b93
    DB 02Bh,0C8h ; 00002B76 sub ecx, eax
    DB 041h ; 00002B78 inc ecx
    DB 08Bh,0D9h ; 00002B79 mov ebx, ecx
    DB 0C1h,0E9h,002h ; 00002B7B shr ecx, 2
    DB 08Dh,0BCh,005h,0E8h,0FEh,0FFh,0FFh ; 00002B7E lea edi, [ebp + eax - 0x118]
    DB 0B8h,020h,020h,020h,020h ; 00002B85 mov eax, 0x20202020
    DB 0F3h,0ABh ; 00002B8A rep stosd dword ptr es:[edi], eax
    DB 08Bh,0CBh ; 00002B8C mov ecx, ebx
    DB 083h,0E1h,003h ; 00002B8E and ecx, 3
    DB 0F3h,0AAh ; 00002B91 rep stosb byte ptr es:[edi], al
    DB 042h ; 00002B93 inc edx
    DB 08Ah,002h ; 00002B94 mov al, byte ptr [edx]
    DB 042h ; 00002B96 inc edx
    DB 084h,0C0h ; 00002B97 test al, al
    DB 075h,0D1h ; 00002B99 jne 0x2b6c
    DB 05Fh ; 00002B9B pop edi
    DB 05Bh ; 00002B9C pop ebx
    DB 06Ah,000h ; 00002B9D push 0
    DB 0FFh,035h,0CCh,08Dh,000h,010h ; 00002B9F push dword ptr [0x10008dcc]
    DB 08Dh,085h,0E8h,0FAh,0FFh,0FFh ; 00002BA5 lea eax, [ebp - 0x518]
    DB 0FFh,035h,0E4h,08Eh,000h,010h ; 00002BAB push dword ptr [0x10008ee4]
    DB 050h ; 00002BB1 push eax
    DB 056h ; 00002BB2 push esi
    DB 08Dh,085h,0E8h,0FEh,0FFh,0FFh ; 00002BB3 lea eax, [ebp - 0x118]
    DB 050h ; 00002BB9 push eax
    DB 06Ah,001h ; 00002BBA push 1
    DB 0E8h,0C7h,021h,000h,000h ; 00002BBC call 0x4d88
    DB 06Ah,000h ; 00002BC1 push 0
    DB 0FFh,035h,0E4h,08Eh,000h,010h ; 00002BC3 push dword ptr [0x10008ee4]
    DB 08Dh,085h,0E8h,0FDh,0FFh,0FFh ; 00002BC9 lea eax, [ebp - 0x218]
    DB 056h ; 00002BCF push esi
    DB 050h ; 00002BD0 push eax
    DB 056h ; 00002BD1 push esi
    DB 08Dh,085h,0E8h,0FEh,0FFh,0FFh ; 00002BD2 lea eax, [ebp - 0x118]
    DB 050h ; 00002BD8 push eax
    DB 056h ; 00002BD9 push esi
    DB 0FFh,035h,0CCh,08Dh,000h,010h ; 00002BDA push dword ptr [0x10008dcc]
    DB 0E8h,0EBh,023h,000h,000h ; 00002BE0 call 0x4fd0
    DB 06Ah,000h ; 00002BE5 push 0
    DB 0FFh,035h,0E4h,08Eh,000h,010h ; 00002BE7 push dword ptr [0x10008ee4]
    DB 08Dh,085h,0E8h,0FCh,0FFh,0FFh ; 00002BED lea eax, [ebp - 0x318]
    DB 056h ; 00002BF3 push esi
    DB 050h ; 00002BF4 push eax
    DB 056h ; 00002BF5 push esi
    DB 08Dh,085h,0E8h,0FEh,0FFh,0FFh ; 00002BF6 lea eax, [ebp - 0x118]
    DB 050h ; 00002BFC push eax
    DB 068h,000h,002h,000h,000h ; 00002BFD push 0x200
    DB 0FFh,035h,0CCh,08Dh,000h,010h ; 00002C02 push dword ptr [0x10008dcc]
    DB 0E8h,0C3h,023h,000h,000h ; 00002C08 call 0x4fd0
    DB 083h,0C4h,05Ch ; 00002C0D add esp, 0x5c
    DB 033h,0C0h ; 00002C10 xor eax, eax
    DB 066h,08Bh,08Ch,045h,0E8h,0FAh,0FFh,0FFh ; 00002C12 mov cx, word ptr [ebp + eax*2 - 0x518]
    DB 0F6h,0C1h,001h ; 00002C1A test cl, 1
    DB 074h,016h ; 00002C1D je 0x2c35
    DB 080h,088h,0E1h,08Dh,000h,010h,010h ; 00002C1F or byte ptr [eax + 0x10008de1], 0x10
    DB 08Ah,08Ch,005h,0E8h,0FDh,0FFh,0FFh ; 00002C26 mov cl, byte ptr [ebp + eax - 0x218]
    DB 088h,088h,000h,08Fh,000h,010h ; 00002C2D mov byte ptr [eax + 0x10008f00], cl
    DB 0EBh,01Ch ; 00002C33 jmp 0x2c51
    DB 0F6h,0C1h,002h ; 00002C35 test cl, 2
    DB 074h,010h ; 00002C38 je 0x2c4a
    DB 080h,088h,0E1h,08Dh,000h,010h,020h ; 00002C3A or byte ptr [eax + 0x10008de1], 0x20
    DB 08Ah,08Ch,005h,0E8h,0FCh,0FFh,0FFh ; 00002C41 mov cl, byte ptr [ebp + eax - 0x318]
    DB 0EBh,0E3h ; 00002C48 jmp 0x2c2d
    DB 0C6h,080h,000h,08Fh,000h,010h,000h ; 00002C4A mov byte ptr [eax + 0x10008f00], 0
    DB 040h ; 00002C51 inc eax
    DB 03Bh,0C6h ; 00002C52 cmp eax, esi
    DB 072h,0BCh ; 00002C54 jb 0x2c12
    DB 0EBh,044h ; 00002C56 jmp 0x2c9c
    DB 033h,0C0h ; 00002C58 xor eax, eax
    DB 083h,0F8h,041h ; 00002C5A cmp eax, 0x41
    DB 072h,019h ; 00002C5D jb 0x2c78
    DB 083h,0F8h,05Ah ; 00002C5F cmp eax, 0x5a
    DB 077h,014h ; 00002C62 ja 0x2c78
    DB 080h,088h,0E1h,08Dh,000h,010h,010h ; 00002C64 or byte ptr [eax + 0x10008de1], 0x10
    DB 08Ah,0C8h ; 00002C6B mov cl, al
    DB 080h,0C1h,020h ; 00002C6D add cl, 0x20
    DB 088h,088h,000h,08Fh,000h,010h ; 00002C70 mov byte ptr [eax + 0x10008f00], cl
    DB 0EBh,01Fh ; 00002C76 jmp 0x2c97
    DB 083h,0F8h,061h ; 00002C78 cmp eax, 0x61
    DB 072h,013h ; 00002C7B jb 0x2c90
    DB 083h,0F8h,07Ah ; 00002C7D cmp eax, 0x7a
    DB 077h,00Eh ; 00002C80 ja 0x2c90
    DB 080h,088h,0E1h,08Dh,000h,010h,020h ; 00002C82 or byte ptr [eax + 0x10008de1], 0x20
    DB 08Ah,0C8h ; 00002C89 mov cl, al
    DB 080h,0E9h,020h ; 00002C8B sub cl, 0x20
    DB 0EBh,0E0h ; 00002C8E jmp 0x2c70
    DB 0C6h,080h,000h,08Fh,000h,010h,000h ; 00002C90 mov byte ptr [eax + 0x10008f00], 0
    DB 040h ; 00002C97 inc eax
    DB 03Bh,0C6h ; 00002C98 cmp eax, esi
    DB 072h,0BEh ; 00002C9A jb 0x2c5a
    DB 08Bh,04Dh,0FCh ; 00002C9C mov ecx, dword ptr [ebp - 4]
    DB 05Eh ; 00002C9F pop esi
    DB 0E8h,040h,01Ah,000h,000h ; 00002CA0 call 0x46e5
    DB 0C9h ; 00002CA5 leave
    DB 0C3h ; 00002CA6 ret
    DB 055h ; 00002CA7 push ebp
    DB 08Bh,0ECh ; 00002CA8 mov ebp, esp
    DB 083h,0ECh,01Ch ; 00002CAA sub esp, 0x1c
    DB 0A1h,050h,085h,000h,010h ; 00002CAD mov eax, dword ptr [0x10008550]
    DB 053h ; 00002CB2 push ebx
    DB 056h ; 00002CB3 push esi
    DB 08Bh,075h,008h ; 00002CB4 mov esi, dword ptr [ebp + 8]
    DB 033h,0DBh ; 00002CB7 xor ebx, ebx
    DB 03Bh,0F3h ; 00002CB9 cmp esi, ebx
    DB 089h,045h,0FCh ; 00002CBB mov dword ptr [ebp - 4], eax
    DB 057h ; 00002CBE push edi
    DB 00Fh,084h,054h,001h,000h,000h ; 00002CBF je 0x2e19
    DB 033h,0D2h ; 00002CC5 xor edx, edx
    DB 033h,0C0h ; 00002CC7 xor eax, eax
    DB 039h,0B0h,050h,084h,000h,010h ; 00002CC9 cmp dword ptr [eax + 0x10008450], esi
    DB 074h,065h ; 00002CCF je 0x2d36
    DB 083h,0C0h,030h ; 00002CD1 add eax, 0x30
    DB 042h ; 00002CD4 inc edx
    DB 03Dh,0F0h,000h,000h,000h ; 00002CD5 cmp eax, 0xf0
    DB 072h,0EDh ; 00002CDA jb 0x2cc9
    DB 08Dh,045h,0E8h ; 00002CDC lea eax, [ebp - 0x18]
    DB 050h ; 00002CDF push eax
    DB 056h ; 00002CE0 push esi
    DB 0FFh,015h,09Ch,060h,000h,010h ; 00002CE1 call dword ptr [0x1000609c]
    DB 083h,0F8h,001h ; 00002CE7 cmp eax, 1
    DB 00Fh,085h,021h,001h,000h,000h ; 00002CEA jne 0x2e11
    DB 06Ah,040h ; 00002CF0 push 0x40
    DB 033h,0C0h ; 00002CF2 xor eax, eax
    DB 083h,07Dh,0E8h,001h ; 00002CF4 cmp dword ptr [ebp - 0x18], 1
    DB 059h ; 00002CF8 pop ecx
    DB 0BFh,0E0h,08Dh,000h,010h ; 00002CF9 mov edi, 0x10008de0
    DB 0F3h,0ABh ; 00002CFE rep stosd dword ptr es:[edi], eax
    DB 0AAh ; 00002D00 stosb byte ptr es:[edi], al
    DB 089h,035h,0E4h,08Eh,000h,010h ; 00002D01 mov dword ptr [0x10008ee4], esi
    DB 089h,01Dh,0CCh,08Dh,000h,010h ; 00002D07 mov dword ptr [0x10008dcc], ebx
    DB 00Fh,086h,0ECh,000h,000h,000h ; 00002D0D jbe 0x2dff
    DB 080h,07Dh,0EEh,000h ; 00002D13 cmp byte ptr [ebp - 0x12], 0
    DB 00Fh,084h,0BAh,000h,000h,000h ; 00002D17 je 0x2dd7
    DB 08Dh,04Dh,0EFh ; 00002D1D lea ecx, [ebp - 0x11]
    DB 08Ah,011h ; 00002D20 mov dl, byte ptr [ecx]
    DB 084h,0D2h ; 00002D22 test dl, dl
    DB 00Fh,084h,0ADh,000h,000h,000h ; 00002D24 je 0x2dd7
    DB 00Fh,0B6h,041h,0FFh ; 00002D2A movzx eax, byte ptr [ecx - 1]
    DB 00Fh,0B6h,0D2h ; 00002D2E movzx edx, dl
    DB 0E9h,091h,000h,000h,000h ; 00002D31 jmp 0x2dc7
    DB 06Ah,040h ; 00002D36 push 0x40
    DB 033h,0C0h ; 00002D38 xor eax, eax
    DB 059h ; 00002D3A pop ecx
    DB 0BFh,0E0h,08Dh,000h,010h ; 00002D3B mov edi, 0x10008de0
    DB 0F3h,0ABh ; 00002D40 rep stosd dword ptr es:[edi], eax
    DB 08Dh,00Ch,052h ; 00002D42 lea ecx, [edx + edx*2]
    DB 0C1h,0E1h,004h ; 00002D45 shl ecx, 4
    DB 089h,05Dh,0E4h ; 00002D48 mov dword ptr [ebp - 0x1c], ebx
    DB 0AAh ; 00002D4B stosb byte ptr es:[edi], al
    DB 08Dh,099h,060h,084h,000h,010h ; 00002D4C lea ebx, [ecx + 0x10008460]
    DB 08Ah,003h ; 00002D52 mov al, byte ptr [ebx]
    DB 08Bh,0F3h ; 00002D54 mov esi, ebx
    DB 0EBh,029h ; 00002D56 jmp 0x2d81
    DB 08Ah,056h,001h ; 00002D58 mov dl, byte ptr [esi + 1]
    DB 084h,0D2h ; 00002D5B test dl, dl
    DB 074h,026h ; 00002D5D je 0x2d85
    DB 00Fh,0B6h,0C0h ; 00002D5F movzx eax, al
    DB 00Fh,0B6h,0FAh ; 00002D62 movzx edi, dl
    DB 03Bh,0C7h ; 00002D65 cmp eax, edi
    DB 077h,014h ; 00002D67 ja 0x2d7d
    DB 08Bh,055h,0E4h ; 00002D69 mov edx, dword ptr [ebp - 0x1c]
    DB 08Ah,092h,048h,084h,000h,010h ; 00002D6C mov dl, byte ptr [edx + 0x10008448]
    DB 008h,090h,0E1h,08Dh,000h,010h ; 00002D72 or byte ptr [eax + 0x10008de1], dl
    DB 040h ; 00002D78 inc eax
    DB 03Bh,0C7h ; 00002D79 cmp eax, edi
    DB 076h,0F5h ; 00002D7B jbe 0x2d72
    DB 046h ; 00002D7D inc esi
    DB 046h ; 00002D7E inc esi
    DB 08Ah,006h ; 00002D7F mov al, byte ptr [esi]
    DB 084h,0C0h ; 00002D81 test al, al
    DB 075h,0D3h ; 00002D83 jne 0x2d58
    DB 0FFh,045h,0E4h ; 00002D85 inc dword ptr [ebp - 0x1c]
    DB 083h,0C3h,008h ; 00002D88 add ebx, 8
    DB 083h,07Dh,0E4h,004h ; 00002D8B cmp dword ptr [ebp - 0x1c], 4
    DB 072h,0C1h ; 00002D8F jb 0x2d52
    DB 08Bh,045h,008h ; 00002D91 mov eax, dword ptr [ebp + 8]
    DB 0A3h,0E4h,08Eh,000h,010h ; 00002D94 mov dword ptr [0x10008ee4], eax
    DB 0C7h,005h,0D4h,08Dh,000h,010h,001h,000h,000h,000h ; 00002D99 mov dword ptr [0x10008dd4], 1
    DB 0E8h,01Bh,0FDh,0FFh,0FFh ; 00002DA3 call 0x2ac3
    DB 08Dh,089h,054h,084h,000h,010h ; 00002DA8 lea ecx, [ecx + 0x10008454]
    DB 08Bh,0F1h ; 00002DAE mov esi, ecx
    DB 0BFh,0F0h,08Eh,000h,010h ; 00002DB0 mov edi, 0x10008ef0
    DB 0A5h ; 00002DB5 movsd dword ptr es:[edi], dword ptr [esi]
    DB 0A5h ; 00002DB6 movsd dword ptr es:[edi], dword ptr [esi]
    DB 0A3h,0CCh,08Dh,000h,010h ; 00002DB7 mov dword ptr [0x10008dcc], eax
    DB 0A5h ; 00002DBC movsd dword ptr es:[edi], dword ptr [esi]
    DB 0EBh,05Fh ; 00002DBD jmp 0x2e1e
    DB 080h,088h,0E1h,08Dh,000h,010h,004h ; 00002DBF or byte ptr [eax + 0x10008de1], 4
    DB 040h ; 00002DC6 inc eax
    DB 03Bh,0C2h ; 00002DC7 cmp eax, edx
    DB 076h,0F4h ; 00002DC9 jbe 0x2dbf
    DB 041h ; 00002DCB inc ecx
    DB 041h ; 00002DCC inc ecx
    DB 080h,079h,0FFh,000h ; 00002DCD cmp byte ptr [ecx - 1], 0
    DB 00Fh,085h,049h,0FFh,0FFh,0FFh ; 00002DD1 jne 0x2d20
    DB 033h,0C9h ; 00002DD7 xor ecx, ecx
    DB 041h ; 00002DD9 inc ecx
    DB 08Bh,0C1h ; 00002DDA mov eax, ecx
    DB 080h,088h,0E1h,08Dh,000h,010h,008h ; 00002DDC or byte ptr [eax + 0x10008de1], 8
    DB 040h ; 00002DE3 inc eax
    DB 03Dh,0FFh,000h,000h,000h ; 00002DE4 cmp eax, 0xff
    DB 072h,0F1h ; 00002DE9 jb 0x2ddc
    DB 08Bh,0C6h ; 00002DEB mov eax, esi
    DB 0E8h,0D1h,0FCh,0FFh,0FFh ; 00002DED call 0x2ac3
    DB 0A3h,0CCh,08Dh,000h,010h ; 00002DF2 mov dword ptr [0x10008dcc], eax
    DB 089h,00Dh,0D4h,08Dh,000h,010h ; 00002DF7 mov dword ptr [0x10008dd4], ecx
    DB 0EBh,006h ; 00002DFD jmp 0x2e05
    DB 089h,01Dh,0D4h,08Dh,000h,010h ; 00002DFF mov dword ptr [0x10008dd4], ebx
    DB 033h,0C0h ; 00002E05 xor eax, eax
    DB 0BFh,0F0h,08Eh,000h,010h ; 00002E07 mov edi, 0x10008ef0
    DB 0ABh ; 00002E0C stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002E0D stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002E0E stosd dword ptr es:[edi], eax
    DB 0EBh,00Dh ; 00002E0F jmp 0x2e1e
    DB 039h,01Dh,0E4h,08Bh,000h,010h ; 00002E11 cmp dword ptr [0x10008be4], ebx
    DB 074h,00Eh ; 00002E17 je 0x2e27
    DB 0E8h,0D4h,0FCh,0FFh,0FFh ; 00002E19 call 0x2af2
    DB 0E8h,0F8h,0FCh,0FFh,0FFh ; 00002E1E call 0x2b1b
    DB 033h,0C0h ; 00002E23 xor eax, eax
    DB 0EBh,003h ; 00002E25 jmp 0x2e2a
    DB 083h,0C8h,0FFh ; 00002E27 or eax, 0xffffffff
    DB 08Bh,04Dh,0FCh ; 00002E2A mov ecx, dword ptr [ebp - 4]
    DB 05Fh ; 00002E2D pop edi
    DB 05Eh ; 00002E2E pop esi
    DB 05Bh ; 00002E2F pop ebx
    DB 0E8h,0B0h,018h,000h,000h ; 00002E30 call 0x46e5
    DB 0C9h ; 00002E35 leave
    DB 0C3h ; 00002E36 ret
    DB 06Ah,014h ; 00002E37 push 0x14
    DB 068h,0E0h,067h,000h,010h ; 00002E39 push 0x100067e0
    DB 0E8h,039h,0F5h,0FFh,0FFh ; 00002E3E call 0x237c
    DB 083h,04Dh,0E0h,0FFh ; 00002E43 or dword ptr [ebp - 0x20], 0xffffffff
    DB 06Ah,00Dh ; 00002E47 push 0xd
    DB 0E8h,086h,0F9h,0FFh,0FFh ; 00002E49 call 0x27d4
    DB 059h ; 00002E4E pop ecx
    DB 033h,0FFh ; 00002E4F xor edi, edi
    DB 089h,07Dh,0FCh ; 00002E51 mov dword ptr [ebp - 4], edi
    DB 089h,03Dh,0E4h,08Bh,000h,010h ; 00002E54 mov dword ptr [0x10008be4], edi
    DB 08Bh,045h,008h ; 00002E5A mov eax, dword ptr [ebp + 8]
    DB 083h,0F8h,0FEh ; 00002E5D cmp eax, -2
    DB 075h,012h ; 00002E60 jne 0x2e74
    DB 0C7h,005h,0E4h,08Bh,000h,010h,001h,000h,000h,000h ; 00002E62 mov dword ptr [0x10008be4], 1
    DB 0FFh,015h,098h,060h,000h,010h ; 00002E6C call dword ptr [0x10006098]
    DB 0EBh,02Bh ; 00002E72 jmp 0x2e9f
    DB 083h,0F8h,0FDh ; 00002E74 cmp eax, -3
    DB 075h,012h ; 00002E77 jne 0x2e8b
    DB 0C7h,005h,0E4h,08Bh,000h,010h,001h,000h,000h,000h ; 00002E79 mov dword ptr [0x10008be4], 1
    DB 0FFh,015h,094h,060h,000h,010h ; 00002E83 call dword ptr [0x10006094]
    DB 0EBh,014h ; 00002E89 jmp 0x2e9f
    DB 083h,0F8h,0FCh ; 00002E8B cmp eax, -4
    DB 075h,00Fh ; 00002E8E jne 0x2e9f
    DB 0C7h,005h,0E4h,08Bh,000h,010h,001h,000h,000h,000h ; 00002E90 mov dword ptr [0x10008be4], 1
    DB 0A1h,0A0h,08Ch,000h,010h ; 00002E9A mov eax, dword ptr [0x10008ca0]
    DB 089h,045h,008h ; 00002E9F mov dword ptr [ebp + 8], eax
    DB 03Bh,005h,0E4h,08Eh,000h,010h ; 00002EA2 cmp eax, dword ptr [0x10008ee4]
    DB 00Fh,084h,0BBh,000h,000h,000h ; 00002EA8 je 0x2f69
    DB 08Bh,035h,0D0h,08Dh,000h,010h ; 00002EAE mov esi, dword ptr [0x10008dd0]
    DB 089h,075h,0DCh ; 00002EB4 mov dword ptr [ebp - 0x24], esi
    DB 03Bh,0F7h ; 00002EB7 cmp esi, edi
    DB 074h,004h ; 00002EB9 je 0x2ebf
    DB 039h,03Eh ; 00002EBB cmp dword ptr [esi], edi
    DB 074h,010h ; 00002EBD je 0x2ecf
    DB 068h,020h,002h,000h,000h ; 00002EBF push 0x220
    DB 0E8h,0C9h,00Dh,000h,000h ; 00002EC4 call 0x3c92
    DB 059h ; 00002EC9 pop ecx
    DB 08Bh,0F0h ; 00002ECA mov esi, eax
    DB 089h,075h,0DCh ; 00002ECC mov dword ptr [ebp - 0x24], esi
    DB 03Bh,0F7h ; 00002ECF cmp esi, edi
    DB 074h,07Fh ; 00002ED1 je 0x2f52
    DB 0FFh,075h,008h ; 00002ED3 push dword ptr [ebp + 8]
    DB 0E8h,0CCh,0FDh,0FFh,0FFh ; 00002ED6 call 0x2ca7
    DB 059h ; 00002EDB pop ecx
    DB 089h,045h,0E0h ; 00002EDC mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C7h ; 00002EDF cmp eax, edi
    DB 075h,06Fh ; 00002EE1 jne 0x2f52
    DB 089h,03Eh ; 00002EE3 mov dword ptr [esi], edi
    DB 0A1h,0E4h,08Eh,000h,010h ; 00002EE5 mov eax, dword ptr [0x10008ee4]
    DB 089h,046h,004h ; 00002EEA mov dword ptr [esi + 4], eax
    DB 0A1h,0D4h,08Dh,000h,010h ; 00002EED mov eax, dword ptr [0x10008dd4]
    DB 089h,046h,008h ; 00002EF2 mov dword ptr [esi + 8], eax
    DB 0A1h,0CCh,08Dh,000h,010h ; 00002EF5 mov eax, dword ptr [0x10008dcc]
    DB 089h,046h,00Ch ; 00002EFA mov dword ptr [esi + 0xc], eax
    DB 033h,0C0h ; 00002EFD xor eax, eax
    DB 089h,045h,0E4h ; 00002EFF mov dword ptr [ebp - 0x1c], eax
    DB 083h,0F8h,005h ; 00002F02 cmp eax, 5
    DB 07Dh,010h ; 00002F05 jge 0x2f17
    DB 066h,08Bh,00Ch,045h,0F0h,08Eh,000h,010h ; 00002F07 mov cx, word ptr [eax*2 + 0x10008ef0]
    DB 066h,089h,04Ch,046h,010h ; 00002F0F mov word ptr [esi + eax*2 + 0x10], cx
    DB 040h ; 00002F14 inc eax
    DB 0EBh,0E8h ; 00002F15 jmp 0x2eff
    DB 033h,0C0h ; 00002F17 xor eax, eax
    DB 089h,045h,0E4h ; 00002F19 mov dword ptr [ebp - 0x1c], eax
    DB 03Dh,001h,001h,000h,000h ; 00002F1C cmp eax, 0x101
    DB 07Dh,00Dh ; 00002F21 jge 0x2f30
    DB 08Ah,088h,0E0h,08Dh,000h,010h ; 00002F23 mov cl, byte ptr [eax + 0x10008de0]
    DB 088h,04Ch,030h,01Ch ; 00002F29 mov byte ptr [eax + esi + 0x1c], cl
    DB 040h ; 00002F2D inc eax
    DB 0EBh,0E9h ; 00002F2E jmp 0x2f19
    DB 033h,0C0h ; 00002F30 xor eax, eax
    DB 089h,045h,0E4h ; 00002F32 mov dword ptr [ebp - 0x1c], eax
    DB 03Dh,000h,001h,000h,000h ; 00002F35 cmp eax, 0x100
    DB 07Dh,010h ; 00002F3A jge 0x2f4c
    DB 08Ah,088h,000h,08Fh,000h,010h ; 00002F3C mov cl, byte ptr [eax + 0x10008f00]
    DB 088h,08Ch,030h,01Dh,001h,000h,000h ; 00002F42 mov byte ptr [eax + esi + 0x11d], cl
    DB 040h ; 00002F49 inc eax
    DB 0EBh,0E6h ; 00002F4A jmp 0x2f32
    DB 089h,035h,0D0h,08Dh,000h,010h ; 00002F4C mov dword ptr [0x10008dd0], esi
    DB 083h,07Dh,0E0h,0FFh ; 00002F52 cmp dword ptr [ebp - 0x20], -1
    DB 075h,014h ; 00002F56 jne 0x2f6c
    DB 03Bh,035h,0D0h,08Dh,000h,010h ; 00002F58 cmp esi, dword ptr [0x10008dd0]
    DB 074h,00Ch ; 00002F5E je 0x2f6c
    DB 056h ; 00002F60 push esi
    DB 0E8h,06Eh,0E9h,0FFh,0FFh ; 00002F61 call 0x18d4
    DB 059h ; 00002F66 pop ecx
    DB 0EBh,003h ; 00002F67 jmp 0x2f6c
    DB 089h,07Dh,0E0h ; 00002F69 mov dword ptr [ebp - 0x20], edi
    DB 083h,04Dh,0FCh,0FFh ; 00002F6C or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 00002F70 call 0x2f7e
    DB 08Bh,045h,0E0h ; 00002F75 mov eax, dword ptr [ebp - 0x20]
    DB 0E8h,03Ah,0F4h,0FFh,0FFh ; 00002F78 call 0x23b7
    DB 0C3h ; 00002F7D ret
    DB 06Ah,00Dh ; 00002F7E push 0xd
    DB 0E8h,09Ah,0F7h,0FFh,0FFh ; 00002F80 call 0x271f
    DB 059h ; 00002F85 pop ecx
    DB 0C3h ; 00002F86 ret
    DB 083h,03Dh,02Ch,091h,000h,010h,000h ; 00002F87 cmp dword ptr [0x1000912c], 0
    DB 075h,012h ; 00002F8E jne 0x2fa2
    DB 06Ah,0FDh ; 00002F90 push -3
    DB 0E8h,0A0h,0FEh,0FFh,0FFh ; 00002F92 call 0x2e37
    DB 059h ; 00002F97 pop ecx
    DB 0C7h,005h,02Ch,091h,000h,010h,001h,000h,000h,000h ; 00002F98 mov dword ptr [0x1000912c], 1
    DB 033h,0C0h ; 00002FA2 xor eax, eax
    DB 0C3h ; 00002FA4 ret
    DB 068h,040h,001h,000h,000h ; 00002FA5 push 0x140
    DB 06Ah,000h ; 00002FAA push 0
    DB 0FFh,035h,000h,090h,000h,010h ; 00002FAC push dword ptr [0x10009000]
    DB 0FFh,015h,04Ch,060h,000h,010h ; 00002FB2 call dword ptr [0x1000604c]
    DB 085h,0C0h ; 00002FB8 test eax, eax
    DB 0A3h,0B8h,08Dh,000h,010h ; 00002FBA mov dword ptr [0x10008db8], eax
    DB 075h,001h ; 00002FBF jne 0x2fc2
    DB 0C3h ; 00002FC1 ret
    DB 08Bh,04Ch,024h,004h ; 00002FC2 mov ecx, dword ptr [esp + 4]
    DB 083h,025h,0B0h,08Dh,000h,010h,000h ; 00002FC6 and dword ptr [0x10008db0], 0
    DB 083h,025h,0B4h,08Dh,000h,010h,000h ; 00002FCD and dword ptr [0x10008db4], 0
    DB 0A3h,0C0h,08Dh,000h,010h ; 00002FD4 mov dword ptr [0x10008dc0], eax
    DB 033h,0C0h ; 00002FD9 xor eax, eax
    DB 089h,00Dh,0BCh,08Dh,000h,010h ; 00002FDB mov dword ptr [0x10008dbc], ecx
    DB 0C7h,005h,0C4h,08Dh,000h,010h,010h,000h,000h,000h ; 00002FE1 mov dword ptr [0x10008dc4], 0x10
    DB 040h ; 00002FEB inc eax
    DB 0C3h ; 00002FEC ret
    DB 0A1h,0B4h,08Dh,000h,010h ; 00002FED mov eax, dword ptr [0x10008db4]
    DB 08Dh,00Ch,080h ; 00002FF2 lea ecx, [eax + eax*4]
    DB 0A1h,0B8h,08Dh,000h,010h ; 00002FF5 mov eax, dword ptr [0x10008db8]
    DB 08Dh,00Ch,088h ; 00002FFA lea ecx, [eax + ecx*4]
    DB 0EBh,012h ; 00002FFD jmp 0x3011
    DB 08Bh,054h,024h,004h ; 00002FFF mov edx, dword ptr [esp + 4]
    DB 02Bh,050h,00Ch ; 00003003 sub edx, dword ptr [eax + 0xc]
    DB 081h,0FAh,000h,000h,010h,000h ; 00003006 cmp edx, 0x100000
    DB 072h,009h ; 0000300C jb 0x3017
    DB 083h,0C0h,014h ; 0000300E add eax, 0x14
    DB 03Bh,0C1h ; 00003011 cmp eax, ecx
    DB 072h,0EAh ; 00003013 jb 0x2fff
    DB 033h,0C0h ; 00003015 xor eax, eax
    DB 0C3h ; 00003017 ret
    DB 055h ; 00003018 push ebp
    DB 08Bh,0ECh ; 00003019 mov ebp, esp
    DB 083h,0ECh,010h ; 0000301B sub esp, 0x10
    DB 08Bh,04Dh,008h ; 0000301E mov ecx, dword ptr [ebp + 8]
    DB 08Bh,041h,010h ; 00003021 mov eax, dword ptr [ecx + 0x10]
    DB 056h ; 00003024 push esi
    DB 08Bh,075h,00Ch ; 00003025 mov esi, dword ptr [ebp + 0xc]
    DB 057h ; 00003028 push edi
    DB 08Bh,0FEh ; 00003029 mov edi, esi
    DB 02Bh,079h,00Ch ; 0000302B sub edi, dword ptr [ecx + 0xc]
    DB 083h,0C6h,0FCh ; 0000302E add esi, -4
    DB 0C1h,0EFh,00Fh ; 00003031 shr edi, 0xf
    DB 08Bh,0CFh ; 00003034 mov ecx, edi
    DB 069h,0C9h,004h,002h,000h,000h ; 00003036 imul ecx, ecx, 0x204
    DB 08Dh,08Ch,001h,044h,001h,000h,000h ; 0000303C lea ecx, [ecx + eax + 0x144]
    DB 089h,04Dh,0F0h ; 00003043 mov dword ptr [ebp - 0x10], ecx
    DB 08Bh,00Eh ; 00003046 mov ecx, dword ptr [esi]
    DB 049h ; 00003048 dec ecx
    DB 0F6h,0C1h,001h ; 00003049 test cl, 1
    DB 089h,04Dh,0FCh ; 0000304C mov dword ptr [ebp - 4], ecx
    DB 00Fh,085h,0D7h,002h,000h,000h ; 0000304F jne 0x332c
    DB 053h ; 00003055 push ebx
    DB 08Dh,01Ch,031h ; 00003056 lea ebx, [ecx + esi]
    DB 08Bh,013h ; 00003059 mov edx, dword ptr [ebx]
    DB 089h,055h,0F4h ; 0000305B mov dword ptr [ebp - 0xc], edx
    DB 08Bh,056h,0FCh ; 0000305E mov edx, dword ptr [esi - 4]
    DB 089h,055h,0F8h ; 00003061 mov dword ptr [ebp - 8], edx
    DB 08Bh,055h,0F4h ; 00003064 mov edx, dword ptr [ebp - 0xc]
    DB 0F6h,0C2h,001h ; 00003067 test dl, 1
    DB 089h,05Dh,00Ch ; 0000306A mov dword ptr [ebp + 0xc], ebx
    DB 075h,074h ; 0000306D jne 0x30e3
    DB 0C1h,0FAh,004h ; 0000306F sar edx, 4
    DB 04Ah ; 00003072 dec edx
    DB 083h,0FAh,03Fh ; 00003073 cmp edx, 0x3f
    DB 076h,003h ; 00003076 jbe 0x307b
    DB 06Ah,03Fh ; 00003078 push 0x3f
    DB 05Ah ; 0000307A pop edx
    DB 08Bh,04Bh,004h ; 0000307B mov ecx, dword ptr [ebx + 4]
    DB 03Bh,04Bh,008h ; 0000307E cmp ecx, dword ptr [ebx + 8]
    DB 075h,042h ; 00003081 jne 0x30c5
    DB 083h,0FAh,020h ; 00003083 cmp edx, 0x20
    DB 0BBh,000h,000h,000h,080h ; 00003086 mov ebx, 0x80000000
    DB 073h,019h ; 0000308B jae 0x30a6
    DB 08Bh,0CAh ; 0000308D mov ecx, edx
    DB 0D3h,0EBh ; 0000308F shr ebx, cl
    DB 08Dh,04Ch,002h,004h ; 00003091 lea ecx, [edx + eax + 4]
    DB 0F7h,0D3h ; 00003095 not ebx
    DB 021h,05Ch,0B8h,044h ; 00003097 and dword ptr [eax + edi*4 + 0x44], ebx
    DB 0FEh,009h ; 0000309B dec byte ptr [ecx]
    DB 075h,023h ; 0000309D jne 0x30c2
    DB 08Bh,04Dh,008h ; 0000309F mov ecx, dword ptr [ebp + 8]
    DB 021h,019h ; 000030A2 and dword ptr [ecx], ebx
    DB 0EBh,01Ch ; 000030A4 jmp 0x30c2
    DB 08Dh,04Ah,0E0h ; 000030A6 lea ecx, [edx - 0x20]
    DB 0D3h,0EBh ; 000030A9 shr ebx, cl
    DB 08Dh,04Ch,002h,004h ; 000030AB lea ecx, [edx + eax + 4]
    DB 0F7h,0D3h ; 000030AF not ebx
    DB 021h,09Ch,0B8h,0C4h,000h,000h,000h ; 000030B1 and dword ptr [eax + edi*4 + 0xc4], ebx
    DB 0FEh,009h ; 000030B8 dec byte ptr [ecx]
    DB 075h,006h ; 000030BA jne 0x30c2
    DB 08Bh,04Dh,008h ; 000030BC mov ecx, dword ptr [ebp + 8]
    DB 021h,059h,004h ; 000030BF and dword ptr [ecx + 4], ebx
    DB 08Bh,05Dh,00Ch ; 000030C2 mov ebx, dword ptr [ebp + 0xc]
    DB 08Bh,053h,008h ; 000030C5 mov edx, dword ptr [ebx + 8]
    DB 08Bh,05Bh,004h ; 000030C8 mov ebx, dword ptr [ebx + 4]
    DB 08Bh,04Dh,0FCh ; 000030CB mov ecx, dword ptr [ebp - 4]
    DB 003h,04Dh,0F4h ; 000030CE add ecx, dword ptr [ebp - 0xc]
    DB 089h,05Ah,004h ; 000030D1 mov dword ptr [edx + 4], ebx
    DB 08Bh,055h,00Ch ; 000030D4 mov edx, dword ptr [ebp + 0xc]
    DB 08Bh,05Ah,004h ; 000030D7 mov ebx, dword ptr [edx + 4]
    DB 08Bh,052h,008h ; 000030DA mov edx, dword ptr [edx + 8]
    DB 089h,053h,008h ; 000030DD mov dword ptr [ebx + 8], edx
    DB 089h,04Dh,0FCh ; 000030E0 mov dword ptr [ebp - 4], ecx
    DB 08Bh,0D1h ; 000030E3 mov edx, ecx
    DB 0C1h,0FAh,004h ; 000030E5 sar edx, 4
    DB 04Ah ; 000030E8 dec edx
    DB 083h,0FAh,03Fh ; 000030E9 cmp edx, 0x3f
    DB 076h,003h ; 000030EC jbe 0x30f1
    DB 06Ah,03Fh ; 000030EE push 0x3f
    DB 05Ah ; 000030F0 pop edx
    DB 08Bh,05Dh,0F8h ; 000030F1 mov ebx, dword ptr [ebp - 8]
    DB 083h,0E3h,001h ; 000030F4 and ebx, 1
    DB 089h,05Dh,0F4h ; 000030F7 mov dword ptr [ebp - 0xc], ebx
    DB 00Fh,085h,08Fh,000h,000h,000h ; 000030FA jne 0x318f
    DB 02Bh,075h,0F8h ; 00003100 sub esi, dword ptr [ebp - 8]
    DB 08Bh,05Dh,0F8h ; 00003103 mov ebx, dword ptr [ebp - 8]
    DB 0C1h,0FBh,004h ; 00003106 sar ebx, 4
    DB 06Ah,03Fh ; 00003109 push 0x3f
    DB 089h,075h,00Ch ; 0000310B mov dword ptr [ebp + 0xc], esi
    DB 04Bh ; 0000310E dec ebx
    DB 05Eh ; 0000310F pop esi
    DB 03Bh,0DEh ; 00003110 cmp ebx, esi
    DB 076h,002h ; 00003112 jbe 0x3116
    DB 08Bh,0DEh ; 00003114 mov ebx, esi
    DB 003h,04Dh,0F8h ; 00003116 add ecx, dword ptr [ebp - 8]
    DB 08Bh,0D1h ; 00003119 mov edx, ecx
    DB 0C1h,0FAh,004h ; 0000311B sar edx, 4
    DB 04Ah ; 0000311E dec edx
    DB 03Bh,0D6h ; 0000311F cmp edx, esi
    DB 089h,04Dh,0FCh ; 00003121 mov dword ptr [ebp - 4], ecx
    DB 076h,002h ; 00003124 jbe 0x3128
    DB 08Bh,0D6h ; 00003126 mov edx, esi
    DB 03Bh,0DAh ; 00003128 cmp ebx, edx
    DB 074h,05Eh ; 0000312A je 0x318a
    DB 08Bh,04Dh,00Ch ; 0000312C mov ecx, dword ptr [ebp + 0xc]
    DB 08Bh,071h,004h ; 0000312F mov esi, dword ptr [ecx + 4]
    DB 03Bh,071h,008h ; 00003132 cmp esi, dword ptr [ecx + 8]
    DB 075h,03Bh ; 00003135 jne 0x3172
    DB 083h,0FBh,020h ; 00003137 cmp ebx, 0x20
    DB 0BEh,000h,000h,000h,080h ; 0000313A mov esi, 0x80000000
    DB 073h,017h ; 0000313F jae 0x3158
    DB 08Bh,0CBh ; 00003141 mov ecx, ebx
    DB 0D3h,0EEh ; 00003143 shr esi, cl
    DB 0F7h,0D6h ; 00003145 not esi
    DB 021h,074h,0B8h,044h ; 00003147 and dword ptr [eax + edi*4 + 0x44], esi
    DB 0FEh,04Ch,003h,004h ; 0000314B dec byte ptr [ebx + eax + 4]
    DB 075h,021h ; 0000314F jne 0x3172
    DB 08Bh,04Dh,008h ; 00003151 mov ecx, dword ptr [ebp + 8]
    DB 021h,031h ; 00003154 and dword ptr [ecx], esi
    DB 0EBh,01Ah ; 00003156 jmp 0x3172
    DB 08Dh,04Bh,0E0h ; 00003158 lea ecx, [ebx - 0x20]
    DB 0D3h,0EEh ; 0000315B shr esi, cl
    DB 0F7h,0D6h ; 0000315D not esi
    DB 021h,0B4h,0B8h,0C4h,000h,000h,000h ; 0000315F and dword ptr [eax + edi*4 + 0xc4], esi
    DB 0FEh,04Ch,003h,004h ; 00003166 dec byte ptr [ebx + eax + 4]
    DB 075h,006h ; 0000316A jne 0x3172
    DB 08Bh,04Dh,008h ; 0000316C mov ecx, dword ptr [ebp + 8]
    DB 021h,071h,004h ; 0000316F and dword ptr [ecx + 4], esi
    DB 08Bh,04Dh,00Ch ; 00003172 mov ecx, dword ptr [ebp + 0xc]
    DB 08Bh,071h,008h ; 00003175 mov esi, dword ptr [ecx + 8]
    DB 08Bh,049h,004h ; 00003178 mov ecx, dword ptr [ecx + 4]
    DB 089h,04Eh,004h ; 0000317B mov dword ptr [esi + 4], ecx
    DB 08Bh,04Dh,00Ch ; 0000317E mov ecx, dword ptr [ebp + 0xc]
    DB 08Bh,071h,004h ; 00003181 mov esi, dword ptr [ecx + 4]
    DB 08Bh,049h,008h ; 00003184 mov ecx, dword ptr [ecx + 8]
    DB 089h,04Eh,008h ; 00003187 mov dword ptr [esi + 8], ecx
    DB 08Bh,075h,00Ch ; 0000318A mov esi, dword ptr [ebp + 0xc]
    DB 0EBh,003h ; 0000318D jmp 0x3192
    DB 08Bh,05Dh,008h ; 0000318F mov ebx, dword ptr [ebp + 8]
    DB 083h,07Dh,0F4h,000h ; 00003192 cmp dword ptr [ebp - 0xc], 0
    DB 075h,008h ; 00003196 jne 0x31a0
    DB 03Bh,0DAh ; 00003198 cmp ebx, edx
    DB 00Fh,084h,080h,000h,000h,000h ; 0000319A je 0x3220
    DB 08Bh,04Dh,0F0h ; 000031A0 mov ecx, dword ptr [ebp - 0x10]
    DB 08Dh,00Ch,0D1h ; 000031A3 lea ecx, [ecx + edx*8]
    DB 08Bh,059h,004h ; 000031A6 mov ebx, dword ptr [ecx + 4]
    DB 089h,04Eh,008h ; 000031A9 mov dword ptr [esi + 8], ecx
    DB 089h,05Eh,004h ; 000031AC mov dword ptr [esi + 4], ebx
    DB 089h,071h,004h ; 000031AF mov dword ptr [ecx + 4], esi
    DB 08Bh,04Eh,004h ; 000031B2 mov ecx, dword ptr [esi + 4]
    DB 089h,071h,008h ; 000031B5 mov dword ptr [ecx + 8], esi
    DB 08Bh,04Eh,004h ; 000031B8 mov ecx, dword ptr [esi + 4]
    DB 03Bh,04Eh,008h ; 000031BB cmp ecx, dword ptr [esi + 8]
    DB 075h,060h ; 000031BE jne 0x3220
    DB 08Ah,04Ch,002h,004h ; 000031C0 mov cl, byte ptr [edx + eax + 4]
    DB 088h,04Dh,00Fh ; 000031C4 mov byte ptr [ebp + 0xf], cl
    DB 0FEh,0C1h ; 000031C7 inc cl
    DB 083h,0FAh,020h ; 000031C9 cmp edx, 0x20
    DB 088h,04Ch,002h,004h ; 000031CC mov byte ptr [edx + eax + 4], cl
    DB 073h,025h ; 000031D0 jae 0x31f7
    DB 080h,07Dh,00Fh,000h ; 000031D2 cmp byte ptr [ebp + 0xf], 0
    DB 075h,00Eh ; 000031D6 jne 0x31e6
    DB 08Bh,0CAh ; 000031D8 mov ecx, edx
    DB 0BBh,000h,000h,000h,080h ; 000031DA mov ebx, 0x80000000
    DB 0D3h,0EBh ; 000031DF shr ebx, cl
    DB 08Bh,04Dh,008h ; 000031E1 mov ecx, dword ptr [ebp + 8]
    DB 009h,019h ; 000031E4 or dword ptr [ecx], ebx
    DB 0BBh,000h,000h,000h,080h ; 000031E6 mov ebx, 0x80000000
    DB 08Bh,0CAh ; 000031EB mov ecx, edx
    DB 0D3h,0EBh ; 000031ED shr ebx, cl
    DB 08Dh,044h,0B8h,044h ; 000031EF lea eax, [eax + edi*4 + 0x44]
    DB 009h,018h ; 000031F3 or dword ptr [eax], ebx
    DB 0EBh,029h ; 000031F5 jmp 0x3220
    DB 080h,07Dh,00Fh,000h ; 000031F7 cmp byte ptr [ebp + 0xf], 0
    DB 075h,010h ; 000031FB jne 0x320d
    DB 08Dh,04Ah,0E0h ; 000031FD lea ecx, [edx - 0x20]
    DB 0BBh,000h,000h,000h,080h ; 00003200 mov ebx, 0x80000000
    DB 0D3h,0EBh ; 00003205 shr ebx, cl
    DB 08Bh,04Dh,008h ; 00003207 mov ecx, dword ptr [ebp + 8]
    DB 009h,059h,004h ; 0000320A or dword ptr [ecx + 4], ebx
    DB 08Dh,04Ah,0E0h ; 0000320D lea ecx, [edx - 0x20]
    DB 0BAh,000h,000h,000h,080h ; 00003210 mov edx, 0x80000000
    DB 0D3h,0EAh ; 00003215 shr edx, cl
    DB 08Dh,084h,0B8h,0C4h,000h,000h,000h ; 00003217 lea eax, [eax + edi*4 + 0xc4]
    DB 009h,010h ; 0000321E or dword ptr [eax], edx
    DB 08Bh,045h,0FCh ; 00003220 mov eax, dword ptr [ebp - 4]
    DB 089h,006h ; 00003223 mov dword ptr [esi], eax
    DB 089h,044h,030h,0FCh ; 00003225 mov dword ptr [eax + esi - 4], eax
    DB 08Bh,045h,0F0h ; 00003229 mov eax, dword ptr [ebp - 0x10]
    DB 0FFh,008h ; 0000322C dec dword ptr [eax]
    DB 00Fh,085h,0F7h,000h,000h,000h ; 0000322E jne 0x332b
    DB 0A1h,0B0h,08Dh,000h,010h ; 00003234 mov eax, dword ptr [0x10008db0]
    DB 085h,0C0h ; 00003239 test eax, eax
    DB 00Fh,084h,0DCh,000h,000h,000h ; 0000323B je 0x331d
    DB 08Bh,00Dh,0C8h,08Dh,000h,010h ; 00003241 mov ecx, dword ptr [0x10008dc8]
    DB 08Bh,035h,080h,060h,000h,010h ; 00003247 mov esi, dword ptr [0x10006080]
    DB 068h,000h,040h,000h,000h ; 0000324D push 0x4000
    DB 0C1h,0E1h,00Fh ; 00003252 shl ecx, 0xf
    DB 003h,048h,00Ch ; 00003255 add ecx, dword ptr [eax + 0xc]
    DB 0BBh,000h,080h,000h,000h ; 00003258 mov ebx, 0x8000
    DB 053h ; 0000325D push ebx
    DB 051h ; 0000325E push ecx
    DB 0FFh,0D6h ; 0000325F call esi
    DB 08Bh,00Dh,0C8h,08Dh,000h,010h ; 00003261 mov ecx, dword ptr [0x10008dc8]
    DB 0A1h,0B0h,08Dh,000h,010h ; 00003267 mov eax, dword ptr [0x10008db0]
    DB 0BAh,000h,000h,000h,080h ; 0000326C mov edx, 0x80000000
    DB 0D3h,0EAh ; 00003271 shr edx, cl
    DB 009h,050h,008h ; 00003273 or dword ptr [eax + 8], edx
    DB 0A1h,0B0h,08Dh,000h,010h ; 00003276 mov eax, dword ptr [0x10008db0]
    DB 08Bh,040h,010h ; 0000327B mov eax, dword ptr [eax + 0x10]
    DB 08Bh,00Dh,0C8h,08Dh,000h,010h ; 0000327E mov ecx, dword ptr [0x10008dc8]
    DB 083h,0A4h,088h,0C4h,000h,000h,000h,000h ; 00003284 and dword ptr [eax + ecx*4 + 0xc4], 0
    DB 0A1h,0B0h,08Dh,000h,010h ; 0000328C mov eax, dword ptr [0x10008db0]
    DB 08Bh,040h,010h ; 00003291 mov eax, dword ptr [eax + 0x10]
    DB 0FEh,048h,043h ; 00003294 dec byte ptr [eax + 0x43]
    DB 0A1h,0B0h,08Dh,000h,010h ; 00003297 mov eax, dword ptr [0x10008db0]
    DB 08Bh,048h,010h ; 0000329C mov ecx, dword ptr [eax + 0x10]
    DB 080h,079h,043h,000h ; 0000329F cmp byte ptr [ecx + 0x43], 0
    DB 075h,009h ; 000032A3 jne 0x32ae
    DB 083h,060h,004h,0FEh ; 000032A5 and dword ptr [eax + 4], 0xfffffffe
    DB 0A1h,0B0h,08Dh,000h,010h ; 000032A9 mov eax, dword ptr [0x10008db0]
    DB 083h,078h,008h,0FFh ; 000032AE cmp dword ptr [eax + 8], -1
    DB 075h,069h ; 000032B2 jne 0x331d
    DB 053h ; 000032B4 push ebx
    DB 06Ah,000h ; 000032B5 push 0
    DB 0FFh,070h,00Ch ; 000032B7 push dword ptr [eax + 0xc]
    DB 0FFh,0D6h ; 000032BA call esi
    DB 0A1h,0B0h,08Dh,000h,010h ; 000032BC mov eax, dword ptr [0x10008db0]
    DB 0FFh,070h,010h ; 000032C1 push dword ptr [eax + 0x10]
    DB 06Ah,000h ; 000032C4 push 0
    DB 0FFh,035h,000h,090h,000h,010h ; 000032C6 push dword ptr [0x10009000]
    DB 0FFh,015h,048h,060h,000h,010h ; 000032CC call dword ptr [0x10006048]
    DB 0A1h,0B4h,08Dh,000h,010h ; 000032D2 mov eax, dword ptr [0x10008db4]
    DB 08Bh,015h,0B8h,08Dh,000h,010h ; 000032D7 mov edx, dword ptr [0x10008db8]
    DB 08Dh,004h,080h ; 000032DD lea eax, [eax + eax*4]
    DB 0C1h,0E0h,002h ; 000032E0 shl eax, 2
    DB 08Bh,0C8h ; 000032E3 mov ecx, eax
    DB 0A1h,0B0h,08Dh,000h,010h ; 000032E5 mov eax, dword ptr [0x10008db0]
    DB 02Bh,0C8h ; 000032EA sub ecx, eax
    DB 08Dh,04Ch,011h,0ECh ; 000032EC lea ecx, [ecx + edx - 0x14]
    DB 051h ; 000032F0 push ecx
    DB 08Dh,048h,014h ; 000032F1 lea ecx, [eax + 0x14]
    DB 051h ; 000032F4 push ecx
    DB 050h ; 000032F5 push eax
    DB 0E8h,095h,020h,000h,000h ; 000032F6 call 0x5390
    DB 08Bh,045h,008h ; 000032FB mov eax, dword ptr [ebp + 8]
    DB 083h,0C4h,00Ch ; 000032FE add esp, 0xc
    DB 0FFh,00Dh,0B4h,08Dh,000h,010h ; 00003301 dec dword ptr [0x10008db4]
    DB 03Bh,005h,0B0h,08Dh,000h,010h ; 00003307 cmp eax, dword ptr [0x10008db0]
    DB 076h,004h ; 0000330D jbe 0x3313
    DB 083h,06Dh,008h,014h ; 0000330F sub dword ptr [ebp + 8], 0x14
    DB 0A1h,0B8h,08Dh,000h,010h ; 00003313 mov eax, dword ptr [0x10008db8]
    DB 0A3h,0C0h,08Dh,000h,010h ; 00003318 mov dword ptr [0x10008dc0], eax
    DB 08Bh,045h,008h ; 0000331D mov eax, dword ptr [ebp + 8]
    DB 0A3h,0B0h,08Dh,000h,010h ; 00003320 mov dword ptr [0x10008db0], eax
    DB 089h,03Dh,0C8h,08Dh,000h,010h ; 00003325 mov dword ptr [0x10008dc8], edi
    DB 05Bh ; 0000332B pop ebx
    DB 05Fh ; 0000332C pop edi
    DB 05Eh ; 0000332D pop esi
    DB 0C9h ; 0000332E leave
    DB 0C3h ; 0000332F ret
    DB 0A1h,0B4h,08Dh,000h,010h ; 00003330 mov eax, dword ptr [0x10008db4]
    DB 08Bh,00Dh,0C4h,08Dh,000h,010h ; 00003335 mov ecx, dword ptr [0x10008dc4]
    DB 057h ; 0000333B push edi
    DB 033h,0FFh ; 0000333C xor edi, edi
    DB 03Bh,0C1h ; 0000333E cmp eax, ecx
    DB 075h,034h ; 00003340 jne 0x3376
    DB 08Dh,044h,089h,050h ; 00003342 lea eax, [ecx + ecx*4 + 0x50]
    DB 0C1h,0E0h,002h ; 00003346 shl eax, 2
    DB 050h ; 00003349 push eax
    DB 0FFh,035h,0B8h,08Dh,000h,010h ; 0000334A push dword ptr [0x10008db8]
    DB 057h ; 00003350 push edi
    DB 0FFh,035h,000h,090h,000h,010h ; 00003351 push dword ptr [0x10009000]
    DB 0FFh,015h,0A4h,060h,000h,010h ; 00003357 call dword ptr [0x100060a4]
    DB 03Bh,0C7h ; 0000335D cmp eax, edi
    DB 075h,004h ; 0000335F jne 0x3365
    DB 033h,0C0h ; 00003361 xor eax, eax
    DB 05Fh ; 00003363 pop edi
    DB 0C3h ; 00003364 ret
    DB 083h,005h,0C4h,08Dh,000h,010h,010h ; 00003365 add dword ptr [0x10008dc4], 0x10
    DB 0A3h,0B8h,08Dh,000h,010h ; 0000336C mov dword ptr [0x10008db8], eax
    DB 0A1h,0B4h,08Dh,000h,010h ; 00003371 mov eax, dword ptr [0x10008db4]
    DB 08Bh,00Dh,0B8h,08Dh,000h,010h ; 00003376 mov ecx, dword ptr [0x10008db8]
    DB 056h ; 0000337C push esi
    DB 068h,0C4h,041h,000h,000h ; 0000337D push 0x41c4
    DB 06Ah,008h ; 00003382 push 8
    DB 0FFh,035h,000h,090h,000h,010h ; 00003384 push dword ptr [0x10009000]
    DB 08Dh,004h,080h ; 0000338A lea eax, [eax + eax*4]
    DB 08Dh,034h,081h ; 0000338D lea esi, [ecx + eax*4]
    DB 0FFh,015h,04Ch,060h,000h,010h ; 00003390 call dword ptr [0x1000604c]
    DB 03Bh,0C7h ; 00003396 cmp eax, edi
    DB 089h,046h,010h ; 00003398 mov dword ptr [esi + 0x10], eax
    DB 075h,004h ; 0000339B jne 0x33a1
    DB 033h,0C0h ; 0000339D xor eax, eax
    DB 0EBh,043h ; 0000339F jmp 0x33e4
    DB 06Ah,004h ; 000033A1 push 4
    DB 068h,000h,020h,000h,000h ; 000033A3 push 0x2000
    DB 068h,000h,000h,010h,000h ; 000033A8 push 0x100000
    DB 057h ; 000033AD push edi
    DB 0FFh,015h,0A0h,060h,000h,010h ; 000033AE call dword ptr [0x100060a0]
    DB 03Bh,0C7h ; 000033B4 cmp eax, edi
    DB 089h,046h,00Ch ; 000033B6 mov dword ptr [esi + 0xc], eax
    DB 075h,012h ; 000033B9 jne 0x33cd
    DB 0FFh,076h,010h ; 000033BB push dword ptr [esi + 0x10]
    DB 057h ; 000033BE push edi
    DB 0FFh,035h,000h,090h,000h,010h ; 000033BF push dword ptr [0x10009000]
    DB 0FFh,015h,048h,060h,000h,010h ; 000033C5 call dword ptr [0x10006048]
    DB 0EBh,0D0h ; 000033CB jmp 0x339d
    DB 083h,04Eh,008h,0FFh ; 000033CD or dword ptr [esi + 8], 0xffffffff
    DB 089h,03Eh ; 000033D1 mov dword ptr [esi], edi
    DB 089h,07Eh,004h ; 000033D3 mov dword ptr [esi + 4], edi
    DB 0FFh,005h,0B4h,08Dh,000h,010h ; 000033D6 inc dword ptr [0x10008db4]
    DB 08Bh,046h,010h ; 000033DC mov eax, dword ptr [esi + 0x10]
    DB 083h,008h,0FFh ; 000033DF or dword ptr [eax], 0xffffffff
    DB 08Bh,0C6h ; 000033E2 mov eax, esi
    DB 05Eh ; 000033E4 pop esi
    DB 05Fh ; 000033E5 pop edi
    DB 0C3h ; 000033E6 ret
    DB 055h ; 000033E7 push ebp
    DB 08Bh,0ECh ; 000033E8 mov ebp, esp
    DB 051h ; 000033EA push ecx
    DB 051h ; 000033EB push ecx
    DB 08Bh,04Dh,008h ; 000033EC mov ecx, dword ptr [ebp + 8]
    DB 08Bh,041h,008h ; 000033EF mov eax, dword ptr [ecx + 8]
    DB 053h ; 000033F2 push ebx
    DB 056h ; 000033F3 push esi
    DB 08Bh,071h,010h ; 000033F4 mov esi, dword ptr [ecx + 0x10]
    DB 057h ; 000033F7 push edi
    DB 033h,0DBh ; 000033F8 xor ebx, ebx
    DB 0EBh,003h ; 000033FA jmp 0x33ff
    DB 0D1h,0E0h ; 000033FC shl eax, 1
    DB 043h ; 000033FE inc ebx
    DB 085h,0C0h ; 000033FF test eax, eax
    DB 07Dh,0F9h ; 00003401 jge 0x33fc
    DB 08Bh,0C3h ; 00003403 mov eax, ebx
    DB 069h,0C0h,004h,002h,000h,000h ; 00003405 imul eax, eax, 0x204
    DB 08Dh,084h,030h,044h,001h,000h,000h ; 0000340B lea eax, [eax + esi + 0x144]
    DB 06Ah,03Fh ; 00003412 push 0x3f
    DB 089h,045h,0F8h ; 00003414 mov dword ptr [ebp - 8], eax
    DB 05Ah ; 00003417 pop edx
    DB 089h,040h,008h ; 00003418 mov dword ptr [eax + 8], eax
    DB 089h,040h,004h ; 0000341B mov dword ptr [eax + 4], eax
    DB 083h,0C0h,008h ; 0000341E add eax, 8
    DB 04Ah ; 00003421 dec edx
    DB 075h,0F4h ; 00003422 jne 0x3418
    DB 06Ah,004h ; 00003424 push 4
    DB 08Bh,0FBh ; 00003426 mov edi, ebx
    DB 068h,000h,010h,000h,000h ; 00003428 push 0x1000
    DB 0C1h,0E7h,00Fh ; 0000342D shl edi, 0xf
    DB 003h,079h,00Ch ; 00003430 add edi, dword ptr [ecx + 0xc]
    DB 068h,000h,080h,000h,000h ; 00003433 push 0x8000
    DB 057h ; 00003438 push edi
    DB 0FFh,015h,0A0h,060h,000h,010h ; 00003439 call dword ptr [0x100060a0]
    DB 085h,0C0h ; 0000343F test eax, eax
    DB 075h,008h ; 00003441 jne 0x344b
    DB 083h,0C8h,0FFh ; 00003443 or eax, 0xffffffff
    DB 0E9h,09Dh,000h,000h,000h ; 00003446 jmp 0x34e8
    DB 08Dh,097h,000h,070h,000h,000h ; 0000344B lea edx, [edi + 0x7000]
    DB 03Bh,0FAh ; 00003451 cmp edi, edx
    DB 089h,055h,0FCh ; 00003453 mov dword ptr [ebp - 4], edx
    DB 077h,043h ; 00003456 ja 0x349b
    DB 08Bh,0CAh ; 00003458 mov ecx, edx
    DB 02Bh,0CFh ; 0000345A sub ecx, edi
    DB 0C1h,0E9h,00Ch ; 0000345C shr ecx, 0xc
    DB 08Dh,047h,010h ; 0000345F lea eax, [edi + 0x10]
    DB 041h ; 00003462 inc ecx
    DB 083h,048h,0F8h,0FFh ; 00003463 or dword ptr [eax - 8], 0xffffffff
    DB 083h,088h,0ECh,00Fh,000h,000h,0FFh ; 00003467 or dword ptr [eax + 0xfec], 0xffffffff
    DB 08Dh,090h,0FCh,00Fh,000h,000h ; 0000346E lea edx, [eax + 0xffc]
    DB 089h,010h ; 00003474 mov dword ptr [eax], edx
    DB 08Dh,090h,0FCh,0EFh,0FFh,0FFh ; 00003476 lea edx, [eax - 0x1004]
    DB 0C7h,040h,0FCh,0F0h,00Fh,000h,000h ; 0000347C mov dword ptr [eax - 4], 0xff0
    DB 089h,050h,004h ; 00003483 mov dword ptr [eax + 4], edx
    DB 0C7h,080h,0E8h,00Fh,000h,000h,0F0h,00Fh,000h,000h ; 00003486 mov dword ptr [eax + 0xfe8], 0xff0
    DB 005h,000h,010h,000h,000h ; 00003490 add eax, 0x1000
    DB 049h ; 00003495 dec ecx
    DB 075h,0CBh ; 00003496 jne 0x3463
    DB 08Bh,055h,0FCh ; 00003498 mov edx, dword ptr [ebp - 4]
    DB 08Bh,045h,0F8h ; 0000349B mov eax, dword ptr [ebp - 8]
    DB 005h,0F8h,001h,000h,000h ; 0000349E add eax, 0x1f8
    DB 08Dh,04Fh,00Ch ; 000034A3 lea ecx, [edi + 0xc]
    DB 089h,048h,004h ; 000034A6 mov dword ptr [eax + 4], ecx
    DB 089h,041h,008h ; 000034A9 mov dword ptr [ecx + 8], eax
    DB 08Dh,04Ah,00Ch ; 000034AC lea ecx, [edx + 0xc]
    DB 089h,048h,008h ; 000034AF mov dword ptr [eax + 8], ecx
    DB 089h,041h,004h ; 000034B2 mov dword ptr [ecx + 4], eax
    DB 083h,064h,09Eh,044h,000h ; 000034B5 and dword ptr [esi + ebx*4 + 0x44], 0
    DB 033h,0FFh ; 000034BA xor edi, edi
    DB 047h ; 000034BC inc edi
    DB 089h,0BCh,09Eh,0C4h,000h,000h,000h ; 000034BD mov dword ptr [esi + ebx*4 + 0xc4], edi
    DB 08Ah,046h,043h ; 000034C4 mov al, byte ptr [esi + 0x43]
    DB 08Ah,0C8h ; 000034C7 mov cl, al
    DB 0FEh,0C1h ; 000034C9 inc cl
    DB 084h,0C0h ; 000034CB test al, al
    DB 08Bh,045h,008h ; 000034CD mov eax, dword ptr [ebp + 8]
    DB 088h,04Eh,043h ; 000034D0 mov byte ptr [esi + 0x43], cl
    DB 075h,003h ; 000034D3 jne 0x34d8
    DB 009h,078h,004h ; 000034D5 or dword ptr [eax + 4], edi
    DB 0BAh,000h,000h,000h,080h ; 000034D8 mov edx, 0x80000000
    DB 08Bh,0CBh ; 000034DD mov ecx, ebx
    DB 0D3h,0EAh ; 000034DF shr edx, cl
    DB 0F7h,0D2h ; 000034E1 not edx
    DB 021h,050h,008h ; 000034E3 and dword ptr [eax + 8], edx
    DB 08Bh,0C3h ; 000034E6 mov eax, ebx
    DB 05Fh ; 000034E8 pop edi
    DB 05Eh ; 000034E9 pop esi
    DB 05Bh ; 000034EA pop ebx
    DB 0C9h ; 000034EB leave
    DB 0C3h ; 000034EC ret
    DB 055h ; 000034ED push ebp
    DB 08Bh,0ECh ; 000034EE mov ebp, esp
    DB 083h,0ECh,00Ch ; 000034F0 sub esp, 0xc
    DB 08Bh,04Dh,008h ; 000034F3 mov ecx, dword ptr [ebp + 8]
    DB 08Bh,041h,010h ; 000034F6 mov eax, dword ptr [ecx + 0x10]
    DB 053h ; 000034F9 push ebx
    DB 056h ; 000034FA push esi
    DB 08Bh,075h,010h ; 000034FB mov esi, dword ptr [ebp + 0x10]
    DB 057h ; 000034FE push edi
    DB 08Bh,07Dh,00Ch ; 000034FF mov edi, dword ptr [ebp + 0xc]
    DB 08Bh,0D7h ; 00003502 mov edx, edi
    DB 02Bh,051h,00Ch ; 00003504 sub edx, dword ptr [ecx + 0xc]
    DB 083h,0C6h,017h ; 00003507 add esi, 0x17
    DB 0C1h,0EAh,00Fh ; 0000350A shr edx, 0xf
    DB 08Bh,0CAh ; 0000350D mov ecx, edx
    DB 069h,0C9h,004h,002h,000h,000h ; 0000350F imul ecx, ecx, 0x204
    DB 08Dh,08Ch,001h,044h,001h,000h,000h ; 00003515 lea ecx, [ecx + eax + 0x144]
    DB 089h,04Dh,0F4h ; 0000351C mov dword ptr [ebp - 0xc], ecx
    DB 08Bh,04Fh,0FCh ; 0000351F mov ecx, dword ptr [edi - 4]
    DB 083h,0E6h,0F0h ; 00003522 and esi, 0xfffffff0
    DB 049h ; 00003525 dec ecx
    DB 03Bh,0F1h ; 00003526 cmp esi, ecx
    DB 08Dh,07Ch,039h,0FCh ; 00003528 lea edi, [ecx + edi - 4]
    DB 08Bh,01Fh ; 0000352C mov ebx, dword ptr [edi]
    DB 089h,04Dh,010h ; 0000352E mov dword ptr [ebp + 0x10], ecx
    DB 089h,05Dh,0FCh ; 00003531 mov dword ptr [ebp - 4], ebx
    DB 00Fh,08Eh,055h,001h,000h,000h ; 00003534 jle 0x368f
    DB 0F6h,0C3h,001h ; 0000353A test bl, 1
    DB 00Fh,085h,045h,001h,000h,000h ; 0000353D jne 0x3688
    DB 003h,0D9h ; 00003543 add ebx, ecx
    DB 03Bh,0F3h ; 00003545 cmp esi, ebx
    DB 00Fh,08Fh,03Bh,001h,000h,000h ; 00003547 jg 0x3688
    DB 08Bh,04Dh,0FCh ; 0000354D mov ecx, dword ptr [ebp - 4]
    DB 0C1h,0F9h,004h ; 00003550 sar ecx, 4
    DB 049h ; 00003553 dec ecx
    DB 083h,0F9h,03Fh ; 00003554 cmp ecx, 0x3f
    DB 089h,04Dh,0F8h ; 00003557 mov dword ptr [ebp - 8], ecx
    DB 076h,006h ; 0000355A jbe 0x3562
    DB 06Ah,03Fh ; 0000355C push 0x3f
    DB 059h ; 0000355E pop ecx
    DB 089h,04Dh,0F8h ; 0000355F mov dword ptr [ebp - 8], ecx
    DB 08Bh,05Fh,004h ; 00003562 mov ebx, dword ptr [edi + 4]
    DB 03Bh,05Fh,008h ; 00003565 cmp ebx, dword ptr [edi + 8]
    DB 075h,043h ; 00003568 jne 0x35ad
    DB 083h,0F9h,020h ; 0000356A cmp ecx, 0x20
    DB 0BBh,000h,000h,000h,080h ; 0000356D mov ebx, 0x80000000
    DB 073h,01Ah ; 00003572 jae 0x358e
    DB 0D3h,0EBh ; 00003574 shr ebx, cl
    DB 08Bh,04Dh,0F8h ; 00003576 mov ecx, dword ptr [ebp - 8]
    DB 08Dh,04Ch,001h,004h ; 00003579 lea ecx, [ecx + eax + 4]
    DB 0F7h,0D3h ; 0000357D not ebx
    DB 021h,05Ch,090h,044h ; 0000357F and dword ptr [eax + edx*4 + 0x44], ebx
    DB 0FEh,009h ; 00003583 dec byte ptr [ecx]
    DB 075h,026h ; 00003585 jne 0x35ad
    DB 08Bh,04Dh,008h ; 00003587 mov ecx, dword ptr [ebp + 8]
    DB 021h,019h ; 0000358A and dword ptr [ecx], ebx
    DB 0EBh,01Fh ; 0000358C jmp 0x35ad
    DB 083h,0C1h,0E0h ; 0000358E add ecx, -0x20
    DB 0D3h,0EBh ; 00003591 shr ebx, cl
    DB 08Bh,04Dh,0F8h ; 00003593 mov ecx, dword ptr [ebp - 8]
    DB 08Dh,04Ch,001h,004h ; 00003596 lea ecx, [ecx + eax + 4]
    DB 0F7h,0D3h ; 0000359A not ebx
    DB 021h,09Ch,090h,0C4h,000h,000h,000h ; 0000359C and dword ptr [eax + edx*4 + 0xc4], ebx
    DB 0FEh,009h ; 000035A3 dec byte ptr [ecx]
    DB 075h,006h ; 000035A5 jne 0x35ad
    DB 08Bh,04Dh,008h ; 000035A7 mov ecx, dword ptr [ebp + 8]
    DB 021h,059h,004h ; 000035AA and dword ptr [ecx + 4], ebx
    DB 08Bh,04Fh,008h ; 000035AD mov ecx, dword ptr [edi + 8]
    DB 08Bh,05Fh,004h ; 000035B0 mov ebx, dword ptr [edi + 4]
    DB 089h,059h,004h ; 000035B3 mov dword ptr [ecx + 4], ebx
    DB 08Bh,04Fh,004h ; 000035B6 mov ecx, dword ptr [edi + 4]
    DB 08Bh,07Fh,008h ; 000035B9 mov edi, dword ptr [edi + 8]
    DB 089h,079h,008h ; 000035BC mov dword ptr [ecx + 8], edi
    DB 08Bh,04Dh,010h ; 000035BF mov ecx, dword ptr [ebp + 0x10]
    DB 02Bh,0CEh ; 000035C2 sub ecx, esi
    DB 001h,04Dh,0FCh ; 000035C4 add dword ptr [ebp - 4], ecx
    DB 083h,07Dh,0FCh,000h ; 000035C7 cmp dword ptr [ebp - 4], 0
    DB 00Fh,08Eh,0A5h,000h,000h,000h ; 000035CB jle 0x3676
    DB 08Bh,07Dh,0FCh ; 000035D1 mov edi, dword ptr [ebp - 4]
    DB 08Bh,04Dh,00Ch ; 000035D4 mov ecx, dword ptr [ebp + 0xc]
    DB 0C1h,0FFh,004h ; 000035D7 sar edi, 4
    DB 04Fh ; 000035DA dec edi
    DB 083h,0FFh,03Fh ; 000035DB cmp edi, 0x3f
    DB 08Dh,04Ch,031h,0FCh ; 000035DE lea ecx, [ecx + esi - 4]
    DB 076h,003h ; 000035E2 jbe 0x35e7
    DB 06Ah,03Fh ; 000035E4 push 0x3f
    DB 05Fh ; 000035E6 pop edi
    DB 08Bh,05Dh,0F4h ; 000035E7 mov ebx, dword ptr [ebp - 0xc]
    DB 08Dh,01Ch,0FBh ; 000035EA lea ebx, [ebx + edi*8]
    DB 089h,05Dh,010h ; 000035ED mov dword ptr [ebp + 0x10], ebx
    DB 08Bh,05Bh,004h ; 000035F0 mov ebx, dword ptr [ebx + 4]
    DB 089h,059h,004h ; 000035F3 mov dword ptr [ecx + 4], ebx
    DB 08Bh,05Dh,010h ; 000035F6 mov ebx, dword ptr [ebp + 0x10]
    DB 089h,059h,008h ; 000035F9 mov dword ptr [ecx + 8], ebx
    DB 089h,04Bh,004h ; 000035FC mov dword ptr [ebx + 4], ecx
    DB 08Bh,059h,004h ; 000035FF mov ebx, dword ptr [ecx + 4]
    DB 089h,04Bh,008h ; 00003602 mov dword ptr [ebx + 8], ecx
    DB 08Bh,059h,004h ; 00003605 mov ebx, dword ptr [ecx + 4]
    DB 03Bh,059h,008h ; 00003608 cmp ebx, dword ptr [ecx + 8]
    DB 075h,057h ; 0000360B jne 0x3664
    DB 08Ah,04Ch,007h,004h ; 0000360D mov cl, byte ptr [edi + eax + 4]
    DB 088h,04Dh,013h ; 00003611 mov byte ptr [ebp + 0x13], cl
    DB 0FEh,0C1h ; 00003614 inc cl
    DB 083h,0FFh,020h ; 00003616 cmp edi, 0x20
    DB 088h,04Ch,007h,004h ; 00003619 mov byte ptr [edi + eax + 4], cl
    DB 073h,01Ch ; 0000361D jae 0x363b
    DB 080h,07Dh,013h,000h ; 0000361F cmp byte ptr [ebp + 0x13], 0
    DB 075h,00Eh ; 00003623 jne 0x3633
    DB 08Bh,0CFh ; 00003625 mov ecx, edi
    DB 0BBh,000h,000h,000h,080h ; 00003627 mov ebx, 0x80000000
    DB 0D3h,0EBh ; 0000362C shr ebx, cl
    DB 08Bh,04Dh,008h ; 0000362E mov ecx, dword ptr [ebp + 8]
    DB 009h,019h ; 00003631 or dword ptr [ecx], ebx
    DB 08Dh,044h,090h,044h ; 00003633 lea eax, [eax + edx*4 + 0x44]
    DB 08Bh,0CFh ; 00003637 mov ecx, edi
    DB 0EBh,020h ; 00003639 jmp 0x365b
    DB 080h,07Dh,013h,000h ; 0000363B cmp byte ptr [ebp + 0x13], 0
    DB 075h,010h ; 0000363F jne 0x3651
    DB 08Dh,04Fh,0E0h ; 00003641 lea ecx, [edi - 0x20]
    DB 0BBh,000h,000h,000h,080h ; 00003644 mov ebx, 0x80000000
    DB 0D3h,0EBh ; 00003649 shr ebx, cl
    DB 08Bh,04Dh,008h ; 0000364B mov ecx, dword ptr [ebp + 8]
    DB 009h,059h,004h ; 0000364E or dword ptr [ecx + 4], ebx
    DB 08Dh,084h,090h,0C4h,000h,000h,000h ; 00003651 lea eax, [eax + edx*4 + 0xc4]
    DB 08Dh,04Fh,0E0h ; 00003658 lea ecx, [edi - 0x20]
    DB 0BAh,000h,000h,000h,080h ; 0000365B mov edx, 0x80000000
    DB 0D3h,0EAh ; 00003660 shr edx, cl
    DB 009h,010h ; 00003662 or dword ptr [eax], edx
    DB 08Bh,055h,00Ch ; 00003664 mov edx, dword ptr [ebp + 0xc]
    DB 08Bh,04Dh,0FCh ; 00003667 mov ecx, dword ptr [ebp - 4]
    DB 08Dh,044h,032h,0FCh ; 0000366A lea eax, [edx + esi - 4]
    DB 089h,008h ; 0000366E mov dword ptr [eax], ecx
    DB 089h,04Ch,001h,0FCh ; 00003670 mov dword ptr [ecx + eax - 4], ecx
    DB 0EBh,003h ; 00003674 jmp 0x3679
    DB 08Bh,055h,00Ch ; 00003676 mov edx, dword ptr [ebp + 0xc]
    DB 08Dh,046h,001h ; 00003679 lea eax, [esi + 1]
    DB 089h,042h,0FCh ; 0000367C mov dword ptr [edx - 4], eax
    DB 089h,044h,032h,0F8h ; 0000367F mov dword ptr [edx + esi - 8], eax
    DB 0E9h,03Ch,001h,000h,000h ; 00003683 jmp 0x37c4
    DB 033h,0C0h ; 00003688 xor eax, eax
    DB 0E9h,038h,001h,000h,000h ; 0000368A jmp 0x37c7
    DB 00Fh,08Dh,02Fh,001h,000h,000h ; 0000368F jge 0x37c4
    DB 08Bh,05Dh,00Ch ; 00003695 mov ebx, dword ptr [ebp + 0xc]
    DB 029h,075h,010h ; 00003698 sub dword ptr [ebp + 0x10], esi
    DB 08Dh,04Eh,001h ; 0000369B lea ecx, [esi + 1]
    DB 089h,04Bh,0FCh ; 0000369E mov dword ptr [ebx - 4], ecx
    DB 08Dh,05Ch,033h,0FCh ; 000036A1 lea ebx, [ebx + esi - 4]
    DB 08Bh,075h,010h ; 000036A5 mov esi, dword ptr [ebp + 0x10]
    DB 0C1h,0FEh,004h ; 000036A8 sar esi, 4
    DB 04Eh ; 000036AB dec esi
    DB 083h,0FEh,03Fh ; 000036AC cmp esi, 0x3f
    DB 089h,05Dh,00Ch ; 000036AF mov dword ptr [ebp + 0xc], ebx
    DB 089h,04Bh,0FCh ; 000036B2 mov dword ptr [ebx - 4], ecx
    DB 076h,003h ; 000036B5 jbe 0x36ba
    DB 06Ah,03Fh ; 000036B7 push 0x3f
    DB 05Eh ; 000036B9 pop esi
    DB 0F6h,045h,0FCh,001h ; 000036BA test byte ptr [ebp - 4], 1
    DB 00Fh,085h,080h,000h,000h,000h ; 000036BE jne 0x3744
    DB 08Bh,075h,0FCh ; 000036C4 mov esi, dword ptr [ebp - 4]
    DB 0C1h,0FEh,004h ; 000036C7 sar esi, 4
    DB 04Eh ; 000036CA dec esi
    DB 083h,0FEh,03Fh ; 000036CB cmp esi, 0x3f
    DB 076h,003h ; 000036CE jbe 0x36d3
    DB 06Ah,03Fh ; 000036D0 push 0x3f
    DB 05Eh ; 000036D2 pop esi
    DB 08Bh,04Fh,004h ; 000036D3 mov ecx, dword ptr [edi + 4]
    DB 03Bh,04Fh,008h ; 000036D6 cmp ecx, dword ptr [edi + 8]
    DB 075h,042h ; 000036D9 jne 0x371d
    DB 083h,0FEh,020h ; 000036DB cmp esi, 0x20
    DB 0BBh,000h,000h,000h,080h ; 000036DE mov ebx, 0x80000000
    DB 073h,019h ; 000036E3 jae 0x36fe
    DB 08Bh,0CEh ; 000036E5 mov ecx, esi
    DB 0D3h,0EBh ; 000036E7 shr ebx, cl
    DB 08Dh,074h,006h,004h ; 000036E9 lea esi, [esi + eax + 4]
    DB 0F7h,0D3h ; 000036ED not ebx
    DB 021h,05Ch,090h,044h ; 000036EF and dword ptr [eax + edx*4 + 0x44], ebx
    DB 0FEh,00Eh ; 000036F3 dec byte ptr [esi]
    DB 075h,023h ; 000036F5 jne 0x371a
    DB 08Bh,04Dh,008h ; 000036F7 mov ecx, dword ptr [ebp + 8]
    DB 021h,019h ; 000036FA and dword ptr [ecx], ebx
    DB 0EBh,01Ch ; 000036FC jmp 0x371a
    DB 08Dh,04Eh,0E0h ; 000036FE lea ecx, [esi - 0x20]
    DB 0D3h,0EBh ; 00003701 shr ebx, cl
    DB 08Dh,04Ch,006h,004h ; 00003703 lea ecx, [esi + eax + 4]
    DB 0F7h,0D3h ; 00003707 not ebx
    DB 021h,09Ch,090h,0C4h,000h,000h,000h ; 00003709 and dword ptr [eax + edx*4 + 0xc4], ebx
    DB 0FEh,009h ; 00003710 dec byte ptr [ecx]
    DB 075h,006h ; 00003712 jne 0x371a
    DB 08Bh,04Dh,008h ; 00003714 mov ecx, dword ptr [ebp + 8]
    DB 021h,059h,004h ; 00003717 and dword ptr [ecx + 4], ebx
    DB 08Bh,05Dh,00Ch ; 0000371A mov ebx, dword ptr [ebp + 0xc]
    DB 08Bh,04Fh,008h ; 0000371D mov ecx, dword ptr [edi + 8]
    DB 08Bh,077h,004h ; 00003720 mov esi, dword ptr [edi + 4]
    DB 089h,071h,004h ; 00003723 mov dword ptr [ecx + 4], esi
    DB 08Bh,077h,008h ; 00003726 mov esi, dword ptr [edi + 8]
    DB 08Bh,04Fh,004h ; 00003729 mov ecx, dword ptr [edi + 4]
    DB 089h,071h,008h ; 0000372C mov dword ptr [ecx + 8], esi
    DB 08Bh,075h,010h ; 0000372F mov esi, dword ptr [ebp + 0x10]
    DB 003h,075h,0FCh ; 00003732 add esi, dword ptr [ebp - 4]
    DB 089h,075h,010h ; 00003735 mov dword ptr [ebp + 0x10], esi
    DB 0C1h,0FEh,004h ; 00003738 sar esi, 4
    DB 04Eh ; 0000373B dec esi
    DB 083h,0FEh,03Fh ; 0000373C cmp esi, 0x3f
    DB 076h,003h ; 0000373F jbe 0x3744
    DB 06Ah,03Fh ; 00003741 push 0x3f
    DB 05Eh ; 00003743 pop esi
    DB 08Bh,04Dh,0F4h ; 00003744 mov ecx, dword ptr [ebp - 0xc]
    DB 08Dh,00Ch,0F1h ; 00003747 lea ecx, [ecx + esi*8]
    DB 08Bh,079h,004h ; 0000374A mov edi, dword ptr [ecx + 4]
    DB 089h,04Bh,008h ; 0000374D mov dword ptr [ebx + 8], ecx
    DB 089h,07Bh,004h ; 00003750 mov dword ptr [ebx + 4], edi
    DB 089h,059h,004h ; 00003753 mov dword ptr [ecx + 4], ebx
    DB 08Bh,04Bh,004h ; 00003756 mov ecx, dword ptr [ebx + 4]
    DB 089h,059h,008h ; 00003759 mov dword ptr [ecx + 8], ebx
    DB 08Bh,04Bh,004h ; 0000375C mov ecx, dword ptr [ebx + 4]
    DB 03Bh,04Bh,008h ; 0000375F cmp ecx, dword ptr [ebx + 8]
    DB 075h,057h ; 00003762 jne 0x37bb
    DB 08Ah,04Ch,006h,004h ; 00003764 mov cl, byte ptr [esi + eax + 4]
    DB 088h,04Dh,00Fh ; 00003768 mov byte ptr [ebp + 0xf], cl
    DB 0FEh,0C1h ; 0000376B inc cl
    DB 083h,0FEh,020h ; 0000376D cmp esi, 0x20
    DB 088h,04Ch,006h,004h ; 00003770 mov byte ptr [esi + eax + 4], cl
    DB 073h,01Ch ; 00003774 jae 0x3792
    DB 080h,07Dh,00Fh,000h ; 00003776 cmp byte ptr [ebp + 0xf], 0
    DB 075h,00Eh ; 0000377A jne 0x378a
    DB 08Bh,0CEh ; 0000377C mov ecx, esi
    DB 0BFh,000h,000h,000h,080h ; 0000377E mov edi, 0x80000000
    DB 0D3h,0EFh ; 00003783 shr edi, cl
    DB 08Bh,04Dh,008h ; 00003785 mov ecx, dword ptr [ebp + 8]
    DB 009h,039h ; 00003788 or dword ptr [ecx], edi
    DB 08Dh,044h,090h,044h ; 0000378A lea eax, [eax + edx*4 + 0x44]
    DB 08Bh,0CEh ; 0000378E mov ecx, esi
    DB 0EBh,020h ; 00003790 jmp 0x37b2
    DB 080h,07Dh,00Fh,000h ; 00003792 cmp byte ptr [ebp + 0xf], 0
    DB 075h,010h ; 00003796 jne 0x37a8
    DB 08Dh,04Eh,0E0h ; 00003798 lea ecx, [esi - 0x20]
    DB 0BFh,000h,000h,000h,080h ; 0000379B mov edi, 0x80000000
    DB 0D3h,0EFh ; 000037A0 shr edi, cl
    DB 08Bh,04Dh,008h ; 000037A2 mov ecx, dword ptr [ebp + 8]
    DB 009h,079h,004h ; 000037A5 or dword ptr [ecx + 4], edi
    DB 08Dh,084h,090h,0C4h,000h,000h,000h ; 000037A8 lea eax, [eax + edx*4 + 0xc4]
    DB 08Dh,04Eh,0E0h ; 000037AF lea ecx, [esi - 0x20]
    DB 0BAh,000h,000h,000h,080h ; 000037B2 mov edx, 0x80000000
    DB 0D3h,0EAh ; 000037B7 shr edx, cl
    DB 009h,010h ; 000037B9 or dword ptr [eax], edx
    DB 08Bh,045h,010h ; 000037BB mov eax, dword ptr [ebp + 0x10]
    DB 089h,003h ; 000037BE mov dword ptr [ebx], eax
    DB 089h,044h,018h,0FCh ; 000037C0 mov dword ptr [eax + ebx - 4], eax
    DB 033h,0C0h ; 000037C4 xor eax, eax
    DB 040h ; 000037C6 inc eax
    DB 05Fh ; 000037C7 pop edi
    DB 05Eh ; 000037C8 pop esi
    DB 05Bh ; 000037C9 pop ebx
    DB 0C9h ; 000037CA leave
    DB 0C3h ; 000037CB ret
    DB 055h ; 000037CC push ebp
    DB 08Bh,0ECh ; 000037CD mov ebp, esp
    DB 083h,0ECh,014h ; 000037CF sub esp, 0x14
    DB 08Bh,04Dh,008h ; 000037D2 mov ecx, dword ptr [ebp + 8]
    DB 0A1h,0B4h,08Dh,000h,010h ; 000037D5 mov eax, dword ptr [0x10008db4]
    DB 08Bh,015h,0B8h,08Dh,000h,010h ; 000037DA mov edx, dword ptr [0x10008db8]
    DB 083h,0C1h,017h ; 000037E0 add ecx, 0x17
    DB 083h,0E1h,0F0h ; 000037E3 and ecx, 0xfffffff0
    DB 053h ; 000037E6 push ebx
    DB 089h,04Dh,0F0h ; 000037E7 mov dword ptr [ebp - 0x10], ecx
    DB 0C1h,0F9h,004h ; 000037EA sar ecx, 4
    DB 056h ; 000037ED push esi
    DB 08Dh,004h,080h ; 000037EE lea eax, [eax + eax*4]
    DB 057h ; 000037F1 push edi
    DB 049h ; 000037F2 dec ecx
    DB 083h,0F9h,020h ; 000037F3 cmp ecx, 0x20
    DB 08Dh,03Ch,082h ; 000037F6 lea edi, [edx + eax*4]
    DB 089h,07Dh,0FCh ; 000037F9 mov dword ptr [ebp - 4], edi
    DB 07Dh,00Bh ; 000037FC jge 0x3809
    DB 083h,0CEh,0FFh ; 000037FE or esi, 0xffffffff
    DB 0D3h,0EEh ; 00003801 shr esi, cl
    DB 083h,04Dh,0F8h,0FFh ; 00003803 or dword ptr [ebp - 8], 0xffffffff
    DB 0EBh,00Dh ; 00003807 jmp 0x3816
    DB 083h,0C1h,0E0h ; 00003809 add ecx, -0x20
    DB 083h,0C8h,0FFh ; 0000380C or eax, 0xffffffff
    DB 033h,0F6h ; 0000380F xor esi, esi
    DB 0D3h,0E8h ; 00003811 shr eax, cl
    DB 089h,045h,0F8h ; 00003813 mov dword ptr [ebp - 8], eax
    DB 0A1h,0C0h,08Dh,000h,010h ; 00003816 mov eax, dword ptr [0x10008dc0]
    DB 08Bh,0D8h ; 0000381B mov ebx, eax
    DB 089h,075h,0F4h ; 0000381D mov dword ptr [ebp - 0xc], esi
    DB 03Bh,0DFh ; 00003820 cmp ebx, edi
    DB 0EBh,014h ; 00003822 jmp 0x3838
    DB 08Bh,04Bh,004h ; 00003824 mov ecx, dword ptr [ebx + 4]
    DB 08Bh,03Bh ; 00003827 mov edi, dword ptr [ebx]
    DB 023h,04Dh,0F8h ; 00003829 and ecx, dword ptr [ebp - 8]
    DB 023h,0FEh ; 0000382C and edi, esi
    DB 00Bh,0CFh ; 0000382E or ecx, edi
    DB 075h,00Bh ; 00003830 jne 0x383d
    DB 083h,0C3h,014h ; 00003832 add ebx, 0x14
    DB 03Bh,05Dh,0FCh ; 00003835 cmp ebx, dword ptr [ebp - 4]
    DB 089h,05Dh,008h ; 00003838 mov dword ptr [ebp + 8], ebx
    DB 072h,0E7h ; 0000383B jb 0x3824
    DB 03Bh,05Dh,0FCh ; 0000383D cmp ebx, dword ptr [ebp - 4]
    DB 075h,024h ; 00003840 jne 0x3866
    DB 08Bh,0DAh ; 00003842 mov ebx, edx
    DB 0EBh,011h ; 00003844 jmp 0x3857
    DB 08Bh,04Bh,004h ; 00003846 mov ecx, dword ptr [ebx + 4]
    DB 08Bh,03Bh ; 00003849 mov edi, dword ptr [ebx]
    DB 023h,04Dh,0F8h ; 0000384B and ecx, dword ptr [ebp - 8]
    DB 023h,0FEh ; 0000384E and edi, esi
    DB 00Bh,0CFh ; 00003850 or ecx, edi
    DB 075h,00Ah ; 00003852 jne 0x385e
    DB 083h,0C3h,014h ; 00003854 add ebx, 0x14
    DB 03Bh,0D8h ; 00003857 cmp ebx, eax
    DB 089h,05Dh,008h ; 00003859 mov dword ptr [ebp + 8], ebx
    DB 072h,0E8h ; 0000385C jb 0x3846
    DB 03Bh,0D8h ; 0000385E cmp ebx, eax
    DB 00Fh,084h,094h,000h,000h,000h ; 00003860 je 0x38fa
    DB 089h,01Dh,0C0h,08Dh,000h,010h ; 00003866 mov dword ptr [0x10008dc0], ebx
    DB 08Bh,043h,010h ; 0000386C mov eax, dword ptr [ebx + 0x10]
    DB 08Bh,010h ; 0000386F mov edx, dword ptr [eax]
    DB 083h,0FAh,0FFh ; 00003871 cmp edx, -1
    DB 089h,055h,0FCh ; 00003874 mov dword ptr [ebp - 4], edx
    DB 074h,014h ; 00003877 je 0x388d
    DB 08Bh,08Ch,090h,0C4h,000h,000h,000h ; 00003879 mov ecx, dword ptr [eax + edx*4 + 0xc4]
    DB 08Bh,07Ch,090h,044h ; 00003880 mov edi, dword ptr [eax + edx*4 + 0x44]
    DB 023h,04Dh,0F8h ; 00003884 and ecx, dword ptr [ebp - 8]
    DB 023h,0FEh ; 00003887 and edi, esi
    DB 00Bh,0CFh ; 00003889 or ecx, edi
    DB 075h,036h ; 0000388B jne 0x38c3
    DB 08Bh,090h,0C4h,000h,000h,000h ; 0000388D mov edx, dword ptr [eax + 0xc4]
    DB 023h,055h,0F8h ; 00003893 and edx, dword ptr [ebp - 8]
    DB 083h,065h,0FCh,000h ; 00003896 and dword ptr [ebp - 4], 0
    DB 08Dh,048h,044h ; 0000389A lea ecx, [eax + 0x44]
    DB 08Bh,031h ; 0000389D mov esi, dword ptr [ecx]
    DB 023h,075h,0F4h ; 0000389F and esi, dword ptr [ebp - 0xc]
    DB 00Bh,0D6h ; 000038A2 or edx, esi
    DB 08Bh,075h,0F4h ; 000038A4 mov esi, dword ptr [ebp - 0xc]
    DB 075h,017h ; 000038A7 jne 0x38c0
    DB 08Bh,091h,084h,000h,000h,000h ; 000038A9 mov edx, dword ptr [ecx + 0x84]
    DB 023h,055h,0F8h ; 000038AF and edx, dword ptr [ebp - 8]
    DB 0FFh,045h,0FCh ; 000038B2 inc dword ptr [ebp - 4]
    DB 083h,0C1h,004h ; 000038B5 add ecx, 4
    DB 08Bh,039h ; 000038B8 mov edi, dword ptr [ecx]
    DB 023h,0FEh ; 000038BA and edi, esi
    DB 00Bh,0D7h ; 000038BC or edx, edi
    DB 074h,0E9h ; 000038BE je 0x38a9
    DB 08Bh,055h,0FCh ; 000038C0 mov edx, dword ptr [ebp - 4]
    DB 08Bh,0CAh ; 000038C3 mov ecx, edx
    DB 069h,0C9h,004h,002h,000h,000h ; 000038C5 imul ecx, ecx, 0x204
    DB 08Dh,08Ch,001h,044h,001h,000h,000h ; 000038CB lea ecx, [ecx + eax + 0x144]
    DB 089h,04Dh,0F4h ; 000038D2 mov dword ptr [ebp - 0xc], ecx
    DB 08Bh,04Ch,090h,044h ; 000038D5 mov ecx, dword ptr [eax + edx*4 + 0x44]
    DB 033h,0FFh ; 000038D9 xor edi, edi
    DB 023h,0CEh ; 000038DB and ecx, esi
    DB 075h,06Dh ; 000038DD jne 0x394c
    DB 08Bh,08Ch,090h,0C4h,000h,000h,000h ; 000038DF mov ecx, dword ptr [eax + edx*4 + 0xc4]
    DB 023h,04Dh,0F8h ; 000038E6 and ecx, dword ptr [ebp - 8]
    DB 06Ah,020h ; 000038E9 push 0x20
    DB 05Fh ; 000038EB pop edi
    DB 0EBh,05Eh ; 000038EC jmp 0x394c
    DB 083h,07Bh,008h,000h ; 000038EE cmp dword ptr [ebx + 8], 0
    DB 075h,00Bh ; 000038F2 jne 0x38ff
    DB 083h,0C3h,014h ; 000038F4 add ebx, 0x14
    DB 089h,05Dh,008h ; 000038F7 mov dword ptr [ebp + 8], ebx
    DB 03Bh,05Dh,0FCh ; 000038FA cmp ebx, dword ptr [ebp - 4]
    DB 072h,0EFh ; 000038FD jb 0x38ee
    DB 03Bh,05Dh,0FCh ; 000038FF cmp ebx, dword ptr [ebp - 4]
    DB 075h,026h ; 00003902 jne 0x392a
    DB 08Bh,0DAh ; 00003904 mov ebx, edx
    DB 0EBh,009h ; 00003906 jmp 0x3911
    DB 083h,07Bh,008h,000h ; 00003908 cmp dword ptr [ebx + 8], 0
    DB 075h,00Ah ; 0000390C jne 0x3918
    DB 083h,0C3h,014h ; 0000390E add ebx, 0x14
    DB 03Bh,0D8h ; 00003911 cmp ebx, eax
    DB 089h,05Dh,008h ; 00003913 mov dword ptr [ebp + 8], ebx
    DB 072h,0F0h ; 00003916 jb 0x3908
    DB 03Bh,0D8h ; 00003918 cmp ebx, eax
    DB 075h,00Eh ; 0000391A jne 0x392a
    DB 0E8h,00Fh,0FAh,0FFh,0FFh ; 0000391C call 0x3330
    DB 08Bh,0D8h ; 00003921 mov ebx, eax
    DB 085h,0DBh ; 00003923 test ebx, ebx
    DB 089h,05Dh,008h ; 00003925 mov dword ptr [ebp + 8], ebx
    DB 074h,018h ; 00003928 je 0x3942
    DB 053h ; 0000392A push ebx
    DB 0E8h,0B7h,0FAh,0FFh,0FFh ; 0000392B call 0x33e7
    DB 059h ; 00003930 pop ecx
    DB 08Bh,04Bh,010h ; 00003931 mov ecx, dword ptr [ebx + 0x10]
    DB 089h,001h ; 00003934 mov dword ptr [ecx], eax
    DB 08Bh,043h,010h ; 00003936 mov eax, dword ptr [ebx + 0x10]
    DB 083h,038h,0FFh ; 00003939 cmp dword ptr [eax], -1
    DB 00Fh,085h,024h,0FFh,0FFh,0FFh ; 0000393C jne 0x3866
    DB 033h,0C0h ; 00003942 xor eax, eax
    DB 0E9h,07Ah,001h,000h,000h ; 00003944 jmp 0x3ac3
    DB 0D1h,0E1h ; 00003949 shl ecx, 1
    DB 047h ; 0000394B inc edi
    DB 085h,0C9h ; 0000394C test ecx, ecx
    DB 07Dh,0F9h ; 0000394E jge 0x3949
    DB 08Bh,04Dh,0F4h ; 00003950 mov ecx, dword ptr [ebp - 0xc]
    DB 08Bh,054h,0F9h,004h ; 00003953 mov edx, dword ptr [ecx + edi*8 + 4]
    DB 08Bh,00Ah ; 00003957 mov ecx, dword ptr [edx]
    DB 02Bh,04Dh,0F0h ; 00003959 sub ecx, dword ptr [ebp - 0x10]
    DB 08Bh,0F1h ; 0000395C mov esi, ecx
    DB 0C1h,0FEh,004h ; 0000395E sar esi, 4
    DB 04Eh ; 00003961 dec esi
    DB 083h,0FEh,03Fh ; 00003962 cmp esi, 0x3f
    DB 089h,04Dh,0F8h ; 00003965 mov dword ptr [ebp - 8], ecx
    DB 07Eh,003h ; 00003968 jle 0x396d
    DB 06Ah,03Fh ; 0000396A push 0x3f
    DB 05Eh ; 0000396C pop esi
    DB 03Bh,0F7h ; 0000396D cmp esi, edi
    DB 00Fh,084h,001h,001h,000h,000h ; 0000396F je 0x3a76
    DB 08Bh,04Ah,004h ; 00003975 mov ecx, dword ptr [edx + 4]
    DB 03Bh,04Ah,008h ; 00003978 cmp ecx, dword ptr [edx + 8]
    DB 075h,05Ch ; 0000397B jne 0x39d9
    DB 083h,0FFh,020h ; 0000397D cmp edi, 0x20
    DB 0BBh,000h,000h,000h,080h ; 00003980 mov ebx, 0x80000000
    DB 07Dh,026h ; 00003985 jge 0x39ad
    DB 08Bh,0CFh ; 00003987 mov ecx, edi
    DB 0D3h,0EBh ; 00003989 shr ebx, cl
    DB 08Bh,04Dh,0FCh ; 0000398B mov ecx, dword ptr [ebp - 4]
    DB 08Dh,07Ch,038h,004h ; 0000398E lea edi, [eax + edi + 4]
    DB 0F7h,0D3h ; 00003992 not ebx
    DB 089h,05Dh,0ECh ; 00003994 mov dword ptr [ebp - 0x14], ebx
    DB 023h,05Ch,088h,044h ; 00003997 and ebx, dword ptr [eax + ecx*4 + 0x44]
    DB 089h,05Ch,088h,044h ; 0000399B mov dword ptr [eax + ecx*4 + 0x44], ebx
    DB 0FEh,00Fh ; 0000399F dec byte ptr [edi]
    DB 075h,033h ; 000039A1 jne 0x39d6
    DB 08Bh,04Dh,0ECh ; 000039A3 mov ecx, dword ptr [ebp - 0x14]
    DB 08Bh,05Dh,008h ; 000039A6 mov ebx, dword ptr [ebp + 8]
    DB 021h,00Bh ; 000039A9 and dword ptr [ebx], ecx
    DB 0EBh,02Ch ; 000039AB jmp 0x39d9
    DB 08Dh,04Fh,0E0h ; 000039AD lea ecx, [edi - 0x20]
    DB 0D3h,0EBh ; 000039B0 shr ebx, cl
    DB 08Bh,04Dh,0FCh ; 000039B2 mov ecx, dword ptr [ebp - 4]
    DB 08Dh,08Ch,088h,0C4h,000h,000h,000h ; 000039B5 lea ecx, [eax + ecx*4 + 0xc4]
    DB 08Dh,07Ch,038h,004h ; 000039BC lea edi, [eax + edi + 4]
    DB 0F7h,0D3h ; 000039C0 not ebx
    DB 021h,019h ; 000039C2 and dword ptr [ecx], ebx
    DB 0FEh,00Fh ; 000039C4 dec byte ptr [edi]
    DB 089h,05Dh,0ECh ; 000039C6 mov dword ptr [ebp - 0x14], ebx
    DB 075h,00Bh ; 000039C9 jne 0x39d6
    DB 08Bh,05Dh,008h ; 000039CB mov ebx, dword ptr [ebp + 8]
    DB 08Bh,04Dh,0ECh ; 000039CE mov ecx, dword ptr [ebp - 0x14]
    DB 021h,04Bh,004h ; 000039D1 and dword ptr [ebx + 4], ecx
    DB 0EBh,003h ; 000039D4 jmp 0x39d9
    DB 08Bh,05Dh,008h ; 000039D6 mov ebx, dword ptr [ebp + 8]
    DB 083h,07Dh,0F8h,000h ; 000039D9 cmp dword ptr [ebp - 8], 0
    DB 08Bh,04Ah,008h ; 000039DD mov ecx, dword ptr [edx + 8]
    DB 08Bh,07Ah,004h ; 000039E0 mov edi, dword ptr [edx + 4]
    DB 089h,079h,004h ; 000039E3 mov dword ptr [ecx + 4], edi
    DB 08Bh,04Ah,004h ; 000039E6 mov ecx, dword ptr [edx + 4]
    DB 08Bh,07Ah,008h ; 000039E9 mov edi, dword ptr [edx + 8]
    DB 089h,079h,008h ; 000039EC mov dword ptr [ecx + 8], edi
    DB 00Fh,084h,08Dh,000h,000h,000h ; 000039EF je 0x3a82
    DB 08Bh,04Dh,0F4h ; 000039F5 mov ecx, dword ptr [ebp - 0xc]
    DB 08Dh,00Ch,0F1h ; 000039F8 lea ecx, [ecx + esi*8]
    DB 08Bh,079h,004h ; 000039FB mov edi, dword ptr [ecx + 4]
    DB 089h,04Ah,008h ; 000039FE mov dword ptr [edx + 8], ecx
    DB 089h,07Ah,004h ; 00003A01 mov dword ptr [edx + 4], edi
    DB 089h,051h,004h ; 00003A04 mov dword ptr [ecx + 4], edx
    DB 08Bh,04Ah,004h ; 00003A07 mov ecx, dword ptr [edx + 4]
    DB 089h,051h,008h ; 00003A0A mov dword ptr [ecx + 8], edx
    DB 08Bh,04Ah,004h ; 00003A0D mov ecx, dword ptr [edx + 4]
    DB 03Bh,04Ah,008h ; 00003A10 cmp ecx, dword ptr [edx + 8]
    DB 075h,05Eh ; 00003A13 jne 0x3a73
    DB 08Ah,04Ch,006h,004h ; 00003A15 mov cl, byte ptr [esi + eax + 4]
    DB 088h,04Dh,00Bh ; 00003A19 mov byte ptr [ebp + 0xb], cl
    DB 0FEh,0C1h ; 00003A1C inc cl
    DB 083h,0FEh,020h ; 00003A1E cmp esi, 0x20
    DB 088h,04Ch,006h,004h ; 00003A21 mov byte ptr [esi + eax + 4], cl
    DB 07Dh,023h ; 00003A25 jge 0x3a4a
    DB 080h,07Dh,00Bh,000h ; 00003A27 cmp byte ptr [ebp + 0xb], 0
    DB 075h,00Bh ; 00003A2B jne 0x3a38
    DB 0BFh,000h,000h,000h,080h ; 00003A2D mov edi, 0x80000000
    DB 08Bh,0CEh ; 00003A32 mov ecx, esi
    DB 0D3h,0EFh ; 00003A34 shr edi, cl
    DB 009h,03Bh ; 00003A36 or dword ptr [ebx], edi
    DB 08Bh,0CEh ; 00003A38 mov ecx, esi
    DB 0BFh,000h,000h,000h,080h ; 00003A3A mov edi, 0x80000000
    DB 0D3h,0EFh ; 00003A3F shr edi, cl
    DB 08Bh,04Dh,0FCh ; 00003A41 mov ecx, dword ptr [ebp - 4]
    DB 009h,07Ch,088h,044h ; 00003A44 or dword ptr [eax + ecx*4 + 0x44], edi
    DB 0EBh,029h ; 00003A48 jmp 0x3a73
    DB 080h,07Dh,00Bh,000h ; 00003A4A cmp byte ptr [ebp + 0xb], 0
    DB 075h,00Dh ; 00003A4E jne 0x3a5d
    DB 08Dh,04Eh,0E0h ; 00003A50 lea ecx, [esi - 0x20]
    DB 0BFh,000h,000h,000h,080h ; 00003A53 mov edi, 0x80000000
    DB 0D3h,0EFh ; 00003A58 shr edi, cl
    DB 009h,07Bh,004h ; 00003A5A or dword ptr [ebx + 4], edi
    DB 08Bh,04Dh,0FCh ; 00003A5D mov ecx, dword ptr [ebp - 4]
    DB 08Dh,0BCh,088h,0C4h,000h,000h,000h ; 00003A60 lea edi, [eax + ecx*4 + 0xc4]
    DB 08Dh,04Eh,0E0h ; 00003A67 lea ecx, [esi - 0x20]
    DB 0BEh,000h,000h,000h,080h ; 00003A6A mov esi, 0x80000000
    DB 0D3h,0EEh ; 00003A6F shr esi, cl
    DB 009h,037h ; 00003A71 or dword ptr [edi], esi
    DB 08Bh,04Dh,0F8h ; 00003A73 mov ecx, dword ptr [ebp - 8]
    DB 085h,0C9h ; 00003A76 test ecx, ecx
    DB 074h,00Bh ; 00003A78 je 0x3a85
    DB 089h,00Ah ; 00003A7A mov dword ptr [edx], ecx
    DB 089h,04Ch,011h,0FCh ; 00003A7C mov dword ptr [ecx + edx - 4], ecx
    DB 0EBh,003h ; 00003A80 jmp 0x3a85
    DB 08Bh,04Dh,0F8h ; 00003A82 mov ecx, dword ptr [ebp - 8]
    DB 08Bh,075h,0F0h ; 00003A85 mov esi, dword ptr [ebp - 0x10]
    DB 003h,0D1h ; 00003A88 add edx, ecx
    DB 08Dh,04Eh,001h ; 00003A8A lea ecx, [esi + 1]
    DB 089h,00Ah ; 00003A8D mov dword ptr [edx], ecx
    DB 089h,04Ch,032h,0FCh ; 00003A8F mov dword ptr [edx + esi - 4], ecx
    DB 08Bh,075h,0F4h ; 00003A93 mov esi, dword ptr [ebp - 0xc]
    DB 08Bh,00Eh ; 00003A96 mov ecx, dword ptr [esi]
    DB 085h,0C9h ; 00003A98 test ecx, ecx
    DB 08Dh,079h,001h ; 00003A9A lea edi, [ecx + 1]
    DB 089h,03Eh ; 00003A9D mov dword ptr [esi], edi
    DB 075h,01Ah ; 00003A9F jne 0x3abb
    DB 03Bh,01Dh,0B0h,08Dh,000h,010h ; 00003AA1 cmp ebx, dword ptr [0x10008db0]
    DB 075h,012h ; 00003AA7 jne 0x3abb
    DB 08Bh,04Dh,0FCh ; 00003AA9 mov ecx, dword ptr [ebp - 4]
    DB 03Bh,00Dh,0C8h,08Dh,000h,010h ; 00003AAC cmp ecx, dword ptr [0x10008dc8]
    DB 075h,007h ; 00003AB2 jne 0x3abb
    DB 083h,025h,0B0h,08Dh,000h,010h,000h ; 00003AB4 and dword ptr [0x10008db0], 0
    DB 08Bh,04Dh,0FCh ; 00003ABB mov ecx, dword ptr [ebp - 4]
    DB 089h,008h ; 00003ABE mov dword ptr [eax], ecx
    DB 08Dh,042h,004h ; 00003AC0 lea eax, [edx + 4]
    DB 05Fh ; 00003AC3 pop edi
    DB 05Eh ; 00003AC4 pop esi
    DB 05Bh ; 00003AC5 pop ebx
    DB 0C9h ; 00003AC6 leave
    DB 0C3h ; 00003AC7 ret
    DB 0A1h,0E8h,08Bh,000h,010h ; 00003AC8 mov eax, dword ptr [0x10008be8]
    DB 085h,0C0h ; 00003ACD test eax, eax
    DB 074h,00Fh ; 00003ACF je 0x3ae0
    DB 0FFh,074h,024h,004h ; 00003AD1 push dword ptr [esp + 4]
    DB 0FFh,0D0h ; 00003AD5 call eax
    DB 085h,0C0h ; 00003AD7 test eax, eax
    DB 059h ; 00003AD9 pop ecx
    DB 074h,004h ; 00003ADA je 0x3ae0
    DB 033h,0C0h ; 00003ADC xor eax, eax
    DB 040h ; 00003ADE inc eax
    DB 0C3h ; 00003ADF ret
    DB 033h,0C0h ; 00003AE0 xor eax, eax
    DB 0C3h ; 00003AE2 ret
    DB 0CCh ; 00003AE3 int3
    DB 0CCh ; 00003AE4 int3
    DB 0CCh ; 00003AE5 int3
    DB 0CCh ; 00003AE6 int3
    DB 0CCh ; 00003AE7 int3
    DB 0CCh ; 00003AE8 int3
    DB 0CCh ; 00003AE9 int3
    DB 0CCh ; 00003AEA int3
    DB 0CCh ; 00003AEB int3
    DB 0CCh ; 00003AEC int3
    DB 0CCh ; 00003AED int3
    DB 0CCh ; 00003AEE int3
    DB 0CCh ; 00003AEF int3
    DB 08Bh,054h,024h,00Ch ; 00003AF0 mov edx, dword ptr [esp + 0xc]
    DB 08Bh,04Ch,024h,004h ; 00003AF4 mov ecx, dword ptr [esp + 4]
    DB 085h,0D2h ; 00003AF8 test edx, edx
    DB 074h,04Fh ; 00003AFA je 0x3b4b
    DB 033h,0C0h ; 00003AFC xor eax, eax
    DB 08Ah,044h,024h,008h ; 00003AFE mov al, byte ptr [esp + 8]
    DB 057h ; 00003B02 push edi
    DB 08Bh,0F9h ; 00003B03 mov edi, ecx
    DB 083h,0FAh,004h ; 00003B05 cmp edx, 4
    DB 072h,031h ; 00003B08 jb 0x3b3b
    DB 0F7h,0D9h ; 00003B0A neg ecx
    DB 083h,0E1h,003h ; 00003B0C and ecx, 3
    DB 074h,00Ch ; 00003B0F je 0x3b1d
    DB 02Bh,0D1h ; 00003B11 sub edx, ecx
    DB 088h,007h ; 00003B13 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 00003B15 add edi, 1
    DB 083h,0E9h,001h ; 00003B18 sub ecx, 1
    DB 075h,0F6h ; 00003B1B jne 0x3b13
    DB 08Bh,0C8h ; 00003B1D mov ecx, eax
    DB 0C1h,0E0h,008h ; 00003B1F shl eax, 8
    DB 003h,0C1h ; 00003B22 add eax, ecx
    DB 08Bh,0C8h ; 00003B24 mov ecx, eax
    DB 0C1h,0E0h,010h ; 00003B26 shl eax, 0x10
    DB 003h,0C1h ; 00003B29 add eax, ecx
    DB 08Bh,0CAh ; 00003B2B mov ecx, edx
    DB 083h,0E2h,003h ; 00003B2D and edx, 3
    DB 0C1h,0E9h,002h ; 00003B30 shr ecx, 2
    DB 074h,006h ; 00003B33 je 0x3b3b
    DB 0F3h,0ABh ; 00003B35 rep stosd dword ptr es:[edi], eax
    DB 085h,0D2h ; 00003B37 test edx, edx
    DB 074h,00Ah ; 00003B39 je 0x3b45
    DB 088h,007h ; 00003B3B mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 00003B3D add edi, 1
    DB 083h,0EAh,001h ; 00003B40 sub edx, 1
    DB 075h,0F6h ; 00003B43 jne 0x3b3b
    DB 08Bh,044h,024h,008h ; 00003B45 mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003B49 pop edi
    DB 0C3h ; 00003B4A ret
    DB 08Bh,044h,024h,004h ; 00003B4B mov eax, dword ptr [esp + 4]
    DB 0C3h ; 00003B4F ret
    DB 0FFh,074h,024h,004h ; 00003B50 push dword ptr [esp + 4]
    DB 0FFh,015h,0A8h,060h,000h,010h ; 00003B54 call dword ptr [0x100060a8]
    DB 033h,0C0h ; 00003B5A xor eax, eax
    DB 040h ; 00003B5C inc eax
    DB 0C2h,008h,000h ; 00003B5D ret 8
    DB 06Ah,010h ; 00003B60 push 0x10
    DB 068h,018h,068h,000h,010h ; 00003B62 push 0x10006818
    DB 0E8h,010h,0E8h,0FFh,0FFh ; 00003B67 call 0x237c
    DB 0A1h,0F0h,08Bh,000h,010h ; 00003B6C mov eax, dword ptr [0x10008bf0]
    DB 085h,0C0h ; 00003B71 test eax, eax
    DB 075h,037h ; 00003B73 jne 0x3bac
    DB 083h,03Dh,020h,089h,000h,010h,001h ; 00003B75 cmp dword ptr [0x10008920], 1
    DB 074h,024h ; 00003B7C je 0x3ba2
    DB 068h,0D4h,061h,000h,010h ; 00003B7E push 0x100061d4
    DB 0FFh,015h,024h,060h,000h,010h ; 00003B83 call dword ptr [0x10006024]
    DB 085h,0C0h ; 00003B89 test eax, eax
    DB 074h,015h ; 00003B8B je 0x3ba2
    DB 068h,0ECh,067h,000h,010h ; 00003B8D push 0x100067ec
    DB 050h ; 00003B92 push eax
    DB 0FFh,015h,020h,060h,000h,010h ; 00003B93 call dword ptr [0x10006020]
    DB 0A3h,0F0h,08Bh,000h,010h ; 00003B99 mov dword ptr [0x10008bf0], eax
    DB 085h,0C0h ; 00003B9E test eax, eax
    DB 075h,00Ah ; 00003BA0 jne 0x3bac
    DB 0B8h,050h,03Bh,000h,010h ; 00003BA2 mov eax, 0x10003b50
    DB 0A3h,0F0h,08Bh,000h,010h ; 00003BA7 mov dword ptr [0x10008bf0], eax
    DB 083h,065h,0FCh,000h ; 00003BAC and dword ptr [ebp - 4], 0
    DB 0FFh,075h,00Ch ; 00003BB0 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00003BB3 push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 00003BB6 call eax
    DB 089h,045h,0E0h ; 00003BB8 mov dword ptr [ebp - 0x20], eax
    DB 0EBh,024h ; 00003BBB jmp 0x3be1
    DB 08Bh,045h,0ECh ; 00003BBD mov eax, dword ptr [ebp - 0x14]
    DB 08Bh,000h ; 00003BC0 mov eax, dword ptr [eax]
    DB 08Bh,000h ; 00003BC2 mov eax, dword ptr [eax]
    DB 089h,045h,0E4h ; 00003BC4 mov dword ptr [ebp - 0x1c], eax
    DB 033h,0C0h ; 00003BC7 xor eax, eax
    DB 040h ; 00003BC9 inc eax
    DB 0C3h ; 00003BCA ret
    DB 08Bh,065h,0E8h ; 00003BCB mov esp, dword ptr [ebp - 0x18]
    DB 081h,07Dh,0E4h,017h,000h,000h,0C0h ; 00003BCE cmp dword ptr [ebp - 0x1c], 0xc0000017
    DB 075h,008h ; 00003BD5 jne 0x3bdf
    DB 06Ah,008h ; 00003BD7 push 8
    DB 0FFh,015h,034h,060h,000h,010h ; 00003BD9 call dword ptr [0x10006034]
    DB 033h,0C0h ; 00003BDF xor eax, eax
    DB 083h,04Dh,0FCh,0FFh ; 00003BE1 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,0CDh,0E7h,0FFh,0FFh ; 00003BE5 call 0x23b7
    DB 0C3h ; 00003BEA ret
    DB 06Ah,00Ch ; 00003BEB push 0xc
    DB 068h,028h,068h,000h,010h ; 00003BED push 0x10006828
    DB 0E8h,085h,0E7h,0FFh,0FFh ; 00003BF2 call 0x237c
    DB 08Bh,075h,008h ; 00003BF7 mov esi, dword ptr [ebp + 8]
    DB 083h,03Dh,004h,090h,000h,010h,003h ; 00003BFA cmp dword ptr [0x10009004], 3
    DB 075h,02Eh ; 00003C01 jne 0x3c31
    DB 03Bh,035h,0BCh,08Dh,000h,010h ; 00003C03 cmp esi, dword ptr [0x10008dbc]
    DB 077h,026h ; 00003C09 ja 0x3c31
    DB 06Ah,004h ; 00003C0B push 4
    DB 0E8h,0C2h,0EBh,0FFh,0FFh ; 00003C0D call 0x27d4
    DB 059h ; 00003C12 pop ecx
    DB 083h,065h,0FCh,000h ; 00003C13 and dword ptr [ebp - 4], 0
    DB 056h ; 00003C17 push esi
    DB 0E8h,0AFh,0FBh,0FFh,0FFh ; 00003C18 call 0x37cc
    DB 059h ; 00003C1D pop ecx
    DB 089h,045h,0E4h ; 00003C1E mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00003C21 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,033h,000h,000h,000h ; 00003C25 call 0x3c5d
    DB 08Bh,045h,0E4h ; 00003C2A mov eax, dword ptr [ebp - 0x1c]
    DB 085h,0C0h ; 00003C2D test eax, eax
    DB 075h,023h ; 00003C2F jne 0x3c54
    DB 085h,0F6h ; 00003C31 test esi, esi
    DB 075h,001h ; 00003C33 jne 0x3c36
    DB 046h ; 00003C35 inc esi
    DB 083h,03Dh,004h,090h,000h,010h,001h ; 00003C36 cmp dword ptr [0x10009004], 1
    DB 074h,006h ; 00003C3D je 0x3c45
    DB 083h,0C6h,00Fh ; 00003C3F add esi, 0xf
    DB 083h,0E6h,0F0h ; 00003C42 and esi, 0xfffffff0
    DB 056h ; 00003C45 push esi
    DB 06Ah,000h ; 00003C46 push 0
    DB 0FFh,035h,000h,090h,000h,010h ; 00003C48 push dword ptr [0x10009000]
    DB 0FFh,015h,04Ch,060h,000h,010h ; 00003C4E call dword ptr [0x1000604c]
    DB 0E8h,05Eh,0E7h,0FFh,0FFh ; 00003C54 call 0x23b7
    DB 0C3h ; 00003C59 ret
    DB 08Bh,075h,008h ; 00003C5A mov esi, dword ptr [ebp + 8]
    DB 06Ah,004h ; 00003C5D push 4
    DB 0E8h,0BBh,0EAh,0FFh,0FFh ; 00003C5F call 0x271f
    DB 059h ; 00003C64 pop ecx
    DB 0C3h ; 00003C65 ret
    DB 083h,07Ch,024h,004h,0E0h ; 00003C66 cmp dword ptr [esp + 4], -0x20
    DB 077h,022h ; 00003C6B ja 0x3c8f
    DB 0FFh,074h,024h,004h ; 00003C6D push dword ptr [esp + 4]
    DB 0E8h,075h,0FFh,0FFh,0FFh ; 00003C71 call 0x3beb
    DB 085h,0C0h ; 00003C76 test eax, eax
    DB 059h ; 00003C78 pop ecx
    DB 075h,016h ; 00003C79 jne 0x3c91
    DB 039h,044h,024h,008h ; 00003C7B cmp dword ptr [esp + 8], eax
    DB 074h,010h ; 00003C7F je 0x3c91
    DB 0FFh,074h,024h,004h ; 00003C81 push dword ptr [esp + 4]
    DB 0E8h,03Eh,0FEh,0FFh,0FFh ; 00003C85 call 0x3ac8
    DB 085h,0C0h ; 00003C8A test eax, eax
    DB 059h ; 00003C8C pop ecx
    DB 075h,0DEh ; 00003C8D jne 0x3c6d
    DB 033h,0C0h ; 00003C8F xor eax, eax
    DB 0C3h ; 00003C91 ret
    DB 0FFh,035h,0ECh,08Bh,000h,010h ; 00003C92 push dword ptr [0x10008bec]
    DB 0FFh,074h,024h,008h ; 00003C98 push dword ptr [esp + 8]
    DB 0E8h,0C5h,0FFh,0FFh,0FFh ; 00003C9C call 0x3c66
    DB 059h ; 00003CA1 pop ecx
    DB 059h ; 00003CA2 pop ecx
    DB 0C3h ; 00003CA3 ret
    DB 0CCh ; 00003CA4 int3
    DB 0CCh ; 00003CA5 int3
    DB 0CCh ; 00003CA6 int3
    DB 0CCh ; 00003CA7 int3
    DB 0CCh ; 00003CA8 int3
    DB 0CCh ; 00003CA9 int3
    DB 0CCh ; 00003CAA int3
    DB 0CCh ; 00003CAB int3
    DB 0CCh ; 00003CAC int3
    DB 0CCh ; 00003CAD int3
    DB 0CCh ; 00003CAE int3
    DB 0CCh ; 00003CAF int3
    DB 057h ; 00003CB0 push edi
    DB 08Bh,07Ch,024h,008h ; 00003CB1 mov edi, dword ptr [esp + 8]
    DB 0EBh,06Eh ; 00003CB5 jmp 0x3d25
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00003CB7 lea esp, [esp]
    DB 08Bh,0FFh ; 00003CBE mov edi, edi
    DB 08Bh,04Ch,024h,004h ; 00003CC0 mov ecx, dword ptr [esp + 4]
    DB 057h ; 00003CC4 push edi
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003CC5 test ecx, 3
    DB 074h,013h ; 00003CCB je 0x3ce0
    DB 08Ah,001h ; 00003CCD mov al, byte ptr [ecx]
    DB 083h,0C1h,001h ; 00003CCF add ecx, 1
    DB 084h,0C0h ; 00003CD2 test al, al
    DB 074h,03Dh ; 00003CD4 je 0x3d13
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003CD6 test ecx, 3
    DB 075h,0EFh ; 00003CDC jne 0x3ccd
    DB 08Bh,0FFh ; 00003CDE mov edi, edi
    DB 08Bh,001h ; 00003CE0 mov eax, dword ptr [ecx]
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 00003CE2 mov edx, 0x7efefeff
    DB 003h,0D0h ; 00003CE7 add edx, eax
    DB 083h,0F0h,0FFh ; 00003CE9 xor eax, 0xffffffff
    DB 033h,0C2h ; 00003CEC xor eax, edx
    DB 083h,0C1h,004h ; 00003CEE add ecx, 4
    DB 0A9h,000h,001h,001h,081h ; 00003CF1 test eax, 0x81010100
    DB 074h,0E8h ; 00003CF6 je 0x3ce0
    DB 08Bh,041h,0FCh ; 00003CF8 mov eax, dword ptr [ecx - 4]
    DB 084h,0C0h ; 00003CFB test al, al
    DB 074h,023h ; 00003CFD je 0x3d22
    DB 084h,0E4h ; 00003CFF test ah, ah
    DB 074h,01Ah ; 00003D01 je 0x3d1d
    DB 0A9h,000h,000h,0FFh,000h ; 00003D03 test eax, 0xff0000
    DB 074h,00Eh ; 00003D08 je 0x3d18
    DB 0A9h,000h,000h,000h,0FFh ; 00003D0A test eax, 0xff000000
    DB 074h,002h ; 00003D0F je 0x3d13
    DB 0EBh,0CDh ; 00003D11 jmp 0x3ce0
    DB 08Dh,079h,0FFh ; 00003D13 lea edi, [ecx - 1]
    DB 0EBh,00Dh ; 00003D16 jmp 0x3d25
    DB 08Dh,079h,0FEh ; 00003D18 lea edi, [ecx - 2]
    DB 0EBh,008h ; 00003D1B jmp 0x3d25
    DB 08Dh,079h,0FDh ; 00003D1D lea edi, [ecx - 3]
    DB 0EBh,003h ; 00003D20 jmp 0x3d25
    DB 08Dh,079h,0FCh ; 00003D22 lea edi, [ecx - 4]
    DB 08Bh,04Ch,024h,00Ch ; 00003D25 mov ecx, dword ptr [esp + 0xc]
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003D29 test ecx, 3
    DB 074h,01Dh ; 00003D2F je 0x3d4e
    DB 08Ah,011h ; 00003D31 mov dl, byte ptr [ecx]
    DB 083h,0C1h,001h ; 00003D33 add ecx, 1
    DB 084h,0D2h ; 00003D36 test dl, dl
    DB 074h,066h ; 00003D38 je 0x3da0
    DB 088h,017h ; 00003D3A mov byte ptr [edi], dl
    DB 083h,0C7h,001h ; 00003D3C add edi, 1
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003D3F test ecx, 3
    DB 075h,0EAh ; 00003D45 jne 0x3d31
    DB 0EBh,005h ; 00003D47 jmp 0x3d4e
    DB 089h,017h ; 00003D49 mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 00003D4B add edi, 4
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 00003D4E mov edx, 0x7efefeff
    DB 08Bh,001h ; 00003D53 mov eax, dword ptr [ecx]
    DB 003h,0D0h ; 00003D55 add edx, eax
    DB 083h,0F0h,0FFh ; 00003D57 xor eax, 0xffffffff
    DB 033h,0C2h ; 00003D5A xor eax, edx
    DB 08Bh,011h ; 00003D5C mov edx, dword ptr [ecx]
    DB 083h,0C1h,004h ; 00003D5E add ecx, 4
    DB 0A9h,000h,001h,001h,081h ; 00003D61 test eax, 0x81010100
    DB 074h,0E1h ; 00003D66 je 0x3d49
    DB 084h,0D2h ; 00003D68 test dl, dl
    DB 074h,034h ; 00003D6A je 0x3da0
    DB 084h,0F6h ; 00003D6C test dh, dh
    DB 074h,027h ; 00003D6E je 0x3d97
    DB 0F7h,0C2h,000h,000h,0FFh,000h ; 00003D70 test edx, 0xff0000
    DB 074h,012h ; 00003D76 je 0x3d8a
    DB 0F7h,0C2h,000h,000h,000h,0FFh ; 00003D78 test edx, 0xff000000
    DB 074h,002h ; 00003D7E je 0x3d82
    DB 0EBh,0C7h ; 00003D80 jmp 0x3d49
    DB 089h,017h ; 00003D82 mov dword ptr [edi], edx
    DB 08Bh,044h,024h,008h ; 00003D84 mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003D88 pop edi
    DB 0C3h ; 00003D89 ret
    DB 066h,089h,017h ; 00003D8A mov word ptr [edi], dx
    DB 08Bh,044h,024h,008h ; 00003D8D mov eax, dword ptr [esp + 8]
    DB 0C6h,047h,002h,000h ; 00003D91 mov byte ptr [edi + 2], 0
    DB 05Fh ; 00003D95 pop edi
    DB 0C3h ; 00003D96 ret
    DB 066h,089h,017h ; 00003D97 mov word ptr [edi], dx
    DB 08Bh,044h,024h,008h ; 00003D9A mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003D9E pop edi
    DB 0C3h ; 00003D9F ret
    DB 088h,017h ; 00003DA0 mov byte ptr [edi], dl
    DB 08Bh,044h,024h,008h ; 00003DA2 mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003DA6 pop edi
    DB 0C3h ; 00003DA7 ret
    DB 0CCh ; 00003DA8 int3
    DB 0CCh ; 00003DA9 int3
    DB 0CCh ; 00003DAA int3
    DB 0CCh ; 00003DAB int3
    DB 0CCh ; 00003DAC int3
    DB 0CCh ; 00003DAD int3
    DB 0CCh ; 00003DAE int3
    DB 0CCh ; 00003DAF int3
    DB 08Bh,04Ch,024h,004h ; 00003DB0 mov ecx, dword ptr [esp + 4]
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003DB4 test ecx, 3
    DB 074h,024h ; 00003DBA je 0x3de0
    DB 08Ah,001h ; 00003DBC mov al, byte ptr [ecx]
    DB 083h,0C1h,001h ; 00003DBE add ecx, 1
    DB 084h,0C0h ; 00003DC1 test al, al
    DB 074h,04Eh ; 00003DC3 je 0x3e13
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003DC5 test ecx, 3
    DB 075h,0EFh ; 00003DCB jne 0x3dbc
    DB 005h,000h,000h,000h,000h ; 00003DCD add eax, 0
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00003DD2 lea esp, [esp]
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00003DD9 lea esp, [esp]
    DB 08Bh,001h ; 00003DE0 mov eax, dword ptr [ecx]
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 00003DE2 mov edx, 0x7efefeff
    DB 003h,0D0h ; 00003DE7 add edx, eax
    DB 083h,0F0h,0FFh ; 00003DE9 xor eax, 0xffffffff
    DB 033h,0C2h ; 00003DEC xor eax, edx
    DB 083h,0C1h,004h ; 00003DEE add ecx, 4
    DB 0A9h,000h,001h,001h,081h ; 00003DF1 test eax, 0x81010100
    DB 074h,0E8h ; 00003DF6 je 0x3de0
    DB 08Bh,041h,0FCh ; 00003DF8 mov eax, dword ptr [ecx - 4]
    DB 084h,0C0h ; 00003DFB test al, al
    DB 074h,032h ; 00003DFD je 0x3e31
    DB 084h,0E4h ; 00003DFF test ah, ah
    DB 074h,024h ; 00003E01 je 0x3e27
    DB 0A9h,000h,000h,0FFh,000h ; 00003E03 test eax, 0xff0000
    DB 074h,013h ; 00003E08 je 0x3e1d
    DB 0A9h,000h,000h,000h,0FFh ; 00003E0A test eax, 0xff000000
    DB 074h,002h ; 00003E0F je 0x3e13
    DB 0EBh,0CDh ; 00003E11 jmp 0x3de0
    DB 08Dh,041h,0FFh ; 00003E13 lea eax, [ecx - 1]
    DB 08Bh,04Ch,024h,004h ; 00003E16 mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003E1A sub eax, ecx
    DB 0C3h ; 00003E1C ret
    DB 08Dh,041h,0FEh ; 00003E1D lea eax, [ecx - 2]
    DB 08Bh,04Ch,024h,004h ; 00003E20 mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003E24 sub eax, ecx
    DB 0C3h ; 00003E26 ret
    DB 08Dh,041h,0FDh ; 00003E27 lea eax, [ecx - 3]
    DB 08Bh,04Ch,024h,004h ; 00003E2A mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003E2E sub eax, ecx
    DB 0C3h ; 00003E30 ret
    DB 08Dh,041h,0FCh ; 00003E31 lea eax, [ecx - 4]
    DB 08Bh,04Ch,024h,004h ; 00003E34 mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003E38 sub eax, ecx
    DB 0C3h ; 00003E3A ret
    DB 0CCh ; 00003E3B int3
    DB 0CCh ; 00003E3C int3
    DB 0CCh ; 00003E3D int3
    DB 0CCh ; 00003E3E int3
    DB 0CCh ; 00003E3F int3
    DB 055h ; 00003E40 push ebp
    DB 08Bh,0ECh ; 00003E41 mov ebp, esp
    DB 057h ; 00003E43 push edi
    DB 056h ; 00003E44 push esi
    DB 08Bh,075h,00Ch ; 00003E45 mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,04Dh,010h ; 00003E48 mov ecx, dword ptr [ebp + 0x10]
    DB 08Bh,07Dh,008h ; 00003E4B mov edi, dword ptr [ebp + 8]
    DB 08Bh,0C1h ; 00003E4E mov eax, ecx
    DB 08Bh,0D1h ; 00003E50 mov edx, ecx
    DB 003h,0C6h ; 00003E52 add eax, esi
    DB 03Bh,0FEh ; 00003E54 cmp edi, esi
    DB 076h,008h ; 00003E56 jbe 0x3e60
    DB 03Bh,0F8h ; 00003E58 cmp edi, eax
    DB 00Fh,082h,07Ch,001h,000h,000h ; 00003E5A jb 0x3fdc
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00003E60 test edi, 3
    DB 075h,014h ; 00003E66 jne 0x3e7c
    DB 0C1h,0E9h,002h ; 00003E68 shr ecx, 2
    DB 083h,0E2h,003h ; 00003E6B and edx, 3
    DB 083h,0F9h,008h ; 00003E6E cmp ecx, 8
    DB 072h,029h ; 00003E71 jb 0x3e9c
    DB 0F3h,0A5h ; 00003E73 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,08Ch,03Fh,000h,010h ; 00003E75 jmp dword ptr [edx*4 + 0x10003f8c]
    DB 08Bh,0C7h ; 00003E7C mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 00003E7E mov edx, 3
    DB 083h,0E9h,004h ; 00003E83 sub ecx, 4
    DB 072h,00Ch ; 00003E86 jb 0x3e94
    DB 083h,0E0h,003h ; 00003E88 and eax, 3
    DB 003h,0C8h ; 00003E8B add ecx, eax
    DB 0FFh,024h,085h,0A0h,03Eh,000h,010h ; 00003E8D jmp dword ptr [eax*4 + 0x10003ea0]
    DB 0FFh,024h,08Dh,09Ch,03Fh,000h,010h ; 00003E94 jmp dword ptr [ecx*4 + 0x10003f9c]
    DB 090h ; 00003E9B nop
    DB 0FFh,024h,08Dh,020h,03Fh,000h,010h ; 00003E9C jmp dword ptr [ecx*4 + 0x10003f20]
    DB 090h ; 00003EA3 nop
    DB 0B0h,03Eh ; 00003EA4 mov al, 0x3e
    DB 000h,010h ; 00003EA6 add byte ptr [eax], dl
    DB 0DCh,03Eh ; 00003EA8 fdivr qword ptr [esi]
    DB 000h,010h ; 00003EAA add byte ptr [eax], dl
    DB 000h,03Fh ; 00003EAC add byte ptr [edi], bh
    DB 000h,010h ; 00003EAE add byte ptr [eax], dl
    DB 023h,0D1h ; 00003EB0 and edx, ecx
    DB 08Ah,006h ; 00003EB2 mov al, byte ptr [esi]
    DB 088h,007h ; 00003EB4 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00003EB6 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00003EB9 mov byte ptr [edi + 1], al
    DB 08Ah,046h,002h ; 00003EBC mov al, byte ptr [esi + 2]
    DB 0C1h,0E9h,002h ; 00003EBF shr ecx, 2
    DB 088h,047h,002h ; 00003EC2 mov byte ptr [edi + 2], al
    DB 083h,0C6h,003h ; 00003EC5 add esi, 3
    DB 083h,0C7h,003h ; 00003EC8 add edi, 3
    DB 083h,0F9h,008h ; 00003ECB cmp ecx, 8
    DB 072h,0CCh ; 00003ECE jb 0x3e9c
    DB 0F3h,0A5h ; 00003ED0 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,08Ch,03Fh,000h,010h ; 00003ED2 jmp dword ptr [edx*4 + 0x10003f8c]
    DB 08Dh,049h,000h ; 00003ED9 lea ecx, [ecx]
    DB 023h,0D1h ; 00003EDC and edx, ecx
    DB 08Ah,006h ; 00003EDE mov al, byte ptr [esi]
    DB 088h,007h ; 00003EE0 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00003EE2 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 00003EE5 shr ecx, 2
    DB 088h,047h,001h ; 00003EE8 mov byte ptr [edi + 1], al
    DB 083h,0C6h,002h ; 00003EEB add esi, 2
    DB 083h,0C7h,002h ; 00003EEE add edi, 2
    DB 083h,0F9h,008h ; 00003EF1 cmp ecx, 8
    DB 072h,0A6h ; 00003EF4 jb 0x3e9c
    DB 0F3h,0A5h ; 00003EF6 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,08Ch,03Fh,000h,010h ; 00003EF8 jmp dword ptr [edx*4 + 0x10003f8c]
    DB 090h ; 00003EFF nop
    DB 023h,0D1h ; 00003F00 and edx, ecx
    DB 08Ah,006h ; 00003F02 mov al, byte ptr [esi]
    DB 088h,007h ; 00003F04 mov byte ptr [edi], al
    DB 083h,0C6h,001h ; 00003F06 add esi, 1
    DB 0C1h,0E9h,002h ; 00003F09 shr ecx, 2
    DB 083h,0C7h,001h ; 00003F0C add edi, 1
    DB 083h,0F9h,008h ; 00003F0F cmp ecx, 8
    DB 072h,088h ; 00003F12 jb 0x3e9c
    DB 0F3h,0A5h ; 00003F14 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,08Ch,03Fh,000h,010h ; 00003F16 jmp dword ptr [edx*4 + 0x10003f8c]
    DB 08Dh,049h,000h ; 00003F1D lea ecx, [ecx]
    DB 083h,03Fh,000h ; 00003F20 cmp dword ptr [edi], 0
    DB 010h,070h,03Fh ; 00003F23 adc byte ptr [eax + 0x3f], dh
    DB 000h,010h ; 00003F26 add byte ptr [eax], dl
    DB 068h,03Fh,000h,010h,060h ; 00003F28 push 0x6010003f
    DB 03Fh ; 00003F2D aas
    DB 000h,010h ; 00003F2E add byte ptr [eax], dl
    DB 058h ; 00003F30 pop eax
    DB 03Fh ; 00003F31 aas
    DB 000h,010h ; 00003F32 add byte ptr [eax], dl
    DB 050h ; 00003F34 push eax
    DB 03Fh ; 00003F35 aas
    DB 000h,010h ; 00003F36 add byte ptr [eax], dl
    DB 048h ; 00003F38 dec eax
    DB 03Fh ; 00003F39 aas
    DB 000h,010h ; 00003F3A add byte ptr [eax], dl
    DB 040h ; 00003F3C inc eax
    DB 03Fh ; 00003F3D aas
    DB 000h,010h ; 00003F3E add byte ptr [eax], dl
    DB 08Bh,044h,08Eh,0E4h ; 00003F40 mov eax, dword ptr [esi + ecx*4 - 0x1c]
    DB 089h,044h,08Fh,0E4h ; 00003F44 mov dword ptr [edi + ecx*4 - 0x1c], eax
    DB 08Bh,044h,08Eh,0E8h ; 00003F48 mov eax, dword ptr [esi + ecx*4 - 0x18]
    DB 089h,044h,08Fh,0E8h ; 00003F4C mov dword ptr [edi + ecx*4 - 0x18], eax
    DB 08Bh,044h,08Eh,0ECh ; 00003F50 mov eax, dword ptr [esi + ecx*4 - 0x14]
    DB 089h,044h,08Fh,0ECh ; 00003F54 mov dword ptr [edi + ecx*4 - 0x14], eax
    DB 08Bh,044h,08Eh,0F0h ; 00003F58 mov eax, dword ptr [esi + ecx*4 - 0x10]
    DB 089h,044h,08Fh,0F0h ; 00003F5C mov dword ptr [edi + ecx*4 - 0x10], eax
    DB 08Bh,044h,08Eh,0F4h ; 00003F60 mov eax, dword ptr [esi + ecx*4 - 0xc]
    DB 089h,044h,08Fh,0F4h ; 00003F64 mov dword ptr [edi + ecx*4 - 0xc], eax
    DB 08Bh,044h,08Eh,0F8h ; 00003F68 mov eax, dword ptr [esi + ecx*4 - 8]
    DB 089h,044h,08Fh,0F8h ; 00003F6C mov dword ptr [edi + ecx*4 - 8], eax
    DB 08Bh,044h,08Eh,0FCh ; 00003F70 mov eax, dword ptr [esi + ecx*4 - 4]
    DB 089h,044h,08Fh,0FCh ; 00003F74 mov dword ptr [edi + ecx*4 - 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 00003F78 lea eax, [ecx*4]
    DB 003h,0F0h ; 00003F7F add esi, eax
    DB 003h,0F8h ; 00003F81 add edi, eax
    DB 0FFh,024h,095h,08Ch,03Fh,000h,010h ; 00003F83 jmp dword ptr [edx*4 + 0x10003f8c]
    DB 08Bh,0FFh ; 00003F8A mov edi, edi
    DB 09Ch ; 00003F8C pushfd
    DB 03Fh ; 00003F8D aas
    DB 000h,010h ; 00003F8E add byte ptr [eax], dl
    DB 0A4h ; 00003F90 movsb byte ptr es:[edi], byte ptr [esi]
    DB 03Fh ; 00003F91 aas
    DB 000h,010h ; 00003F92 add byte ptr [eax], dl
    DB 0B0h,03Fh ; 00003F94 mov al, 0x3f
    DB 000h,010h ; 00003F96 add byte ptr [eax], dl
    DB 0C4h,03Fh ; 00003F98 les edi, ptr [edi]
    DB 000h,010h ; 00003F9A add byte ptr [eax], dl
    DB 08Bh,045h,008h ; 00003F9C mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00003F9F pop esi
    DB 05Fh ; 00003FA0 pop edi
    DB 0C9h ; 00003FA1 leave
    DB 0C3h ; 00003FA2 ret
    DB 090h ; 00003FA3 nop
    DB 08Ah,006h ; 00003FA4 mov al, byte ptr [esi]
    DB 088h,007h ; 00003FA6 mov byte ptr [edi], al
    DB 08Bh,045h,008h ; 00003FA8 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00003FAB pop esi
    DB 05Fh ; 00003FAC pop edi
    DB 0C9h ; 00003FAD leave
    DB 0C3h ; 00003FAE ret
    DB 090h ; 00003FAF nop
    DB 08Ah,006h ; 00003FB0 mov al, byte ptr [esi]
    DB 088h,007h ; 00003FB2 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00003FB4 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00003FB7 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 00003FBA mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00003FBD pop esi
    DB 05Fh ; 00003FBE pop edi
    DB 0C9h ; 00003FBF leave
    DB 0C3h ; 00003FC0 ret
    DB 08Dh,049h,000h ; 00003FC1 lea ecx, [ecx]
    DB 08Ah,006h ; 00003FC4 mov al, byte ptr [esi]
    DB 088h,007h ; 00003FC6 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00003FC8 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00003FCB mov byte ptr [edi + 1], al
    DB 08Ah,046h,002h ; 00003FCE mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00003FD1 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 00003FD4 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00003FD7 pop esi
    DB 05Fh ; 00003FD8 pop edi
    DB 0C9h ; 00003FD9 leave
    DB 0C3h ; 00003FDA ret
    DB 090h ; 00003FDB nop
    DB 08Dh,074h,031h,0FCh ; 00003FDC lea esi, [ecx + esi - 4]
    DB 08Dh,07Ch,039h,0FCh ; 00003FE0 lea edi, [ecx + edi - 4]
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00003FE4 test edi, 3
    DB 075h,024h ; 00003FEA jne 0x4010
    DB 0C1h,0E9h,002h ; 00003FEC shr ecx, 2
    DB 083h,0E2h,003h ; 00003FEF and edx, 3
    DB 083h,0F9h,008h ; 00003FF2 cmp ecx, 8
    DB 072h,00Dh ; 00003FF5 jb 0x4004
    DB 0FDh ; 00003FF7 std
    DB 0F3h,0A5h ; 00003FF8 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 00003FFA cld
    DB 0FFh,024h,095h,028h,041h,000h,010h ; 00003FFB jmp dword ptr [edx*4 + 0x10004128]
    DB 08Bh,0FFh ; 00004002 mov edi, edi
    DB 0F7h,0D9h ; 00004004 neg ecx
    DB 0FFh,024h,08Dh,0D8h,040h,000h,010h ; 00004006 jmp dword ptr [ecx*4 + 0x100040d8]
    DB 08Dh,049h,000h ; 0000400D lea ecx, [ecx]
    DB 08Bh,0C7h ; 00004010 mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 00004012 mov edx, 3
    DB 083h,0F9h,004h ; 00004017 cmp ecx, 4
    DB 072h,00Ch ; 0000401A jb 0x4028
    DB 083h,0E0h,003h ; 0000401C and eax, 3
    DB 02Bh,0C8h ; 0000401F sub ecx, eax
    DB 0FFh,024h,085h,02Ch,040h,000h,010h ; 00004021 jmp dword ptr [eax*4 + 0x1000402c]
    DB 0FFh,024h,08Dh,028h,041h,000h,010h ; 00004028 jmp dword ptr [ecx*4 + 0x10004128]
    DB 090h ; 0000402F nop
    DB 03Ch,040h ; 00004030 cmp al, 0x40
    DB 000h,010h ; 00004032 add byte ptr [eax], dl
    DB 060h ; 00004034 pushal
    DB 040h ; 00004035 inc eax
    DB 000h,010h ; 00004036 add byte ptr [eax], dl
    DB 088h,040h,000h ; 00004038 mov byte ptr [eax], al
    DB 010h,08Ah,046h,003h,023h,0D1h ; 0000403B adc byte ptr [edx - 0x2edcfcba], cl
    DB 088h,047h,003h ; 00004041 mov byte ptr [edi + 3], al
    DB 083h,0EEh,001h ; 00004044 sub esi, 1
    DB 0C1h,0E9h,002h ; 00004047 shr ecx, 2
    DB 083h,0EFh,001h ; 0000404A sub edi, 1
    DB 083h,0F9h,008h ; 0000404D cmp ecx, 8
    DB 072h,0B2h ; 00004050 jb 0x4004
    DB 0FDh ; 00004052 std
    DB 0F3h,0A5h ; 00004053 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 00004055 cld
    DB 0FFh,024h,095h,028h,041h,000h,010h ; 00004056 jmp dword ptr [edx*4 + 0x10004128]
    DB 08Dh,049h,000h ; 0000405D lea ecx, [ecx]
    DB 08Ah,046h,003h ; 00004060 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 00004063 and edx, ecx
    DB 088h,047h,003h ; 00004065 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00004068 mov al, byte ptr [esi + 2]
    DB 0C1h,0E9h,002h ; 0000406B shr ecx, 2
    DB 088h,047h,002h ; 0000406E mov byte ptr [edi + 2], al
    DB 083h,0EEh,002h ; 00004071 sub esi, 2
    DB 083h,0EFh,002h ; 00004074 sub edi, 2
    DB 083h,0F9h,008h ; 00004077 cmp ecx, 8
    DB 072h,088h ; 0000407A jb 0x4004
    DB 0FDh ; 0000407C std
    DB 0F3h,0A5h ; 0000407D rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 0000407F cld
    DB 0FFh,024h,095h,028h,041h,000h,010h ; 00004080 jmp dword ptr [edx*4 + 0x10004128]
    DB 090h ; 00004087 nop
    DB 08Ah,046h,003h ; 00004088 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 0000408B and edx, ecx
    DB 088h,047h,003h ; 0000408D mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00004090 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00004093 mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 00004096 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 00004099 shr ecx, 2
    DB 088h,047h,001h ; 0000409C mov byte ptr [edi + 1], al
    DB 083h,0EEh,003h ; 0000409F sub esi, 3
    DB 083h,0EFh,003h ; 000040A2 sub edi, 3
    DB 083h,0F9h,008h ; 000040A5 cmp ecx, 8
    DB 00Fh,082h,056h,0FFh,0FFh,0FFh ; 000040A8 jb 0x4004
    DB 0FDh ; 000040AE std
    DB 0F3h,0A5h ; 000040AF rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 000040B1 cld
    DB 0FFh,024h,095h,028h,041h,000h,010h ; 000040B2 jmp dword ptr [edx*4 + 0x10004128]
    DB 08Dh,049h,000h ; 000040B9 lea ecx, [ecx]
    DB 0DCh,040h,000h ; 000040BC fadd qword ptr [eax]
    DB 010h,0E4h ; 000040BF adc ah, ah
    DB 040h ; 000040C1 inc eax
    DB 000h,010h ; 000040C2 add byte ptr [eax], dl
    DB 0ECh ; 000040C4 in al, dx
    DB 040h ; 000040C5 inc eax
    DB 000h,010h ; 000040C6 add byte ptr [eax], dl
    DB 0F4h ; 000040C8 hlt
    DB 040h ; 000040C9 inc eax
    DB 000h,010h ; 000040CA add byte ptr [eax], dl
    DB 0FCh ; 000040CC cld
    DB 040h ; 000040CD inc eax
    DB 000h,010h ; 000040CE add byte ptr [eax], dl
    DB 004h,041h ; 000040D0 add al, 0x41
    DB 000h,010h ; 000040D2 add byte ptr [eax], dl
    DB 00Ch,041h ; 000040D4 or al, 0x41
    DB 000h,010h ; 000040D6 add byte ptr [eax], dl
    DB 01Fh ; 000040D8 pop ds
    DB 041h ; 000040D9 inc ecx
    DB 000h,010h ; 000040DA add byte ptr [eax], dl
    DB 08Bh,044h,08Eh,01Ch ; 000040DC mov eax, dword ptr [esi + ecx*4 + 0x1c]
    DB 089h,044h,08Fh,01Ch ; 000040E0 mov dword ptr [edi + ecx*4 + 0x1c], eax
    DB 08Bh,044h,08Eh,018h ; 000040E4 mov eax, dword ptr [esi + ecx*4 + 0x18]
    DB 089h,044h,08Fh,018h ; 000040E8 mov dword ptr [edi + ecx*4 + 0x18], eax
    DB 08Bh,044h,08Eh,014h ; 000040EC mov eax, dword ptr [esi + ecx*4 + 0x14]
    DB 089h,044h,08Fh,014h ; 000040F0 mov dword ptr [edi + ecx*4 + 0x14], eax
    DB 08Bh,044h,08Eh,010h ; 000040F4 mov eax, dword ptr [esi + ecx*4 + 0x10]
    DB 089h,044h,08Fh,010h ; 000040F8 mov dword ptr [edi + ecx*4 + 0x10], eax
    DB 08Bh,044h,08Eh,00Ch ; 000040FC mov eax, dword ptr [esi + ecx*4 + 0xc]
    DB 089h,044h,08Fh,00Ch ; 00004100 mov dword ptr [edi + ecx*4 + 0xc], eax
    DB 08Bh,044h,08Eh,008h ; 00004104 mov eax, dword ptr [esi + ecx*4 + 8]
    DB 089h,044h,08Fh,008h ; 00004108 mov dword ptr [edi + ecx*4 + 8], eax
    DB 08Bh,044h,08Eh,004h ; 0000410C mov eax, dword ptr [esi + ecx*4 + 4]
    DB 089h,044h,08Fh,004h ; 00004110 mov dword ptr [edi + ecx*4 + 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 00004114 lea eax, [ecx*4]
    DB 003h,0F0h ; 0000411B add esi, eax
    DB 003h,0F8h ; 0000411D add edi, eax
    DB 0FFh,024h,095h,028h,041h,000h,010h ; 0000411F jmp dword ptr [edx*4 + 0x10004128]
    DB 08Bh,0FFh ; 00004126 mov edi, edi
    DB 038h,041h,000h ; 00004128 cmp byte ptr [ecx], al
    DB 010h,040h,041h ; 0000412B adc byte ptr [eax + 0x41], al
    DB 000h,010h ; 0000412E add byte ptr [eax], dl
    DB 050h ; 00004130 push eax
    DB 041h ; 00004131 inc ecx
    DB 000h,010h ; 00004132 add byte ptr [eax], dl
    DB 064h,041h ; 00004134 inc ecx
    DB 000h,010h ; 00004136 add byte ptr [eax], dl
    DB 08Bh,045h,008h ; 00004138 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000413B pop esi
    DB 05Fh ; 0000413C pop edi
    DB 0C9h ; 0000413D leave
    DB 0C3h ; 0000413E ret
    DB 090h ; 0000413F nop
    DB 08Ah,046h,003h ; 00004140 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00004143 mov byte ptr [edi + 3], al
    DB 08Bh,045h,008h ; 00004146 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00004149 pop esi
    DB 05Fh ; 0000414A pop edi
    DB 0C9h ; 0000414B leave
    DB 0C3h ; 0000414C ret
    DB 08Dh,049h,000h ; 0000414D lea ecx, [ecx]
    DB 08Ah,046h,003h ; 00004150 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00004153 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00004156 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00004159 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 0000415C mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000415F pop esi
    DB 05Fh ; 00004160 pop edi
    DB 0C9h ; 00004161 leave
    DB 0C3h ; 00004162 ret
    DB 090h ; 00004163 nop
    DB 08Ah,046h,003h ; 00004164 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00004167 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 0000416A mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 0000416D mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 00004170 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00004173 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 00004176 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00004179 pop esi
    DB 05Fh ; 0000417A pop edi
    DB 0C9h ; 0000417B leave
    DB 0C3h ; 0000417C ret
    DB 0CCh ; 0000417D int3
    DB 0CCh ; 0000417E int3
    DB 0CCh ; 0000417F int3
    DB 055h ; 00004180 push ebp
    DB 08Bh,0ECh ; 00004181 mov ebp, esp
    DB 053h ; 00004183 push ebx
    DB 056h ; 00004184 push esi
    DB 057h ; 00004185 push edi
    DB 055h ; 00004186 push ebp
    DB 06Ah,000h ; 00004187 push 0
    DB 06Ah,000h ; 00004189 push 0
    DB 068h,098h,041h,000h,010h ; 0000418B push 0x10004198
    DB 0FFh,075h,008h ; 00004190 push dword ptr [ebp + 8]
    DB 0E8h,046h,01Dh,000h,000h ; 00004193 call 0x5ede
    DB 05Dh ; 00004198 pop ebp
    DB 05Fh ; 00004199 pop edi
    DB 05Eh ; 0000419A pop esi
    DB 05Bh ; 0000419B pop ebx
    DB 08Bh,0E5h ; 0000419C mov esp, ebp
    DB 05Dh ; 0000419E pop ebp
    DB 0C3h ; 0000419F ret
    DB 08Bh,04Ch,024h,004h ; 000041A0 mov ecx, dword ptr [esp + 4]
    DB 0F7h,041h,004h,006h,000h,000h,000h ; 000041A4 test dword ptr [ecx + 4], 6
    DB 0B8h,001h,000h,000h,000h ; 000041AB mov eax, 1
    DB 074h,00Fh ; 000041B0 je 0x41c1
    DB 08Bh,044h,024h,008h ; 000041B2 mov eax, dword ptr [esp + 8]
    DB 08Bh,054h,024h,010h ; 000041B6 mov edx, dword ptr [esp + 0x10]
    DB 089h,002h ; 000041BA mov dword ptr [edx], eax
    DB 0B8h,003h,000h,000h,000h ; 000041BC mov eax, 3
    DB 0C3h ; 000041C1 ret
    DB 053h ; 000041C2 push ebx
    DB 056h ; 000041C3 push esi
    DB 057h ; 000041C4 push edi
    DB 08Bh,044h,024h,010h ; 000041C5 mov eax, dword ptr [esp + 0x10]
    DB 050h ; 000041C9 push eax
    DB 06Ah,0FEh ; 000041CA push -2
    DB 068h,0A0h,041h,000h,010h ; 000041CC push 0x100041a0
    DB 064h,0FFh,035h,000h,000h,000h,000h ; 000041D1 push dword ptr fs:[0]
    DB 064h,089h,025h,000h,000h,000h,000h ; 000041D8 mov dword ptr fs:[0], esp
    DB 08Bh,044h,024h,020h ; 000041DF mov eax, dword ptr [esp + 0x20]
    DB 08Bh,058h,008h ; 000041E3 mov ebx, dword ptr [eax + 8]
    DB 08Bh,070h,00Ch ; 000041E6 mov esi, dword ptr [eax + 0xc]
    DB 083h,0FEh,0FFh ; 000041E9 cmp esi, -1
    DB 074h,02Eh ; 000041EC je 0x421c
    DB 03Bh,074h,024h,024h ; 000041EE cmp esi, dword ptr [esp + 0x24]
    DB 074h,028h ; 000041F2 je 0x421c
    DB 08Dh,034h,076h ; 000041F4 lea esi, [esi + esi*2]
    DB 08Bh,00Ch,0B3h ; 000041F7 mov ecx, dword ptr [ebx + esi*4]
    DB 089h,04Ch,024h,008h ; 000041FA mov dword ptr [esp + 8], ecx
    DB 089h,048h,00Ch ; 000041FE mov dword ptr [eax + 0xc], ecx
    DB 083h,07Ch,0B3h,004h,000h ; 00004201 cmp dword ptr [ebx + esi*4 + 4], 0
    DB 075h,012h ; 00004206 jne 0x421a
    DB 068h,001h,001h,000h,000h ; 00004208 push 0x101
    DB 08Bh,044h,0B3h,008h ; 0000420D mov eax, dword ptr [ebx + esi*4 + 8]
    DB 0E8h,040h,000h,000h,000h ; 00004211 call 0x4256
    DB 0FFh,054h,0B3h,008h ; 00004216 call dword ptr [ebx + esi*4 + 8]
    DB 0EBh,0C3h ; 0000421A jmp 0x41df
    DB 064h,08Fh,005h,000h,000h,000h,000h ; 0000421C pop dword ptr fs:[0]
    DB 083h,0C4h,00Ch ; 00004223 add esp, 0xc
    DB 05Fh ; 00004226 pop edi
    DB 05Eh ; 00004227 pop esi
    DB 05Bh ; 00004228 pop ebx
    DB 0C3h ; 00004229 ret
    DB 033h,0C0h ; 0000422A xor eax, eax
    DB 064h,08Bh,00Dh,000h,000h,000h,000h ; 0000422C mov ecx, dword ptr fs:[0]
    DB 081h,079h,004h,0A0h,041h,000h,010h ; 00004233 cmp dword ptr [ecx + 4], 0x100041a0
    DB 075h,010h ; 0000423A jne 0x424c
    DB 08Bh,051h,00Ch ; 0000423C mov edx, dword ptr [ecx + 0xc]
    DB 08Bh,052h,00Ch ; 0000423F mov edx, dword ptr [edx + 0xc]
    DB 039h,051h,008h ; 00004242 cmp dword ptr [ecx + 8], edx
    DB 075h,005h ; 00004245 jne 0x424c
    DB 0B8h,001h,000h,000h,000h ; 00004247 mov eax, 1
    DB 0C3h ; 0000424C ret
    DB 053h ; 0000424D push ebx
    DB 051h ; 0000424E push ecx
    DB 0BBh,040h,085h,000h,010h ; 0000424F mov ebx, 0x10008540
    DB 0EBh,00Ah ; 00004254 jmp 0x4260
    DB 053h ; 00004256 push ebx
    DB 051h ; 00004257 push ecx
    DB 0BBh,040h,085h,000h,010h ; 00004258 mov ebx, 0x10008540
    DB 08Bh,04Dh,008h ; 0000425D mov ecx, dword ptr [ebp + 8]
    DB 089h,04Bh,008h ; 00004260 mov dword ptr [ebx + 8], ecx
    DB 089h,043h,004h ; 00004263 mov dword ptr [ebx + 4], eax
    DB 089h,06Bh,00Ch ; 00004266 mov dword ptr [ebx + 0xc], ebp
    DB 059h ; 00004269 pop ecx
    DB 05Bh ; 0000426A pop ebx
    DB 0C2h,004h,000h ; 0000426B ret 4
    DB 055h ; 0000426E push ebp
    DB 08Bh,0ECh ; 0000426F mov ebp, esp
    DB 083h,0ECh,020h ; 00004271 sub esp, 0x20
    DB 053h ; 00004274 push ebx
    DB 056h ; 00004275 push esi
    DB 08Bh,075h,008h ; 00004276 mov esi, dword ptr [ebp + 8]
    DB 08Bh,05Eh,008h ; 00004279 mov ebx, dword ptr [esi + 8]
    DB 0F6h,0C3h,003h ; 0000427C test bl, 3
    DB 075h,01Bh ; 0000427F jne 0x429c
    DB 064h,0A1h,018h,000h,000h,000h ; 00004281 mov eax, dword ptr fs:[0x18]
    DB 089h,045h,008h ; 00004287 mov dword ptr [ebp + 8], eax
    DB 08Bh,045h,008h ; 0000428A mov eax, dword ptr [ebp + 8]
    DB 08Bh,048h,008h ; 0000428D mov ecx, dword ptr [eax + 8]
    DB 03Bh,0D9h ; 00004290 cmp ebx, ecx
    DB 089h,04Dh,0FCh ; 00004292 mov dword ptr [ebp - 4], ecx
    DB 072h,00Ch ; 00004295 jb 0x42a3
    DB 03Bh,058h,004h ; 00004297 cmp ebx, dword ptr [eax + 4]
    DB 073h,007h ; 0000429A jae 0x42a3
    DB 033h,0C0h ; 0000429C xor eax, eax
    DB 0E9h,0F0h,001h,000h,000h ; 0000429E jmp 0x4493
    DB 057h ; 000042A3 push edi
    DB 08Bh,07Eh,00Ch ; 000042A4 mov edi, dword ptr [esi + 0xc]
    DB 083h,0FFh,0FFh ; 000042A7 cmp edi, -1
    DB 075h,008h ; 000042AA jne 0x42b4
    DB 033h,0C0h ; 000042AC xor eax, eax
    DB 040h ; 000042AE inc eax
    DB 0E9h,0DEh,001h,000h,000h ; 000042AF jmp 0x4492
    DB 033h,0D2h ; 000042B4 xor edx, edx
    DB 089h,055h,008h ; 000042B6 mov dword ptr [ebp + 8], edx
    DB 08Bh,0C3h ; 000042B9 mov eax, ebx
    DB 08Bh,008h ; 000042BB mov ecx, dword ptr [eax]
    DB 083h,0F9h,0FFh ; 000042BD cmp ecx, -1
    DB 074h,008h ; 000042C0 je 0x42ca
    DB 03Bh,0CAh ; 000042C2 cmp ecx, edx
    DB 00Fh,083h,045h,001h,000h,000h ; 000042C4 jae 0x440f
    DB 083h,078h,004h,000h ; 000042CA cmp dword ptr [eax + 4], 0
    DB 074h,003h ; 000042CE je 0x42d3
    DB 0FFh,045h,008h ; 000042D0 inc dword ptr [ebp + 8]
    DB 042h ; 000042D3 inc edx
    DB 083h,0C0h,00Ch ; 000042D4 add eax, 0xc
    DB 03Bh,0D7h ; 000042D7 cmp edx, edi
    DB 076h,0E0h ; 000042D9 jbe 0x42bb
    DB 083h,07Dh,008h,000h ; 000042DB cmp dword ptr [ebp + 8], 0
    DB 074h,014h ; 000042DF je 0x42f5
    DB 08Bh,046h,0F8h ; 000042E1 mov eax, dword ptr [esi - 8]
    DB 03Bh,045h,0FCh ; 000042E4 cmp eax, dword ptr [ebp - 4]
    DB 00Fh,082h,022h,001h,000h,000h ; 000042E7 jb 0x440f
    DB 03Bh,0C6h ; 000042ED cmp eax, esi
    DB 00Fh,083h,01Ah,001h,000h,000h ; 000042EF jae 0x440f
    DB 0A1h,0F8h,08Bh,000h,010h ; 000042F5 mov eax, dword ptr [0x10008bf8]
    DB 08Bh,0FBh ; 000042FA mov edi, ebx
    DB 081h,0E7h,000h,0F0h,0FFh,0FFh ; 000042FC and edi, 0xfffff000
    DB 033h,0F6h ; 00004302 xor esi, esi
    DB 085h,0C0h ; 00004304 test eax, eax
    DB 07Eh,012h ; 00004306 jle 0x431a
    DB 039h,03Ch,0B5h,000h,08Ch,000h,010h ; 00004308 cmp dword ptr [esi*4 + 0x10008c00], edi
    DB 00Fh,084h,0FEh,000h,000h,000h ; 0000430F je 0x4413
    DB 046h ; 00004315 inc esi
    DB 03Bh,0F0h ; 00004316 cmp esi, eax
    DB 07Ch,0EEh ; 00004318 jl 0x4308
    DB 06Ah,01Ch ; 0000431A push 0x1c
    DB 08Dh,045h,0E0h ; 0000431C lea eax, [ebp - 0x20]
    DB 050h ; 0000431F push eax
    DB 053h ; 00004320 push ebx
    DB 0FFh,015h,0B4h,060h,000h,010h ; 00004321 call dword ptr [0x100060b4]
    DB 085h,0C0h ; 00004327 test eax, eax
    DB 00Fh,084h,060h,001h,000h,000h ; 00004329 je 0x448f
    DB 081h,07Dh,0F8h,000h,000h,000h,001h ; 0000432F cmp dword ptr [ebp - 8], 0x1000000
    DB 00Fh,085h,053h,001h,000h,000h ; 00004336 jne 0x448f
    DB 0F6h,045h,0F4h,0CCh ; 0000433C test byte ptr [ebp - 0xc], 0xcc
    DB 074h,056h ; 00004340 je 0x4398
    DB 08Bh,04Dh,0E4h ; 00004342 mov ecx, dword ptr [ebp - 0x1c]
    DB 066h,081h,039h,04Dh,05Ah ; 00004345 cmp word ptr [ecx], 0x5a4d
    DB 00Fh,085h,03Fh,001h,000h,000h ; 0000434A jne 0x448f
    DB 08Bh,041h,03Ch ; 00004350 mov eax, dword ptr [ecx + 0x3c]
    DB 003h,0C1h ; 00004353 add eax, ecx
    DB 081h,038h,050h,045h,000h,000h ; 00004355 cmp dword ptr [eax], 0x4550
    DB 00Fh,085h,02Eh,001h,000h,000h ; 0000435B jne 0x448f
    DB 066h,081h,078h,018h,00Bh,001h ; 00004361 cmp word ptr [eax + 0x18], 0x10b
    DB 00Fh,085h,022h,001h,000h,000h ; 00004367 jne 0x448f
    DB 02Bh,0D9h ; 0000436D sub ebx, ecx
    DB 066h,083h,078h,006h,000h ; 0000436F cmp word ptr [eax + 6], 0
    DB 00Fh,0B7h,048h,014h ; 00004374 movzx ecx, word ptr [eax + 0x14]
    DB 08Dh,04Ch,001h,018h ; 00004378 lea ecx, [ecx + eax + 0x18]
    DB 00Fh,086h,00Dh,001h,000h,000h ; 0000437C jbe 0x448f
    DB 08Bh,041h,00Ch ; 00004382 mov eax, dword ptr [ecx + 0xc]
    DB 03Bh,0D8h ; 00004385 cmp ebx, eax
    DB 072h,00Fh ; 00004387 jb 0x4398
    DB 08Bh,051h,008h ; 00004389 mov edx, dword ptr [ecx + 8]
    DB 003h,0D0h ; 0000438C add edx, eax
    DB 03Bh,0DAh ; 0000438E cmp ebx, edx
    DB 073h,006h ; 00004390 jae 0x4398
    DB 0F6h,041h,027h,080h ; 00004392 test byte ptr [ecx + 0x27], 0x80
    DB 075h,077h ; 00004396 jne 0x440f
    DB 06Ah,001h ; 00004398 push 1
    DB 068h,040h,08Ch,000h,010h ; 0000439A push 0x10008c40
    DB 0FFh,015h,0B0h,060h,000h,010h ; 0000439F call dword ptr [0x100060b0]
    DB 085h,0C0h ; 000043A5 test eax, eax
    DB 00Fh,085h,0FFh,0FEh,0FFh,0FFh ; 000043A7 jne 0x42ac
    DB 08Bh,00Dh,0F8h,08Bh,000h,010h ; 000043AD mov ecx, dword ptr [0x10008bf8]
    DB 085h,0C9h ; 000043B3 test ecx, ecx
    DB 08Bh,0D1h ; 000043B5 mov edx, ecx
    DB 07Eh,013h ; 000043B7 jle 0x43cc
    DB 08Dh,004h,08Dh,0FCh,08Bh,000h,010h ; 000043B9 lea eax, [ecx*4 + 0x10008bfc]
    DB 039h,038h ; 000043C0 cmp dword ptr [eax], edi
    DB 074h,008h ; 000043C2 je 0x43cc
    DB 04Ah ; 000043C4 dec edx
    DB 083h,0E8h,004h ; 000043C5 sub eax, 4
    DB 085h,0D2h ; 000043C8 test edx, edx
    DB 07Fh,0F4h ; 000043CA jg 0x43c0
    DB 085h,0D2h ; 000043CC test edx, edx
    DB 075h,02Dh ; 000043CE jne 0x43fd
    DB 06Ah,00Fh ; 000043D0 push 0xf
    DB 05Bh ; 000043D2 pop ebx
    DB 03Bh,0CBh ; 000043D3 cmp ecx, ebx
    DB 07Fh,002h ; 000043D5 jg 0x43d9
    DB 08Bh,0D9h ; 000043D7 mov ebx, ecx
    DB 033h,0D2h ; 000043D9 xor edx, edx
    DB 085h,0DBh ; 000043DB test ebx, ebx
    DB 07Ch,012h ; 000043DD jl 0x43f1
    DB 08Dh,004h,095h,000h,08Ch,000h,010h ; 000043DF lea eax, [edx*4 + 0x10008c00]
    DB 08Bh,030h ; 000043E6 mov esi, dword ptr [eax]
    DB 042h ; 000043E8 inc edx
    DB 03Bh,0D3h ; 000043E9 cmp edx, ebx
    DB 089h,038h ; 000043EB mov dword ptr [eax], edi
    DB 08Bh,0FEh ; 000043ED mov edi, esi
    DB 07Eh,0EEh ; 000043EF jle 0x43df
    DB 083h,0F9h,010h ; 000043F1 cmp ecx, 0x10
    DB 07Dh,007h ; 000043F4 jge 0x43fd
    DB 041h ; 000043F6 inc ecx
    DB 089h,00Dh,0F8h,08Bh,000h,010h ; 000043F7 mov dword ptr [0x10008bf8], ecx
    DB 06Ah,000h ; 000043FD push 0
    DB 068h,040h,08Ch,000h,010h ; 000043FF push 0x10008c40
    DB 0FFh,015h,0B0h,060h,000h,010h ; 00004404 call dword ptr [0x100060b0]
    DB 0E9h,09Dh,0FEh,0FFh,0FFh ; 0000440A jmp 0x42ac
    DB 033h,0C0h ; 0000440F xor eax, eax
    DB 0EBh,07Fh ; 00004411 jmp 0x4492
    DB 085h,0F6h ; 00004413 test esi, esi
    DB 00Fh,08Eh,091h,0FEh,0FFh,0FFh ; 00004415 jle 0x42ac
    DB 08Bh,01Dh,0B0h,060h,000h,010h ; 0000441B mov ebx, dword ptr [0x100060b0]
    DB 06Ah,001h ; 00004421 push 1
    DB 068h,040h,08Ch,000h,010h ; 00004423 push 0x10008c40
    DB 0FFh,0D3h ; 00004428 call ebx
    DB 085h,0C0h ; 0000442A test eax, eax
    DB 00Fh,085h,07Ah,0FEh,0FFh,0FFh ; 0000442C jne 0x42ac
    DB 039h,03Ch,0B5h,000h,08Ch,000h,010h ; 00004432 cmp dword ptr [esi*4 + 0x10008c00], edi
    DB 074h,02Eh ; 00004439 je 0x4469
    DB 0A1h,0F8h,08Bh,000h,010h ; 0000443B mov eax, dword ptr [0x10008bf8]
    DB 08Dh,070h,0FFh ; 00004440 lea esi, [eax - 1]
    DB 085h,0F6h ; 00004443 test esi, esi
    DB 07Ch,010h ; 00004445 jl 0x4457
    DB 039h,03Ch,0B5h,000h,08Ch,000h,010h ; 00004447 cmp dword ptr [esi*4 + 0x10008c00], edi
    DB 074h,003h ; 0000444E je 0x4453
    DB 04Eh ; 00004450 dec esi
    DB 079h,0F4h ; 00004451 jns 0x4447
    DB 085h,0F6h ; 00004453 test esi, esi
    DB 07Dh,010h ; 00004455 jge 0x4467
    DB 083h,0F8h,010h ; 00004457 cmp eax, 0x10
    DB 07Dh,006h ; 0000445A jge 0x4462
    DB 040h ; 0000445C inc eax
    DB 0A3h,0F8h,08Bh,000h,010h ; 0000445D mov dword ptr [0x10008bf8], eax
    DB 08Dh,070h,0FFh ; 00004462 lea esi, [eax - 1]
    DB 0EBh,002h ; 00004465 jmp 0x4469
    DB 074h,018h ; 00004467 je 0x4481
    DB 033h,0C9h ; 00004469 xor ecx, ecx
    DB 085h,0F6h ; 0000446B test esi, esi
    DB 07Ch,012h ; 0000446D jl 0x4481
    DB 08Dh,004h,08Dh,000h,08Ch,000h,010h ; 0000446F lea eax, [ecx*4 + 0x10008c00]
    DB 08Bh,010h ; 00004476 mov edx, dword ptr [eax]
    DB 041h ; 00004478 inc ecx
    DB 03Bh,0CEh ; 00004479 cmp ecx, esi
    DB 089h,038h ; 0000447B mov dword ptr [eax], edi
    DB 08Bh,0FAh ; 0000447D mov edi, edx
    DB 07Eh,0EEh ; 0000447F jle 0x446f
    DB 06Ah,000h ; 00004481 push 0
    DB 068h,040h,08Ch,000h,010h ; 00004483 push 0x10008c40
    DB 0FFh,0D3h ; 00004488 call ebx
    DB 0E9h,01Dh,0FEh,0FFh,0FFh ; 0000448A jmp 0x42ac
    DB 083h,0C8h,0FFh ; 0000448F or eax, 0xffffffff
    DB 05Fh ; 00004492 pop edi
    DB 05Eh ; 00004493 pop esi
    DB 05Bh ; 00004494 pop ebx
    DB 0C9h ; 00004495 leave
    DB 0C3h ; 00004496 ret
    DB 055h ; 00004497 push ebp
    DB 08Bh,0ECh ; 00004498 mov ebp, esp
    DB 083h,0ECh,010h ; 0000449A sub esp, 0x10
    DB 053h ; 0000449D push ebx
    DB 033h,0DBh ; 0000449E xor ebx, ebx
    DB 039h,01Dh,044h,08Ch,000h,010h ; 000044A0 cmp dword ptr [0x10008c44], ebx
    DB 056h ; 000044A6 push esi
    DB 057h ; 000044A7 push edi
    DB 075h,06Dh ; 000044A8 jne 0x4517
    DB 068h,098h,068h,000h,010h ; 000044AA push 0x10006898
    DB 0FFh,015h,0B8h,060h,000h,010h ; 000044AF call dword ptr [0x100060b8]
    DB 08Bh,0F8h ; 000044B5 mov edi, eax
    DB 03Bh,0FBh ; 000044B7 cmp edi, ebx
    DB 00Fh,084h,093h,000h,000h,000h ; 000044B9 je 0x4552
    DB 08Bh,035h,020h,060h,000h,010h ; 000044BF mov esi, dword ptr [0x10006020]
    DB 068h,08Ch,068h,000h,010h ; 000044C5 push 0x1000688c
    DB 057h ; 000044CA push edi
    DB 0FFh,0D6h ; 000044CB call esi
    DB 085h,0C0h ; 000044CD test eax, eax
    DB 0A3h,044h,08Ch,000h,010h ; 000044CF mov dword ptr [0x10008c44], eax
    DB 074h,07Ch ; 000044D4 je 0x4552
    DB 068h,07Ch,068h,000h,010h ; 000044D6 push 0x1000687c
    DB 057h ; 000044DB push edi
    DB 0FFh,0D6h ; 000044DC call esi
    DB 068h,068h,068h,000h,010h ; 000044DE push 0x10006868
    DB 057h ; 000044E3 push edi
    DB 0A3h,048h,08Ch,000h,010h ; 000044E4 mov dword ptr [0x10008c48], eax
    DB 0FFh,0D6h ; 000044E9 call esi
    DB 083h,03Dh,020h,089h,000h,010h,002h ; 000044EB cmp dword ptr [0x10008920], 2
    DB 0A3h,04Ch,08Ch,000h,010h ; 000044F2 mov dword ptr [0x10008c4c], eax
    DB 075h,01Eh ; 000044F7 jne 0x4517
    DB 068h,04Ch,068h,000h,010h ; 000044F9 push 0x1000684c
    DB 057h ; 000044FE push edi
    DB 0FFh,0D6h ; 000044FF call esi
    DB 085h,0C0h ; 00004501 test eax, eax
    DB 0A3h,054h,08Ch,000h,010h ; 00004503 mov dword ptr [0x10008c54], eax
    DB 074h,00Dh ; 00004508 je 0x4517
    DB 068h,034h,068h,000h,010h ; 0000450A push 0x10006834
    DB 057h ; 0000450F push edi
    DB 0FFh,0D6h ; 00004510 call esi
    DB 0A3h,050h,08Ch,000h,010h ; 00004512 mov dword ptr [0x10008c50], eax
    DB 0A1h,050h,08Ch,000h,010h ; 00004517 mov eax, dword ptr [0x10008c50]
    DB 085h,0C0h ; 0000451C test eax, eax
    DB 074h,03Ch ; 0000451E je 0x455c
    DB 0FFh,0D0h ; 00004520 call eax
    DB 085h,0C0h ; 00004522 test eax, eax
    DB 074h,01Dh ; 00004524 je 0x4543
    DB 08Dh,04Dh,0FCh ; 00004526 lea ecx, [ebp - 4]
    DB 051h ; 00004529 push ecx
    DB 06Ah,00Ch ; 0000452A push 0xc
    DB 08Dh,04Dh,0F0h ; 0000452C lea ecx, [ebp - 0x10]
    DB 051h ; 0000452F push ecx
    DB 06Ah,001h ; 00004530 push 1
    DB 050h ; 00004532 push eax
    DB 0FFh,015h,054h,08Ch,000h,010h ; 00004533 call dword ptr [0x10008c54]
    DB 085h,0C0h ; 00004539 test eax, eax
    DB 074h,006h ; 0000453B je 0x4543
    DB 0F6h,045h,0F8h,001h ; 0000453D test byte ptr [ebp - 8], 1
    DB 075h,019h ; 00004541 jne 0x455c
    DB 083h,03Dh,02Ch,089h,000h,010h,004h ; 00004543 cmp dword ptr [0x1000892c], 4
    DB 072h,00Ah ; 0000454A jb 0x4556
    DB 080h,04Dh,012h,020h ; 0000454C or byte ptr [ebp + 0x12], 0x20
    DB 0EBh,029h ; 00004550 jmp 0x457b
    DB 033h,0C0h ; 00004552 xor eax, eax
    DB 0EBh,035h ; 00004554 jmp 0x458b
    DB 080h,04Dh,012h,004h ; 00004556 or byte ptr [ebp + 0x12], 4
    DB 0EBh,01Fh ; 0000455A jmp 0x457b
    DB 0A1h,048h,08Ch,000h,010h ; 0000455C mov eax, dword ptr [0x10008c48]
    DB 085h,0C0h ; 00004561 test eax, eax
    DB 074h,016h ; 00004563 je 0x457b
    DB 0FFh,0D0h ; 00004565 call eax
    DB 08Bh,0D8h ; 00004567 mov ebx, eax
    DB 085h,0DBh ; 00004569 test ebx, ebx
    DB 074h,00Eh ; 0000456B je 0x457b
    DB 0A1h,04Ch,08Ch,000h,010h ; 0000456D mov eax, dword ptr [0x10008c4c]
    DB 085h,0C0h ; 00004572 test eax, eax
    DB 074h,005h ; 00004574 je 0x457b
    DB 053h ; 00004576 push ebx
    DB 0FFh,0D0h ; 00004577 call eax
    DB 08Bh,0D8h ; 00004579 mov ebx, eax
    DB 0FFh,075h,010h ; 0000457B push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 0000457E push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00004581 push dword ptr [ebp + 8]
    DB 053h ; 00004584 push ebx
    DB 0FFh,015h,044h,08Ch,000h,010h ; 00004585 call dword ptr [0x10008c44]
    DB 05Fh ; 0000458B pop edi
    DB 05Eh ; 0000458C pop esi
    DB 05Bh ; 0000458D pop ebx
    DB 0C9h ; 0000458E leave
    DB 0C3h ; 0000458F ret
    DB 08Bh,04Ch,024h,00Ch ; 00004590 mov ecx, dword ptr [esp + 0xc]
    DB 057h ; 00004594 push edi
    DB 085h,0C9h ; 00004595 test ecx, ecx
    DB 00Fh,084h,092h,000h,000h,000h ; 00004597 je 0x462f
    DB 056h ; 0000459D push esi
    DB 053h ; 0000459E push ebx
    DB 08Bh,0D9h ; 0000459F mov ebx, ecx
    DB 08Bh,074h,024h,014h ; 000045A1 mov esi, dword ptr [esp + 0x14]
    DB 0F7h,0C6h,003h,000h,000h,000h ; 000045A5 test esi, 3
    DB 08Bh,07Ch,024h,010h ; 000045AB mov edi, dword ptr [esp + 0x10]
    DB 075h,00Bh ; 000045AF jne 0x45bc
    DB 0C1h,0E9h,002h ; 000045B1 shr ecx, 2
    DB 00Fh,085h,085h,000h,000h,000h ; 000045B4 jne 0x463f
    DB 0EBh,027h ; 000045BA jmp 0x45e3
    DB 08Ah,006h ; 000045BC mov al, byte ptr [esi]
    DB 083h,0C6h,001h ; 000045BE add esi, 1
    DB 088h,007h ; 000045C1 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 000045C3 add edi, 1
    DB 083h,0E9h,001h ; 000045C6 sub ecx, 1
    DB 074h,02Bh ; 000045C9 je 0x45f6
    DB 084h,0C0h ; 000045CB test al, al
    DB 074h,02Fh ; 000045CD je 0x45fe
    DB 0F7h,0C6h,003h,000h,000h,000h ; 000045CF test esi, 3
    DB 075h,0E5h ; 000045D5 jne 0x45bc
    DB 08Bh,0D9h ; 000045D7 mov ebx, ecx
    DB 0C1h,0E9h,002h ; 000045D9 shr ecx, 2
    DB 075h,061h ; 000045DC jne 0x463f
    DB 083h,0E3h,003h ; 000045DE and ebx, 3
    DB 074h,013h ; 000045E1 je 0x45f6
    DB 08Ah,006h ; 000045E3 mov al, byte ptr [esi]
    DB 083h,0C6h,001h ; 000045E5 add esi, 1
    DB 088h,007h ; 000045E8 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 000045EA add edi, 1
    DB 084h,0C0h ; 000045ED test al, al
    DB 074h,037h ; 000045EF je 0x4628
    DB 083h,0EBh,001h ; 000045F1 sub ebx, 1
    DB 075h,0EDh ; 000045F4 jne 0x45e3
    DB 08Bh,044h,024h,010h ; 000045F6 mov eax, dword ptr [esp + 0x10]
    DB 05Bh ; 000045FA pop ebx
    DB 05Eh ; 000045FB pop esi
    DB 05Fh ; 000045FC pop edi
    DB 0C3h ; 000045FD ret
    DB 0F7h,0C7h,003h,000h,000h,000h ; 000045FE test edi, 3
    DB 074h,016h ; 00004604 je 0x461c
    DB 088h,007h ; 00004606 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 00004608 add edi, 1
    DB 083h,0E9h,001h ; 0000460B sub ecx, 1
    DB 00Fh,084h,098h,000h,000h,000h ; 0000460E je 0x46ac
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00004614 test edi, 3
    DB 075h,0EAh ; 0000461A jne 0x4606
    DB 08Bh,0D9h ; 0000461C mov ebx, ecx
    DB 0C1h,0E9h,002h ; 0000461E shr ecx, 2
    DB 075h,074h ; 00004621 jne 0x4697
    DB 088h,007h ; 00004623 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 00004625 add edi, 1
    DB 083h,0EBh,001h ; 00004628 sub ebx, 1
    DB 075h,0F6h ; 0000462B jne 0x4623
    DB 05Bh ; 0000462D pop ebx
    DB 05Eh ; 0000462E pop esi
    DB 08Bh,044h,024h,008h ; 0000462F mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00004633 pop edi
    DB 0C3h ; 00004634 ret
    DB 089h,017h ; 00004635 mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 00004637 add edi, 4
    DB 083h,0E9h,001h ; 0000463A sub ecx, 1
    DB 074h,09Fh ; 0000463D je 0x45de
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 0000463F mov edx, 0x7efefeff
    DB 08Bh,006h ; 00004644 mov eax, dword ptr [esi]
    DB 003h,0D0h ; 00004646 add edx, eax
    DB 083h,0F0h,0FFh ; 00004648 xor eax, 0xffffffff
    DB 033h,0C2h ; 0000464B xor eax, edx
    DB 08Bh,016h ; 0000464D mov edx, dword ptr [esi]
    DB 083h,0C6h,004h ; 0000464F add esi, 4
    DB 0A9h,000h,001h,001h,081h ; 00004652 test eax, 0x81010100
    DB 074h,0DCh ; 00004657 je 0x4635
    DB 084h,0D2h ; 00004659 test dl, dl
    DB 074h,02Ch ; 0000465B je 0x4689
    DB 084h,0F6h ; 0000465D test dh, dh
    DB 074h,01Eh ; 0000465F je 0x467f
    DB 0F7h,0C2h,000h,000h,0FFh,000h ; 00004661 test edx, 0xff0000
    DB 074h,00Ch ; 00004667 je 0x4675
    DB 0F7h,0C2h,000h,000h,000h,0FFh ; 00004669 test edx, 0xff000000
    DB 075h,0C4h ; 0000466F jne 0x4635
    DB 089h,017h ; 00004671 mov dword ptr [edi], edx
    DB 0EBh,018h ; 00004673 jmp 0x468d
    DB 081h,0E2h,0FFh,0FFh,000h,000h ; 00004675 and edx, 0xffff
    DB 089h,017h ; 0000467B mov dword ptr [edi], edx
    DB 0EBh,00Eh ; 0000467D jmp 0x468d
    DB 081h,0E2h,0FFh,000h,000h,000h ; 0000467F and edx, 0xff
    DB 089h,017h ; 00004685 mov dword ptr [edi], edx
    DB 0EBh,004h ; 00004687 jmp 0x468d
    DB 033h,0D2h ; 00004689 xor edx, edx
    DB 089h,017h ; 0000468B mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 0000468D add edi, 4
    DB 033h,0C0h ; 00004690 xor eax, eax
    DB 083h,0E9h,001h ; 00004692 sub ecx, 1
    DB 074h,00Ch ; 00004695 je 0x46a3
    DB 033h,0C0h ; 00004697 xor eax, eax
    DB 089h,007h ; 00004699 mov dword ptr [edi], eax
    DB 083h,0C7h,004h ; 0000469B add edi, 4
    DB 083h,0E9h,001h ; 0000469E sub ecx, 1
    DB 075h,0F6h ; 000046A1 jne 0x4699
    DB 083h,0E3h,003h ; 000046A3 and ebx, 3
    DB 00Fh,085h,077h,0FFh,0FFh,0FFh ; 000046A6 jne 0x4623
    DB 08Bh,044h,024h,010h ; 000046AC mov eax, dword ptr [esp + 0x10]
    DB 05Bh ; 000046B0 pop ebx
    DB 05Eh ; 000046B1 pop esi
    DB 05Fh ; 000046B2 pop edi
    DB 0C3h ; 000046B3 ret
    DB 06Ah,008h ; 000046B4 push 8
    DB 068h,0A8h,068h,000h,010h ; 000046B6 push 0x100068a8
    DB 0E8h,0BCh,0DCh,0FFh,0FFh ; 000046BB call 0x237c
    DB 083h,065h,0FCh,000h ; 000046C0 and dword ptr [ebp - 4], 0
    DB 06Ah,000h ; 000046C4 push 0
    DB 06Ah,001h ; 000046C6 push 1
    DB 0E8h,066h,010h,000h,000h ; 000046C8 call 0x5733
    DB 059h ; 000046CD pop ecx
    DB 059h ; 000046CE pop ecx
    DB 0EBh,007h ; 000046CF jmp 0x46d8
    DB 033h,0C0h ; 000046D1 xor eax, eax
    DB 040h ; 000046D3 inc eax
    DB 0C3h ; 000046D4 ret
    DB 08Bh,065h,0E8h ; 000046D5 mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 000046D8 or dword ptr [ebp - 4], 0xffffffff
    DB 06Ah,003h ; 000046DC push 3
    DB 0FFh,015h,01Ch,060h,000h,010h ; 000046DE call dword ptr [0x1000601c]
    DB 0CCh ; 000046E4 int3
    DB 03Bh,00Dh,050h,085h,000h,010h ; 000046E5 cmp ecx, dword ptr [0x10008550]
    DB 075h,001h ; 000046EB jne 0x46ee
    DB 0C3h ; 000046ED ret
    DB 0E9h,0C1h,0FFh,0FFh,0FFh ; 000046EE jmp 0x46b4
    DB 0E8h,006h,0CFh,0FFh,0FFh ; 000046F3 call 0x15fe
    DB 083h,0C0h,008h ; 000046F8 add eax, 8
    DB 0C3h ; 000046FB ret
    DB 06Ah,014h ; 000046FC push 0x14
    DB 068h,0B8h,068h,000h,010h ; 000046FE push 0x100068b8
    DB 0E8h,074h,0DCh,0FFh,0FFh ; 00004703 call 0x237c
    DB 08Bh,07Dh,008h ; 00004708 mov edi, dword ptr [ebp + 8]
    DB 033h,0DBh ; 0000470B xor ebx, ebx
    DB 03Bh,0FBh ; 0000470D cmp edi, ebx
    DB 075h,00Eh ; 0000470F jne 0x471f
    DB 0FFh,075h,00Ch ; 00004711 push dword ptr [ebp + 0xc]
    DB 0E8h,079h,0F5h,0FFh,0FFh ; 00004714 call 0x3c92
    DB 059h ; 00004719 pop ecx
    DB 0E9h,084h,001h,000h,000h ; 0000471A jmp 0x48a3
    DB 08Bh,075h,00Ch ; 0000471F mov esi, dword ptr [ebp + 0xc]
    DB 03Bh,0F3h ; 00004722 cmp esi, ebx
    DB 075h,00Ch ; 00004724 jne 0x4732
    DB 057h ; 00004726 push edi
    DB 0E8h,0A8h,0D1h,0FFh,0FFh ; 00004727 call 0x18d4
    DB 059h ; 0000472C pop ecx
    DB 0E9h,06Fh,001h,000h,000h ; 0000472D jmp 0x48a1
    DB 083h,03Dh,004h,090h,000h,010h,003h ; 00004732 cmp dword ptr [0x10009004], 3
    DB 00Fh,085h,02Eh,001h,000h,000h ; 00004739 jne 0x486d
    DB 089h,05Dh,0E4h ; 0000473F mov dword ptr [ebp - 0x1c], ebx
    DB 083h,0FEh,0E0h ; 00004742 cmp esi, -0x20
    DB 00Fh,087h,0F1h,000h,000h,000h ; 00004745 ja 0x483c
    DB 06Ah,004h ; 0000474B push 4
    DB 0E8h,082h,0E0h,0FFh,0FFh ; 0000474D call 0x27d4
    DB 059h ; 00004752 pop ecx
    DB 089h,05Dh,0FCh ; 00004753 mov dword ptr [ebp - 4], ebx
    DB 057h ; 00004756 push edi
    DB 0E8h,091h,0E8h,0FFh,0FFh ; 00004757 call 0x2fed
    DB 059h ; 0000475C pop ecx
    DB 089h,045h,0E0h ; 0000475D mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C3h ; 00004760 cmp eax, ebx
    DB 00Fh,084h,0A4h,000h,000h,000h ; 00004762 je 0x480c
    DB 03Bh,035h,0BCh,08Dh,000h,010h ; 00004768 cmp esi, dword ptr [0x10008dbc]
    DB 077h,04Ch ; 0000476E ja 0x47bc
    DB 056h ; 00004770 push esi
    DB 057h ; 00004771 push edi
    DB 050h ; 00004772 push eax
    DB 0E8h,075h,0EDh,0FFh,0FFh ; 00004773 call 0x34ed
    DB 083h,0C4h,00Ch ; 00004778 add esp, 0xc
    DB 085h,0C0h ; 0000477B test eax, eax
    DB 074h,005h ; 0000477D je 0x4784
    DB 089h,07Dh,0E4h ; 0000477F mov dword ptr [ebp - 0x1c], edi
    DB 0EBh,038h ; 00004782 jmp 0x47bc
    DB 056h ; 00004784 push esi
    DB 0E8h,042h,0F0h,0FFh,0FFh ; 00004785 call 0x37cc
    DB 059h ; 0000478A pop ecx
    DB 089h,045h,0E4h ; 0000478B mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C3h ; 0000478E cmp eax, ebx
    DB 074h,02Ah ; 00004790 je 0x47bc
    DB 08Bh,047h,0FCh ; 00004792 mov eax, dword ptr [edi - 4]
    DB 048h ; 00004795 dec eax
    DB 089h,045h,0DCh ; 00004796 mov dword ptr [ebp - 0x24], eax
    DB 03Bh,0C6h ; 00004799 cmp eax, esi
    DB 072h,002h ; 0000479B jb 0x479f
    DB 08Bh,0C6h ; 0000479D mov eax, esi
    DB 050h ; 0000479F push eax
    DB 057h ; 000047A0 push edi
    DB 0FFh,075h,0E4h ; 000047A1 push dword ptr [ebp - 0x1c]
    DB 0E8h,097h,0F6h,0FFh,0FFh ; 000047A4 call 0x3e40
    DB 057h ; 000047A9 push edi
    DB 0E8h,03Eh,0E8h,0FFh,0FFh ; 000047AA call 0x2fed
    DB 089h,045h,0E0h ; 000047AF mov dword ptr [ebp - 0x20], eax
    DB 057h ; 000047B2 push edi
    DB 050h ; 000047B3 push eax
    DB 0E8h,05Fh,0E8h,0FFh,0FFh ; 000047B4 call 0x3018
    DB 083h,0C4h,018h ; 000047B9 add esp, 0x18
    DB 039h,05Dh,0E4h ; 000047BC cmp dword ptr [ebp - 0x1c], ebx
    DB 075h,04Bh ; 000047BF jne 0x480c
    DB 03Bh,0F3h ; 000047C1 cmp esi, ebx
    DB 075h,006h ; 000047C3 jne 0x47cb
    DB 033h,0F6h ; 000047C5 xor esi, esi
    DB 046h ; 000047C7 inc esi
    DB 089h,075h,00Ch ; 000047C8 mov dword ptr [ebp + 0xc], esi
    DB 083h,0C6h,00Fh ; 000047CB add esi, 0xf
    DB 083h,0E6h,0F0h ; 000047CE and esi, 0xfffffff0
    DB 089h,075h,00Ch ; 000047D1 mov dword ptr [ebp + 0xc], esi
    DB 056h ; 000047D4 push esi
    DB 053h ; 000047D5 push ebx
    DB 0FFh,035h,000h,090h,000h,010h ; 000047D6 push dword ptr [0x10009000]
    DB 0FFh,015h,04Ch,060h,000h,010h ; 000047DC call dword ptr [0x1000604c]
    DB 089h,045h,0E4h ; 000047E2 mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C3h ; 000047E5 cmp eax, ebx
    DB 074h,023h ; 000047E7 je 0x480c
    DB 08Bh,047h,0FCh ; 000047E9 mov eax, dword ptr [edi - 4]
    DB 048h ; 000047EC dec eax
    DB 089h,045h,0DCh ; 000047ED mov dword ptr [ebp - 0x24], eax
    DB 03Bh,0C6h ; 000047F0 cmp eax, esi
    DB 072h,002h ; 000047F2 jb 0x47f6
    DB 08Bh,0C6h ; 000047F4 mov eax, esi
    DB 050h ; 000047F6 push eax
    DB 057h ; 000047F7 push edi
    DB 0FFh,075h,0E4h ; 000047F8 push dword ptr [ebp - 0x1c]
    DB 0E8h,040h,0F6h,0FFh,0FFh ; 000047FB call 0x3e40
    DB 057h ; 00004800 push edi
    DB 0FFh,075h,0E0h ; 00004801 push dword ptr [ebp - 0x20]
    DB 0E8h,00Fh,0E8h,0FFh,0FFh ; 00004804 call 0x3018
    DB 083h,0C4h,014h ; 00004809 add esp, 0x14
    DB 083h,04Dh,0FCh,0FFh ; 0000480C or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,04Fh,000h,000h,000h ; 00004810 call 0x4864
    DB 039h,05Dh,0E0h ; 00004815 cmp dword ptr [ebp - 0x20], ebx
    DB 075h,022h ; 00004818 jne 0x483c
    DB 03Bh,0F3h ; 0000481A cmp esi, ebx
    DB 075h,003h ; 0000481C jne 0x4821
    DB 033h,0F6h ; 0000481E xor esi, esi
    DB 046h ; 00004820 inc esi
    DB 083h,0C6h,00Fh ; 00004821 add esi, 0xf
    DB 083h,0E6h,0F0h ; 00004824 and esi, 0xfffffff0
    DB 089h,075h,00Ch ; 00004827 mov dword ptr [ebp + 0xc], esi
    DB 056h ; 0000482A push esi
    DB 057h ; 0000482B push edi
    DB 053h ; 0000482C push ebx
    DB 0FFh,035h,000h,090h,000h,010h ; 0000482D push dword ptr [0x10009000]
    DB 0FFh,015h,0A4h,060h,000h,010h ; 00004833 call dword ptr [0x100060a4]
    DB 089h,045h,0E4h ; 00004839 mov dword ptr [ebp - 0x1c], eax
    DB 08Bh,045h,0E4h ; 0000483C mov eax, dword ptr [ebp - 0x1c]
    DB 03Bh,0C3h ; 0000483F cmp eax, ebx
    DB 075h,060h ; 00004841 jne 0x48a3
    DB 039h,01Dh,0ECh,08Bh,000h,010h ; 00004843 cmp dword ptr [0x10008bec], ebx
    DB 074h,058h ; 00004849 je 0x48a3
    DB 056h ; 0000484B push esi
    DB 0E8h,077h,0F2h,0FFh,0FFh ; 0000484C call 0x3ac8
    DB 059h ; 00004851 pop ecx
    DB 085h,0C0h ; 00004852 test eax, eax
    DB 00Fh,085h,0E5h,0FEh,0FFh,0FFh ; 00004854 jne 0x473f
    DB 0EBh,045h ; 0000485A jmp 0x48a1
    DB 033h,0DBh ; 0000485C xor ebx, ebx
    DB 08Bh,075h,00Ch ; 0000485E mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,07Dh,008h ; 00004861 mov edi, dword ptr [ebp + 8]
    DB 06Ah,004h ; 00004864 push 4
    DB 0E8h,0B4h,0DEh,0FFh,0FFh ; 00004866 call 0x271f
    DB 059h ; 0000486B pop ecx
    DB 0C3h ; 0000486C ret
    DB 033h,0C0h ; 0000486D xor eax, eax
    DB 083h,0FEh,0E0h ; 0000486F cmp esi, -0x20
    DB 077h,016h ; 00004872 ja 0x488a
    DB 03Bh,0F3h ; 00004874 cmp esi, ebx
    DB 075h,003h ; 00004876 jne 0x487b
    DB 033h,0F6h ; 00004878 xor esi, esi
    DB 046h ; 0000487A inc esi
    DB 056h ; 0000487B push esi
    DB 057h ; 0000487C push edi
    DB 053h ; 0000487D push ebx
    DB 0FFh,035h,000h,090h,000h,010h ; 0000487E push dword ptr [0x10009000]
    DB 0FFh,015h,0A4h,060h,000h,010h ; 00004884 call dword ptr [0x100060a4]
    DB 03Bh,0C3h ; 0000488A cmp eax, ebx
    DB 075h,015h ; 0000488C jne 0x48a3
    DB 039h,01Dh,0ECh,08Bh,000h,010h ; 0000488E cmp dword ptr [0x10008bec], ebx
    DB 074h,00Dh ; 00004894 je 0x48a3
    DB 056h ; 00004896 push esi
    DB 0E8h,02Ch,0F2h,0FFh,0FFh ; 00004897 call 0x3ac8
    DB 059h ; 0000489C pop ecx
    DB 085h,0C0h ; 0000489D test eax, eax
    DB 075h,0CCh ; 0000489F jne 0x486d
    DB 033h,0C0h ; 000048A1 xor eax, eax
    DB 0E8h,00Fh,0DBh,0FFh,0FFh ; 000048A3 call 0x23b7
    DB 0C3h ; 000048A8 ret
    DB 06Ah,010h ; 000048A9 push 0x10
    DB 068h,0C8h,068h,000h,010h ; 000048AB push 0x100068c8
    DB 0E8h,0C7h,0DAh,0FFh,0FFh ; 000048B0 call 0x237c
    DB 083h,03Dh,004h,090h,000h,010h,003h ; 000048B5 cmp dword ptr [0x10009004], 3
    DB 075h,03Ah ; 000048BC jne 0x48f8
    DB 06Ah,004h ; 000048BE push 4
    DB 0E8h,00Fh,0DFh,0FFh,0FFh ; 000048C0 call 0x27d4
    DB 059h ; 000048C5 pop ecx
    DB 083h,065h,0FCh,000h ; 000048C6 and dword ptr [ebp - 4], 0
    DB 08Bh,075h,008h ; 000048CA mov esi, dword ptr [ebp + 8]
    DB 056h ; 000048CD push esi
    DB 0E8h,01Ah,0E7h,0FFh,0FFh ; 000048CE call 0x2fed
    DB 059h ; 000048D3 pop ecx
    DB 089h,045h,0E0h ; 000048D4 mov dword ptr [ebp - 0x20], eax
    DB 085h,0C0h ; 000048D7 test eax, eax
    DB 074h,00Bh ; 000048D9 je 0x48e6
    DB 08Bh,076h,0FCh ; 000048DB mov esi, dword ptr [esi - 4]
    DB 083h,0EEh,009h ; 000048DE sub esi, 9
    DB 089h,075h,0E4h ; 000048E1 mov dword ptr [ebp - 0x1c], esi
    DB 0EBh,003h ; 000048E4 jmp 0x48e9
    DB 08Bh,075h,0E4h ; 000048E6 mov esi, dword ptr [ebp - 0x1c]
    DB 083h,04Dh,0FCh,0FFh ; 000048E9 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,024h,000h,000h,000h ; 000048ED call 0x4916
    DB 083h,07Dh,0E0h,000h ; 000048F2 cmp dword ptr [ebp - 0x20], 0
    DB 075h,013h ; 000048F6 jne 0x490b
    DB 0FFh,075h,008h ; 000048F8 push dword ptr [ebp + 8]
    DB 06Ah,000h ; 000048FB push 0
    DB 0FFh,035h,000h,090h,000h,010h ; 000048FD push dword ptr [0x10009000]
    DB 0FFh,015h,0BCh,060h,000h,010h ; 00004903 call dword ptr [0x100060bc]
    DB 08Bh,0F0h ; 00004909 mov esi, eax
    DB 08Bh,0C6h ; 0000490B mov eax, esi
    DB 0E8h,0A5h,0DAh,0FFh,0FFh ; 0000490D call 0x23b7
    DB 0C3h ; 00004912 ret
    DB 08Bh,075h,0E4h ; 00004913 mov esi, dword ptr [ebp - 0x1c]
    DB 06Ah,004h ; 00004916 push 4
    DB 0E8h,002h,0DEh,0FFh,0FFh ; 00004918 call 0x271f
    DB 059h ; 0000491D pop ecx
    DB 0C3h ; 0000491E ret
    DB 056h ; 0000491F push esi
    DB 08Bh,074h,024h,008h ; 00004920 mov esi, dword ptr [esp + 8]
    DB 085h,0F6h ; 00004924 test esi, esi
    DB 00Fh,084h,081h,001h,000h,000h ; 00004926 je 0x4aad
    DB 0FFh,076h,004h ; 0000492C push dword ptr [esi + 4]
    DB 0E8h,0A0h,0CFh,0FFh,0FFh ; 0000492F call 0x18d4
    DB 0FFh,076h,008h ; 00004934 push dword ptr [esi + 8]
    DB 0E8h,098h,0CFh,0FFh,0FFh ; 00004937 call 0x18d4
    DB 0FFh,076h,00Ch ; 0000493C push dword ptr [esi + 0xc]
    DB 0E8h,090h,0CFh,0FFh,0FFh ; 0000493F call 0x18d4
    DB 0FFh,076h,010h ; 00004944 push dword ptr [esi + 0x10]
    DB 0E8h,088h,0CFh,0FFh,0FFh ; 00004947 call 0x18d4
    DB 0FFh,076h,014h ; 0000494C push dword ptr [esi + 0x14]
    DB 0E8h,080h,0CFh,0FFh,0FFh ; 0000494F call 0x18d4
    DB 0FFh,076h,018h ; 00004954 push dword ptr [esi + 0x18]
    DB 0E8h,078h,0CFh,0FFh,0FFh ; 00004957 call 0x18d4
    DB 0FFh,036h ; 0000495C push dword ptr [esi]
    DB 0E8h,071h,0CFh,0FFh,0FFh ; 0000495E call 0x18d4
    DB 0FFh,076h,020h ; 00004963 push dword ptr [esi + 0x20]
    DB 0E8h,069h,0CFh,0FFh,0FFh ; 00004966 call 0x18d4
    DB 0FFh,076h,024h ; 0000496B push dword ptr [esi + 0x24]
    DB 0E8h,061h,0CFh,0FFh,0FFh ; 0000496E call 0x18d4
    DB 0FFh,076h,028h ; 00004973 push dword ptr [esi + 0x28]
    DB 0E8h,059h,0CFh,0FFh,0FFh ; 00004976 call 0x18d4
    DB 0FFh,076h,02Ch ; 0000497B push dword ptr [esi + 0x2c]
    DB 0E8h,051h,0CFh,0FFh,0FFh ; 0000497E call 0x18d4
    DB 0FFh,076h,030h ; 00004983 push dword ptr [esi + 0x30]
    DB 0E8h,049h,0CFh,0FFh,0FFh ; 00004986 call 0x18d4
    DB 0FFh,076h,034h ; 0000498B push dword ptr [esi + 0x34]
    DB 0E8h,041h,0CFh,0FFh,0FFh ; 0000498E call 0x18d4
    DB 0FFh,076h,01Ch ; 00004993 push dword ptr [esi + 0x1c]
    DB 0E8h,039h,0CFh,0FFh,0FFh ; 00004996 call 0x18d4
    DB 0FFh,076h,038h ; 0000499B push dword ptr [esi + 0x38]
    DB 0E8h,031h,0CFh,0FFh,0FFh ; 0000499E call 0x18d4
    DB 0FFh,076h,03Ch ; 000049A3 push dword ptr [esi + 0x3c]
    DB 0E8h,029h,0CFh,0FFh,0FFh ; 000049A6 call 0x18d4
    DB 083h,0C4h,040h ; 000049AB add esp, 0x40
    DB 0FFh,076h,040h ; 000049AE push dword ptr [esi + 0x40]
    DB 0E8h,01Eh,0CFh,0FFh,0FFh ; 000049B1 call 0x18d4
    DB 0FFh,076h,044h ; 000049B6 push dword ptr [esi + 0x44]
    DB 0E8h,016h,0CFh,0FFh,0FFh ; 000049B9 call 0x18d4
    DB 0FFh,076h,048h ; 000049BE push dword ptr [esi + 0x48]
    DB 0E8h,00Eh,0CFh,0FFh,0FFh ; 000049C1 call 0x18d4
    DB 0FFh,076h,04Ch ; 000049C6 push dword ptr [esi + 0x4c]
    DB 0E8h,006h,0CFh,0FFh,0FFh ; 000049C9 call 0x18d4
    DB 0FFh,076h,050h ; 000049CE push dword ptr [esi + 0x50]
    DB 0E8h,0FEh,0CEh,0FFh,0FFh ; 000049D1 call 0x18d4
    DB 0FFh,076h,054h ; 000049D6 push dword ptr [esi + 0x54]
    DB 0E8h,0F6h,0CEh,0FFh,0FFh ; 000049D9 call 0x18d4
    DB 0FFh,076h,058h ; 000049DE push dword ptr [esi + 0x58]
    DB 0E8h,0EEh,0CEh,0FFh,0FFh ; 000049E1 call 0x18d4
    DB 0FFh,076h,05Ch ; 000049E6 push dword ptr [esi + 0x5c]
    DB 0E8h,0E6h,0CEh,0FFh,0FFh ; 000049E9 call 0x18d4
    DB 0FFh,076h,060h ; 000049EE push dword ptr [esi + 0x60]
    DB 0E8h,0DEh,0CEh,0FFh,0FFh ; 000049F1 call 0x18d4
    DB 0FFh,076h,064h ; 000049F6 push dword ptr [esi + 0x64]
    DB 0E8h,0D6h,0CEh,0FFh,0FFh ; 000049F9 call 0x18d4
    DB 0FFh,076h,068h ; 000049FE push dword ptr [esi + 0x68]
    DB 0E8h,0CEh,0CEh,0FFh,0FFh ; 00004A01 call 0x18d4
    DB 0FFh,076h,06Ch ; 00004A06 push dword ptr [esi + 0x6c]
    DB 0E8h,0C6h,0CEh,0FFh,0FFh ; 00004A09 call 0x18d4
    DB 0FFh,076h,070h ; 00004A0E push dword ptr [esi + 0x70]
    DB 0E8h,0BEh,0CEh,0FFh,0FFh ; 00004A11 call 0x18d4
    DB 0FFh,076h,074h ; 00004A16 push dword ptr [esi + 0x74]
    DB 0E8h,0B6h,0CEh,0FFh,0FFh ; 00004A19 call 0x18d4
    DB 0FFh,076h,078h ; 00004A1E push dword ptr [esi + 0x78]
    DB 0E8h,0AEh,0CEh,0FFh,0FFh ; 00004A21 call 0x18d4
    DB 0FFh,076h,07Ch ; 00004A26 push dword ptr [esi + 0x7c]
    DB 0E8h,0A6h,0CEh,0FFh,0FFh ; 00004A29 call 0x18d4
    DB 083h,0C4h,040h ; 00004A2E add esp, 0x40
    DB 0FFh,0B6h,080h,000h,000h,000h ; 00004A31 push dword ptr [esi + 0x80]
    DB 0E8h,098h,0CEh,0FFh,0FFh ; 00004A37 call 0x18d4
    DB 0FFh,0B6h,084h,000h,000h,000h ; 00004A3C push dword ptr [esi + 0x84]
    DB 0E8h,08Dh,0CEh,0FFh,0FFh ; 00004A42 call 0x18d4
    DB 0FFh,0B6h,088h,000h,000h,000h ; 00004A47 push dword ptr [esi + 0x88]
    DB 0E8h,082h,0CEh,0FFh,0FFh ; 00004A4D call 0x18d4
    DB 0FFh,0B6h,08Ch,000h,000h,000h ; 00004A52 push dword ptr [esi + 0x8c]
    DB 0E8h,077h,0CEh,0FFh,0FFh ; 00004A58 call 0x18d4
    DB 0FFh,0B6h,090h,000h,000h,000h ; 00004A5D push dword ptr [esi + 0x90]
    DB 0E8h,06Ch,0CEh,0FFh,0FFh ; 00004A63 call 0x18d4
    DB 0FFh,0B6h,094h,000h,000h,000h ; 00004A68 push dword ptr [esi + 0x94]
    DB 0E8h,061h,0CEh,0FFh,0FFh ; 00004A6E call 0x18d4
    DB 0FFh,0B6h,098h,000h,000h,000h ; 00004A73 push dword ptr [esi + 0x98]
    DB 0E8h,056h,0CEh,0FFh,0FFh ; 00004A79 call 0x18d4
    DB 0FFh,0B6h,09Ch,000h,000h,000h ; 00004A7E push dword ptr [esi + 0x9c]
    DB 0E8h,04Bh,0CEh,0FFh,0FFh ; 00004A84 call 0x18d4
    DB 0FFh,0B6h,0A0h,000h,000h,000h ; 00004A89 push dword ptr [esi + 0xa0]
    DB 0E8h,040h,0CEh,0FFh,0FFh ; 00004A8F call 0x18d4
    DB 0FFh,0B6h,0A4h,000h,000h,000h ; 00004A94 push dword ptr [esi + 0xa4]
    DB 0E8h,035h,0CEh,0FFh,0FFh ; 00004A9A call 0x18d4
    DB 0FFh,0B6h,0A8h,000h,000h,000h ; 00004A9F push dword ptr [esi + 0xa8]
    DB 0E8h,02Ah,0CEh,0FFh,0FFh ; 00004AA5 call 0x18d4
    DB 083h,0C4h,02Ch ; 00004AAA add esp, 0x2c
    DB 05Eh ; 00004AAD pop esi
    DB 0C3h ; 00004AAE ret
    DB 056h ; 00004AAF push esi
    DB 08Bh,074h,024h,008h ; 00004AB0 mov esi, dword ptr [esp + 8]
    DB 085h,0F6h ; 00004AB4 test esi, esi
    DB 074h,054h ; 00004AB6 je 0x4b0c
    DB 08Bh,006h ; 00004AB8 mov eax, dword ptr [esi]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004ABA mov ecx, dword ptr [0x100087bc]
    DB 03Bh,001h ; 00004AC0 cmp eax, dword ptr [ecx]
    DB 074h,00Fh ; 00004AC2 je 0x4ad3
    DB 03Bh,005h,08Ch,087h,000h,010h ; 00004AC4 cmp eax, dword ptr [0x1000878c]
    DB 074h,007h ; 00004ACA je 0x4ad3
    DB 050h ; 00004ACC push eax
    DB 0E8h,002h,0CEh,0FFh,0FFh ; 00004ACD call 0x18d4
    DB 059h ; 00004AD2 pop ecx
    DB 08Bh,046h,004h ; 00004AD3 mov eax, dword ptr [esi + 4]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004AD6 mov ecx, dword ptr [0x100087bc]
    DB 03Bh,041h,004h ; 00004ADC cmp eax, dword ptr [ecx + 4]
    DB 074h,00Fh ; 00004ADF je 0x4af0
    DB 03Bh,005h,090h,087h,000h,010h ; 00004AE1 cmp eax, dword ptr [0x10008790]
    DB 074h,007h ; 00004AE7 je 0x4af0
    DB 050h ; 00004AE9 push eax
    DB 0E8h,0E5h,0CDh,0FFh,0FFh ; 00004AEA call 0x18d4
    DB 059h ; 00004AEF pop ecx
    DB 08Bh,076h,008h ; 00004AF0 mov esi, dword ptr [esi + 8]
    DB 0A1h,0BCh,087h,000h,010h ; 00004AF3 mov eax, dword ptr [0x100087bc]
    DB 03Bh,070h,008h ; 00004AF8 cmp esi, dword ptr [eax + 8]
    DB 074h,00Fh ; 00004AFB je 0x4b0c
    DB 03Bh,035h,094h,087h,000h,010h ; 00004AFD cmp esi, dword ptr [0x10008794]
    DB 074h,007h ; 00004B03 je 0x4b0c
    DB 056h ; 00004B05 push esi
    DB 0E8h,0C9h,0CDh,0FFh,0FFh ; 00004B06 call 0x18d4
    DB 059h ; 00004B0B pop ecx
    DB 05Eh ; 00004B0C pop esi
    DB 0C3h ; 00004B0D ret
    DB 056h ; 00004B0E push esi
    DB 08Bh,074h,024h,008h ; 00004B0F mov esi, dword ptr [esp + 8]
    DB 085h,0F6h ; 00004B13 test esi, esi
    DB 00Fh,084h,0CAh,000h,000h,000h ; 00004B15 je 0x4be5
    DB 08Bh,046h,00Ch ; 00004B1B mov eax, dword ptr [esi + 0xc]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004B1E mov ecx, dword ptr [0x100087bc]
    DB 03Bh,041h,00Ch ; 00004B24 cmp eax, dword ptr [ecx + 0xc]
    DB 074h,00Fh ; 00004B27 je 0x4b38
    DB 03Bh,005h,098h,087h,000h,010h ; 00004B29 cmp eax, dword ptr [0x10008798]
    DB 074h,007h ; 00004B2F je 0x4b38
    DB 050h ; 00004B31 push eax
    DB 0E8h,09Dh,0CDh,0FFh,0FFh ; 00004B32 call 0x18d4
    DB 059h ; 00004B37 pop ecx
    DB 08Bh,046h,010h ; 00004B38 mov eax, dword ptr [esi + 0x10]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004B3B mov ecx, dword ptr [0x100087bc]
    DB 03Bh,041h,010h ; 00004B41 cmp eax, dword ptr [ecx + 0x10]
    DB 074h,00Fh ; 00004B44 je 0x4b55
    DB 03Bh,005h,09Ch,087h,000h,010h ; 00004B46 cmp eax, dword ptr [0x1000879c]
    DB 074h,007h ; 00004B4C je 0x4b55
    DB 050h ; 00004B4E push eax
    DB 0E8h,080h,0CDh,0FFh,0FFh ; 00004B4F call 0x18d4
    DB 059h ; 00004B54 pop ecx
    DB 08Bh,046h,014h ; 00004B55 mov eax, dword ptr [esi + 0x14]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004B58 mov ecx, dword ptr [0x100087bc]
    DB 03Bh,041h,014h ; 00004B5E cmp eax, dword ptr [ecx + 0x14]
    DB 074h,00Fh ; 00004B61 je 0x4b72
    DB 03Bh,005h,0A0h,087h,000h,010h ; 00004B63 cmp eax, dword ptr [0x100087a0]
    DB 074h,007h ; 00004B69 je 0x4b72
    DB 050h ; 00004B6B push eax
    DB 0E8h,063h,0CDh,0FFh,0FFh ; 00004B6C call 0x18d4
    DB 059h ; 00004B71 pop ecx
    DB 08Bh,046h,018h ; 00004B72 mov eax, dword ptr [esi + 0x18]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004B75 mov ecx, dword ptr [0x100087bc]
    DB 03Bh,041h,018h ; 00004B7B cmp eax, dword ptr [ecx + 0x18]
    DB 074h,00Fh ; 00004B7E je 0x4b8f
    DB 03Bh,005h,0A4h,087h,000h,010h ; 00004B80 cmp eax, dword ptr [0x100087a4]
    DB 074h,007h ; 00004B86 je 0x4b8f
    DB 050h ; 00004B88 push eax
    DB 0E8h,046h,0CDh,0FFh,0FFh ; 00004B89 call 0x18d4
    DB 059h ; 00004B8E pop ecx
    DB 08Bh,046h,01Ch ; 00004B8F mov eax, dword ptr [esi + 0x1c]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004B92 mov ecx, dword ptr [0x100087bc]
    DB 03Bh,041h,01Ch ; 00004B98 cmp eax, dword ptr [ecx + 0x1c]
    DB 074h,00Fh ; 00004B9B je 0x4bac
    DB 03Bh,005h,0A8h,087h,000h,010h ; 00004B9D cmp eax, dword ptr [0x100087a8]
    DB 074h,007h ; 00004BA3 je 0x4bac
    DB 050h ; 00004BA5 push eax
    DB 0E8h,029h,0CDh,0FFh,0FFh ; 00004BA6 call 0x18d4
    DB 059h ; 00004BAB pop ecx
    DB 08Bh,046h,020h ; 00004BAC mov eax, dword ptr [esi + 0x20]
    DB 08Bh,00Dh,0BCh,087h,000h,010h ; 00004BAF mov ecx, dword ptr [0x100087bc]
    DB 03Bh,041h,020h ; 00004BB5 cmp eax, dword ptr [ecx + 0x20]
    DB 074h,00Fh ; 00004BB8 je 0x4bc9
    DB 03Bh,005h,0ACh,087h,000h,010h ; 00004BBA cmp eax, dword ptr [0x100087ac]
    DB 074h,007h ; 00004BC0 je 0x4bc9
    DB 050h ; 00004BC2 push eax
    DB 0E8h,00Ch,0CDh,0FFh,0FFh ; 00004BC3 call 0x18d4
    DB 059h ; 00004BC8 pop ecx
    DB 08Bh,076h,024h ; 00004BC9 mov esi, dword ptr [esi + 0x24]
    DB 0A1h,0BCh,087h,000h,010h ; 00004BCC mov eax, dword ptr [0x100087bc]
    DB 03Bh,070h,024h ; 00004BD1 cmp esi, dword ptr [eax + 0x24]
    DB 074h,00Fh ; 00004BD4 je 0x4be5
    DB 03Bh,035h,0B0h,087h,000h,010h ; 00004BD6 cmp esi, dword ptr [0x100087b0]
    DB 074h,007h ; 00004BDC je 0x4be5
    DB 056h ; 00004BDE push esi
    DB 0E8h,0F0h,0CCh,0FFh,0FFh ; 00004BDF call 0x18d4
    DB 059h ; 00004BE4 pop ecx
    DB 05Eh ; 00004BE5 pop esi
    DB 0C3h ; 00004BE6 ret
    DB 0CCh ; 00004BE7 int3
    DB 0CCh ; 00004BE8 int3
    DB 0CCh ; 00004BE9 int3
    DB 0CCh ; 00004BEA int3
    DB 0CCh ; 00004BEB int3
    DB 0CCh ; 00004BEC int3
    DB 0CCh ; 00004BED int3
    DB 0CCh ; 00004BEE int3
    DB 0CCh ; 00004BEF int3
    DB 055h ; 00004BF0 push ebp
    DB 08Bh,0ECh ; 00004BF1 mov ebp, esp
    DB 056h ; 00004BF3 push esi
    DB 033h,0C0h ; 00004BF4 xor eax, eax
    DB 050h ; 00004BF6 push eax
    DB 050h ; 00004BF7 push eax
    DB 050h ; 00004BF8 push eax
    DB 050h ; 00004BF9 push eax
    DB 050h ; 00004BFA push eax
    DB 050h ; 00004BFB push eax
    DB 050h ; 00004BFC push eax
    DB 050h ; 00004BFD push eax
    DB 08Bh,055h,00Ch ; 00004BFE mov edx, dword ptr [ebp + 0xc]
    DB 08Dh,049h,000h ; 00004C01 lea ecx, [ecx]
    DB 08Ah,002h ; 00004C04 mov al, byte ptr [edx]
    DB 00Ah,0C0h ; 00004C06 or al, al
    DB 074h,009h ; 00004C08 je 0x4c13
    DB 083h,0C2h,001h ; 00004C0A add edx, 1
    DB 00Fh,0ABh,004h,024h ; 00004C0D bts dword ptr [esp], eax
    DB 0EBh,0F1h ; 00004C11 jmp 0x4c04
    DB 08Bh,075h,008h ; 00004C13 mov esi, dword ptr [ebp + 8]
    DB 083h,0C9h,0FFh ; 00004C16 or ecx, 0xffffffff
    DB 08Dh,049h,000h ; 00004C19 lea ecx, [ecx]
    DB 083h,0C1h,001h ; 00004C1C add ecx, 1
    DB 08Ah,006h ; 00004C1F mov al, byte ptr [esi]
    DB 00Ah,0C0h ; 00004C21 or al, al
    DB 074h,009h ; 00004C23 je 0x4c2e
    DB 083h,0C6h,001h ; 00004C25 add esi, 1
    DB 00Fh,0A3h,004h,024h ; 00004C28 bt dword ptr [esp], eax
    DB 073h,0EEh ; 00004C2C jae 0x4c1c
    DB 08Bh,0C1h ; 00004C2E mov eax, ecx
    DB 083h,0C4h,020h ; 00004C30 add esp, 0x20
    DB 05Eh ; 00004C33 pop esi
    DB 0C9h ; 00004C34 leave
    DB 0C3h ; 00004C35 ret
    DB 0CCh ; 00004C36 int3
    DB 0CCh ; 00004C37 int3
    DB 0CCh ; 00004C38 int3
    DB 0CCh ; 00004C39 int3
    DB 0CCh ; 00004C3A int3
    DB 0CCh ; 00004C3B int3
    DB 0CCh ; 00004C3C int3
    DB 0CCh ; 00004C3D int3
    DB 0CCh ; 00004C3E int3
    DB 0CCh ; 00004C3F int3
    DB 08Bh,054h,024h,004h ; 00004C40 mov edx, dword ptr [esp + 4]
    DB 08Bh,04Ch,024h,008h ; 00004C44 mov ecx, dword ptr [esp + 8]
    DB 0F7h,0C2h,003h,000h,000h,000h ; 00004C48 test edx, 3
    DB 075h,03Ch ; 00004C4E jne 0x4c8c
    DB 08Bh,002h ; 00004C50 mov eax, dword ptr [edx]
    DB 03Ah,001h ; 00004C52 cmp al, byte ptr [ecx]
    DB 075h,02Eh ; 00004C54 jne 0x4c84
    DB 00Ah,0C0h ; 00004C56 or al, al
    DB 074h,026h ; 00004C58 je 0x4c80
    DB 03Ah,061h,001h ; 00004C5A cmp ah, byte ptr [ecx + 1]
    DB 075h,025h ; 00004C5D jne 0x4c84
    DB 00Ah,0E4h ; 00004C5F or ah, ah
    DB 074h,01Dh ; 00004C61 je 0x4c80
    DB 0C1h,0E8h,010h ; 00004C63 shr eax, 0x10
    DB 03Ah,041h,002h ; 00004C66 cmp al, byte ptr [ecx + 2]
    DB 075h,019h ; 00004C69 jne 0x4c84
    DB 00Ah,0C0h ; 00004C6B or al, al
    DB 074h,011h ; 00004C6D je 0x4c80
    DB 03Ah,061h,003h ; 00004C6F cmp ah, byte ptr [ecx + 3]
    DB 075h,010h ; 00004C72 jne 0x4c84
    DB 083h,0C1h,004h ; 00004C74 add ecx, 4
    DB 083h,0C2h,004h ; 00004C77 add edx, 4
    DB 00Ah,0E4h ; 00004C7A or ah, ah
    DB 075h,0D2h ; 00004C7C jne 0x4c50
    DB 08Bh,0FFh ; 00004C7E mov edi, edi
    DB 033h,0C0h ; 00004C80 xor eax, eax
    DB 0C3h ; 00004C82 ret
    DB 090h ; 00004C83 nop
    DB 01Bh,0C0h ; 00004C84 sbb eax, eax
    DB 0D1h,0E0h ; 00004C86 shl eax, 1
    DB 083h,0C0h,001h ; 00004C88 add eax, 1
    DB 0C3h ; 00004C8B ret
    DB 0F7h,0C2h,001h,000h,000h,000h ; 00004C8C test edx, 1
    DB 074h,018h ; 00004C92 je 0x4cac
    DB 08Ah,002h ; 00004C94 mov al, byte ptr [edx]
    DB 083h,0C2h,001h ; 00004C96 add edx, 1
    DB 03Ah,001h ; 00004C99 cmp al, byte ptr [ecx]
    DB 075h,0E7h ; 00004C9B jne 0x4c84
    DB 083h,0C1h,001h ; 00004C9D add ecx, 1
    DB 00Ah,0C0h ; 00004CA0 or al, al
    DB 074h,0DCh ; 00004CA2 je 0x4c80
    DB 0F7h,0C2h,002h,000h,000h,000h ; 00004CA4 test edx, 2
    DB 074h,0A4h ; 00004CAA je 0x4c50
    DB 066h,08Bh,002h ; 00004CAC mov ax, word ptr [edx]
    DB 083h,0C2h,002h ; 00004CAF add edx, 2
    DB 03Ah,001h ; 00004CB2 cmp al, byte ptr [ecx]
    DB 075h,0CEh ; 00004CB4 jne 0x4c84
    DB 00Ah,0C0h ; 00004CB6 or al, al
    DB 074h,0C6h ; 00004CB8 je 0x4c80
    DB 03Ah,061h,001h ; 00004CBA cmp ah, byte ptr [ecx + 1]
    DB 075h,0C5h ; 00004CBD jne 0x4c84
    DB 00Ah,0E4h ; 00004CBF or ah, ah
    DB 074h,0BDh ; 00004CC1 je 0x4c80
    DB 083h,0C1h,002h ; 00004CC3 add ecx, 2
    DB 0EBh,088h ; 00004CC6 jmp 0x4c50
    DB 0CCh ; 00004CC8 int3
    DB 0CCh ; 00004CC9 int3
    DB 0CCh ; 00004CCA int3
    DB 0CCh ; 00004CCB int3
    DB 0CCh ; 00004CCC int3
    DB 0CCh ; 00004CCD int3
    DB 0CCh ; 00004CCE int3
    DB 0CCh ; 00004CCF int3
    DB 08Bh,044h,024h,00Ch ; 00004CD0 mov eax, dword ptr [esp + 0xc]
    DB 085h,0C0h ; 00004CD4 test eax, eax
    DB 074h,04Ah ; 00004CD6 je 0x4d22
    DB 08Bh,054h,024h,004h ; 00004CD8 mov edx, dword ptr [esp + 4]
    DB 056h ; 00004CDC push esi
    DB 057h ; 00004CDD push edi
    DB 08Bh,0F2h ; 00004CDE mov esi, edx
    DB 08Bh,07Ch,024h,010h ; 00004CE0 mov edi, dword ptr [esp + 0x10]
    DB 00Bh,0D7h ; 00004CE4 or edx, edi
    DB 083h,0E2h,003h ; 00004CE6 and edx, 3
    DB 074h,038h ; 00004CE9 je 0x4d23
    DB 0A9h,001h,000h,000h,000h ; 00004CEB test eax, 1
    DB 074h,011h ; 00004CF0 je 0x4d03
    DB 08Ah,00Eh ; 00004CF2 mov cl, byte ptr [esi]
    DB 03Ah,00Fh ; 00004CF4 cmp cl, byte ptr [edi]
    DB 075h,058h ; 00004CF6 jne 0x4d50
    DB 083h,0C6h,001h ; 00004CF8 add esi, 1
    DB 083h,0C7h,001h ; 00004CFB add edi, 1
    DB 083h,0E8h,001h ; 00004CFE sub eax, 1
    DB 074h,01Dh ; 00004D01 je 0x4d20
    DB 08Ah,00Eh ; 00004D03 mov cl, byte ptr [esi]
    DB 08Ah,017h ; 00004D05 mov dl, byte ptr [edi]
    DB 038h,0D1h ; 00004D07 cmp cl, dl
    DB 075h,045h ; 00004D09 jne 0x4d50
    DB 08Ah,04Eh,001h ; 00004D0B mov cl, byte ptr [esi + 1]
    DB 08Ah,057h,001h ; 00004D0E mov dl, byte ptr [edi + 1]
    DB 038h,0D1h ; 00004D11 cmp cl, dl
    DB 075h,03Bh ; 00004D13 jne 0x4d50
    DB 083h,0C7h,002h ; 00004D15 add edi, 2
    DB 083h,0C6h,002h ; 00004D18 add esi, 2
    DB 083h,0E8h,002h ; 00004D1B sub eax, 2
    DB 075h,0E3h ; 00004D1E jne 0x4d03
    DB 05Fh ; 00004D20 pop edi
    DB 05Eh ; 00004D21 pop esi
    DB 0C3h ; 00004D22 ret
    DB 08Bh,0C8h ; 00004D23 mov ecx, eax
    DB 083h,0E0h,003h ; 00004D25 and eax, 3
    DB 0C1h,0E9h,002h ; 00004D28 shr ecx, 2
    DB 074h,02Bh ; 00004D2B je 0x4d58
    DB 0F3h,0A7h ; 00004D2D repe cmpsd dword ptr [esi], dword ptr es:[edi]
    DB 074h,027h ; 00004D2F je 0x4d58
    DB 08Bh,04Eh,0FCh ; 00004D31 mov ecx, dword ptr [esi - 4]
    DB 08Bh,057h,0FCh ; 00004D34 mov edx, dword ptr [edi - 4]
    DB 038h,0D1h ; 00004D37 cmp cl, dl
    DB 075h,010h ; 00004D39 jne 0x4d4b
    DB 038h,0F5h ; 00004D3B cmp ch, dh
    DB 075h,00Ch ; 00004D3D jne 0x4d4b
    DB 0C1h,0E9h,010h ; 00004D3F shr ecx, 0x10
    DB 0C1h,0EAh,010h ; 00004D42 shr edx, 0x10
    DB 038h,0D1h ; 00004D45 cmp cl, dl
    DB 075h,002h ; 00004D47 jne 0x4d4b
    DB 038h,0F5h ; 00004D49 cmp ch, dh
    DB 0B8h,000h,000h,000h,000h ; 00004D4B mov eax, 0
    DB 01Bh,0C0h ; 00004D50 sbb eax, eax
    DB 05Fh ; 00004D52 pop edi
    DB 083h,0D8h,0FFh ; 00004D53 sbb eax, -1
    DB 05Eh ; 00004D56 pop esi
    DB 0C3h ; 00004D57 ret
    DB 085h,0C0h ; 00004D58 test eax, eax
    DB 074h,0C4h ; 00004D5A je 0x4d20
    DB 08Bh,016h ; 00004D5C mov edx, dword ptr [esi]
    DB 08Bh,00Fh ; 00004D5E mov ecx, dword ptr [edi]
    DB 038h,0CAh ; 00004D60 cmp dl, cl
    DB 075h,0E7h ; 00004D62 jne 0x4d4b
    DB 083h,0E8h,001h ; 00004D64 sub eax, 1
    DB 074h,01Ch ; 00004D67 je 0x4d85
    DB 038h,0EEh ; 00004D69 cmp dh, ch
    DB 075h,0DEh ; 00004D6B jne 0x4d4b
    DB 083h,0E8h,001h ; 00004D6D sub eax, 1
    DB 074h,013h ; 00004D70 je 0x4d85
    DB 081h,0E1h,000h,000h,0FFh,000h ; 00004D72 and ecx, 0xff0000
    DB 081h,0E2h,000h,000h,0FFh,000h ; 00004D78 and edx, 0xff0000
    DB 03Bh,0D1h ; 00004D7E cmp edx, ecx
    DB 075h,0C9h ; 00004D80 jne 0x4d4b
    DB 083h,0E8h,001h ; 00004D82 sub eax, 1
    DB 05Fh ; 00004D85 pop edi
    DB 05Eh ; 00004D86 pop esi
    DB 0C3h ; 00004D87 ret
    DB 06Ah,01Ch ; 00004D88 push 0x1c
    DB 068h,008h,06Fh,000h,010h ; 00004D8A push 0x10006f08
    DB 0E8h,0E8h,0D5h,0FFh,0FFh ; 00004D8F call 0x237c
    DB 033h,0F6h ; 00004D94 xor esi, esi
    DB 039h,035h,0A8h,08Ch,000h,010h ; 00004D96 cmp dword ptr [0x10008ca8], esi
    DB 075h,035h ; 00004D9C jne 0x4dd3
    DB 08Dh,045h,0E4h ; 00004D9E lea eax, [ebp - 0x1c]
    DB 050h ; 00004DA1 push eax
    DB 033h,0FFh ; 00004DA2 xor edi, edi
    DB 047h ; 00004DA4 inc edi
    DB 057h ; 00004DA5 push edi
    DB 068h,004h,06Fh,000h,010h ; 00004DA6 push 0x10006f04
    DB 057h ; 00004DAB push edi
    DB 0FFh,015h,0CCh,060h,000h,010h ; 00004DAC call dword ptr [0x100060cc]
    DB 085h,0C0h ; 00004DB2 test eax, eax
    DB 074h,008h ; 00004DB4 je 0x4dbe
    DB 089h,03Dh,0A8h,08Ch,000h,010h ; 00004DB6 mov dword ptr [0x10008ca8], edi
    DB 0EBh,015h ; 00004DBC jmp 0x4dd3
    DB 0FFh,015h,038h,060h,000h,010h ; 00004DBE call dword ptr [0x10006038]
    DB 083h,0F8h,078h ; 00004DC4 cmp eax, 0x78
    DB 075h,00Ah ; 00004DC7 jne 0x4dd3
    DB 0C7h,005h,0A8h,08Ch,000h,010h,002h,000h,000h,000h ; 00004DC9 mov dword ptr [0x10008ca8], 2
    DB 0A1h,0A8h,08Ch,000h,010h ; 00004DD3 mov eax, dword ptr [0x10008ca8]
    DB 083h,0F8h,002h ; 00004DD8 cmp eax, 2
    DB 00Fh,084h,0EAh,000h,000h,000h ; 00004DDB je 0x4ecb
    DB 03Bh,0C6h ; 00004DE1 cmp eax, esi
    DB 00Fh,084h,0E2h,000h,000h,000h ; 00004DE3 je 0x4ecb
    DB 083h,0F8h,001h ; 00004DE9 cmp eax, 1
    DB 00Fh,085h,0FFh,000h,000h,000h ; 00004DEC jne 0x4ef1
    DB 089h,075h,0DCh ; 00004DF2 mov dword ptr [ebp - 0x24], esi
    DB 089h,075h,0E0h ; 00004DF5 mov dword ptr [ebp - 0x20], esi
    DB 039h,075h,018h ; 00004DF8 cmp dword ptr [ebp + 0x18], esi
    DB 075h,008h ; 00004DFB jne 0x4e05
    DB 0A1h,0A0h,08Ch,000h,010h ; 00004DFD mov eax, dword ptr [0x10008ca0]
    DB 089h,045h,018h ; 00004E02 mov dword ptr [ebp + 0x18], eax
    DB 056h ; 00004E05 push esi
    DB 056h ; 00004E06 push esi
    DB 0FFh,075h,010h ; 00004E07 push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 00004E0A push dword ptr [ebp + 0xc]
    DB 033h,0C0h ; 00004E0D xor eax, eax
    DB 039h,075h,020h ; 00004E0F cmp dword ptr [ebp + 0x20], esi
    DB 00Fh,095h,0C0h ; 00004E12 setne al
    DB 08Dh,004h,0C5h,001h,000h,000h,000h ; 00004E15 lea eax, [eax*8 + 1]
    DB 050h ; 00004E1C push eax
    DB 0FFh,075h,018h ; 00004E1D push dword ptr [ebp + 0x18]
    DB 0FFh,015h,0C8h,060h,000h,010h ; 00004E20 call dword ptr [0x100060c8]
    DB 08Bh,0F8h ; 00004E26 mov edi, eax
    DB 089h,07Dh,0D8h ; 00004E28 mov dword ptr [ebp - 0x28], edi
    DB 085h,0FFh ; 00004E2B test edi, edi
    DB 00Fh,084h,0BEh,000h,000h,000h ; 00004E2D je 0x4ef1
    DB 083h,065h,0FCh,000h ; 00004E33 and dword ptr [ebp - 4], 0
    DB 08Dh,01Ch,03Fh ; 00004E37 lea ebx, [edi + edi]
    DB 08Bh,0C3h ; 00004E3A mov eax, ebx
    DB 083h,0C0h,003h ; 00004E3C add eax, 3
    DB 083h,0E0h,0FCh ; 00004E3F and eax, 0xfffffffc
    DB 0E8h,079h,0D3h,0FFh,0FFh ; 00004E42 call 0x21c0
    DB 089h,065h,0E8h ; 00004E47 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0F4h ; 00004E4A mov esi, esp
    DB 089h,075h,0D4h ; 00004E4C mov dword ptr [ebp - 0x2c], esi
    DB 053h ; 00004E4F push ebx
    DB 06Ah,000h ; 00004E50 push 0
    DB 056h ; 00004E52 push esi
    DB 0E8h,098h,0ECh,0FFh,0FFh ; 00004E53 call 0x3af0
    DB 083h,0C4h,00Ch ; 00004E58 add esp, 0xc
    DB 083h,04Dh,0FCh,0FFh ; 00004E5B or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,015h ; 00004E5F jmp 0x4e76
    DB 033h,0C0h ; 00004E61 xor eax, eax
    DB 040h ; 00004E63 inc eax
    DB 0C3h ; 00004E64 ret
    DB 08Bh,065h,0E8h ; 00004E65 mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,061h,00Ah,000h,000h ; 00004E68 call 0x58ce
    DB 033h,0F6h ; 00004E6D xor esi, esi
    DB 083h,04Dh,0FCh,0FFh ; 00004E6F or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,07Dh,0D8h ; 00004E73 mov edi, dword ptr [ebp - 0x28]
    DB 085h,0F6h ; 00004E76 test esi, esi
    DB 075h,017h ; 00004E78 jne 0x4e91
    DB 057h ; 00004E7A push edi
    DB 06Ah,002h ; 00004E7B push 2
    DB 0E8h,0C3h,0CAh,0FFh,0FFh ; 00004E7D call 0x1945
    DB 059h ; 00004E82 pop ecx
    DB 059h ; 00004E83 pop ecx
    DB 08Bh,0F0h ; 00004E84 mov esi, eax
    DB 085h,0F6h ; 00004E86 test esi, esi
    DB 074h,067h ; 00004E88 je 0x4ef1
    DB 0C7h,045h,0E0h,001h,000h,000h,000h ; 00004E8A mov dword ptr [ebp - 0x20], 1
    DB 057h ; 00004E91 push edi
    DB 056h ; 00004E92 push esi
    DB 0FFh,075h,010h ; 00004E93 push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 00004E96 push dword ptr [ebp + 0xc]
    DB 06Ah,001h ; 00004E99 push 1
    DB 0FFh,075h,018h ; 00004E9B push dword ptr [ebp + 0x18]
    DB 0FFh,015h,0C8h,060h,000h,010h ; 00004E9E call dword ptr [0x100060c8]
    DB 085h,0C0h ; 00004EA4 test eax, eax
    DB 074h,011h ; 00004EA6 je 0x4eb9
    DB 0FFh,075h,014h ; 00004EA8 push dword ptr [ebp + 0x14]
    DB 050h ; 00004EAB push eax
    DB 056h ; 00004EAC push esi
    DB 0FFh,075h,008h ; 00004EAD push dword ptr [ebp + 8]
    DB 0FFh,015h,0CCh,060h,000h,010h ; 00004EB0 call dword ptr [0x100060cc]
    DB 089h,045h,0DCh ; 00004EB6 mov dword ptr [ebp - 0x24], eax
    DB 083h,07Dh,0E0h,000h ; 00004EB9 cmp dword ptr [ebp - 0x20], 0
    DB 074h,007h ; 00004EBD je 0x4ec6
    DB 056h ; 00004EBF push esi
    DB 0E8h,00Fh,0CAh,0FFh,0FFh ; 00004EC0 call 0x18d4
    DB 059h ; 00004EC5 pop ecx
    DB 08Bh,045h,0DCh ; 00004EC6 mov eax, dword ptr [ebp - 0x24]
    DB 0EBh,06Eh ; 00004EC9 jmp 0x4f39
    DB 08Bh,05Dh,01Ch ; 00004ECB mov ebx, dword ptr [ebp + 0x1c]
    DB 03Bh,0DEh ; 00004ECE cmp ebx, esi
    DB 075h,006h ; 00004ED0 jne 0x4ed8
    DB 08Bh,01Dh,090h,08Ch,000h,010h ; 00004ED2 mov ebx, dword ptr [0x10008c90]
    DB 08Bh,07Dh,018h ; 00004ED8 mov edi, dword ptr [ebp + 0x18]
    DB 085h,0FFh ; 00004EDB test edi, edi
    DB 075h,006h ; 00004EDD jne 0x4ee5
    DB 08Bh,03Dh,0A0h,08Ch,000h,010h ; 00004EDF mov edi, dword ptr [0x10008ca0]
    DB 053h ; 00004EE5 push ebx
    DB 0E8h,04Eh,00Bh,000h,000h ; 00004EE6 call 0x5a39
    DB 059h ; 00004EEB pop ecx
    DB 083h,0F8h,0FFh ; 00004EEC cmp eax, -1
    DB 075h,004h ; 00004EEF jne 0x4ef5
    DB 033h,0C0h ; 00004EF1 xor eax, eax
    DB 0EBh,044h ; 00004EF3 jmp 0x4f39
    DB 03Bh,0C7h ; 00004EF5 cmp eax, edi
    DB 074h,01Eh ; 00004EF7 je 0x4f17
    DB 06Ah,000h ; 00004EF9 push 0
    DB 06Ah,000h ; 00004EFB push 0
    DB 08Dh,04Dh,010h ; 00004EFD lea ecx, [ebp + 0x10]
    DB 051h ; 00004F00 push ecx
    DB 0FFh,075h,00Ch ; 00004F01 push dword ptr [ebp + 0xc]
    DB 050h ; 00004F04 push eax
    DB 057h ; 00004F05 push edi
    DB 0E8h,071h,00Bh,000h,000h ; 00004F06 call 0x5a7c
    DB 083h,0C4h,018h ; 00004F0B add esp, 0x18
    DB 08Bh,0F0h ; 00004F0E mov esi, eax
    DB 085h,0F6h ; 00004F10 test esi, esi
    DB 074h,0DDh ; 00004F12 je 0x4ef1
    DB 089h,075h,00Ch ; 00004F14 mov dword ptr [ebp + 0xc], esi
    DB 0FFh,075h,014h ; 00004F17 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 00004F1A push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 00004F1D push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00004F20 push dword ptr [ebp + 8]
    DB 053h ; 00004F23 push ebx
    DB 0FFh,015h,0C4h,060h,000h,010h ; 00004F24 call dword ptr [0x100060c4]
    DB 08Bh,0F8h ; 00004F2A mov edi, eax
    DB 085h,0F6h ; 00004F2C test esi, esi
    DB 074h,007h ; 00004F2E je 0x4f37
    DB 056h ; 00004F30 push esi
    DB 0E8h,09Eh,0C9h,0FFh,0FFh ; 00004F31 call 0x18d4
    DB 059h ; 00004F36 pop ecx
    DB 08Bh,0C7h ; 00004F37 mov eax, edi
    DB 08Dh,065h,0C8h ; 00004F39 lea esp, [ebp - 0x38]
    DB 0E8h,076h,0D4h,0FFh,0FFh ; 00004F3C call 0x23b7
    DB 0C3h ; 00004F41 ret
    DB 0CCh ; 00004F42 int3
    DB 0CCh ; 00004F43 int3
    DB 0CCh ; 00004F44 int3
    DB 0CCh ; 00004F45 int3
    DB 0CCh ; 00004F46 int3
    DB 0CCh ; 00004F47 int3
    DB 0CCh ; 00004F48 int3
    DB 0CCh ; 00004F49 int3
    DB 0CCh ; 00004F4A int3
    DB 0CCh ; 00004F4B int3
    DB 0CCh ; 00004F4C int3
    DB 0CCh ; 00004F4D int3
    DB 0CCh ; 00004F4E int3
    DB 0CCh ; 00004F4F int3
    DB 055h ; 00004F50 push ebp
    DB 08Bh,0ECh ; 00004F51 mov ebp, esp
    DB 057h ; 00004F53 push edi
    DB 056h ; 00004F54 push esi
    DB 053h ; 00004F55 push ebx
    DB 08Bh,04Dh,010h ; 00004F56 mov ecx, dword ptr [ebp + 0x10]
    DB 0E3h,027h ; 00004F59 jecxz 0x4f82
    DB 08Bh,0D9h ; 00004F5B mov ebx, ecx
    DB 08Bh,07Dh,008h ; 00004F5D mov edi, dword ptr [ebp + 8]
    DB 08Bh,0F7h ; 00004F60 mov esi, edi
    DB 033h,0C0h ; 00004F62 xor eax, eax
    DB 0F2h,0AEh ; 00004F64 repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D9h ; 00004F66 neg ecx
    DB 003h,0CBh ; 00004F68 add ecx, ebx
    DB 08Bh,0FEh ; 00004F6A mov edi, esi
    DB 08Bh,075h,00Ch ; 00004F6C mov esi, dword ptr [ebp + 0xc]
    DB 0F3h,0A6h ; 00004F6F repe cmpsb byte ptr [esi], byte ptr es:[edi]
    DB 08Ah,046h,0FFh ; 00004F71 mov al, byte ptr [esi - 1]
    DB 033h,0C9h ; 00004F74 xor ecx, ecx
    DB 03Ah,047h,0FFh ; 00004F76 cmp al, byte ptr [edi - 1]
    DB 077h,005h ; 00004F79 ja 0x4f80
    DB 074h,005h ; 00004F7B je 0x4f82
    DB 083h,0E9h,002h ; 00004F7D sub ecx, 2
    DB 0F7h,0D1h ; 00004F80 not ecx
    DB 08Bh,0C1h ; 00004F82 mov eax, ecx
    DB 05Bh ; 00004F84 pop ebx
    DB 05Eh ; 00004F85 pop esi
    DB 05Fh ; 00004F86 pop edi
    DB 0C9h ; 00004F87 leave
    DB 0C3h ; 00004F88 ret
    DB 0CCh ; 00004F89 int3
    DB 0CCh ; 00004F8A int3
    DB 0CCh ; 00004F8B int3
    DB 0CCh ; 00004F8C int3
    DB 0CCh ; 00004F8D int3
    DB 0CCh ; 00004F8E int3
    DB 0CCh ; 00004F8F int3
    DB 055h ; 00004F90 push ebp
    DB 08Bh,0ECh ; 00004F91 mov ebp, esp
    DB 056h ; 00004F93 push esi
    DB 033h,0C0h ; 00004F94 xor eax, eax
    DB 050h ; 00004F96 push eax
    DB 050h ; 00004F97 push eax
    DB 050h ; 00004F98 push eax
    DB 050h ; 00004F99 push eax
    DB 050h ; 00004F9A push eax
    DB 050h ; 00004F9B push eax
    DB 050h ; 00004F9C push eax
    DB 050h ; 00004F9D push eax
    DB 08Bh,055h,00Ch ; 00004F9E mov edx, dword ptr [ebp + 0xc]
    DB 08Dh,049h,000h ; 00004FA1 lea ecx, [ecx]
    DB 08Ah,002h ; 00004FA4 mov al, byte ptr [edx]
    DB 00Ah,0C0h ; 00004FA6 or al, al
    DB 074h,009h ; 00004FA8 je 0x4fb3
    DB 083h,0C2h,001h ; 00004FAA add edx, 1
    DB 00Fh,0ABh,004h,024h ; 00004FAD bts dword ptr [esp], eax
    DB 0EBh,0F1h ; 00004FB1 jmp 0x4fa4
    DB 08Bh,075h,008h ; 00004FB3 mov esi, dword ptr [ebp + 8]
    DB 08Bh,0FFh ; 00004FB6 mov edi, edi
    DB 08Ah,006h ; 00004FB8 mov al, byte ptr [esi]
    DB 00Ah,0C0h ; 00004FBA or al, al
    DB 074h,00Ch ; 00004FBC je 0x4fca
    DB 083h,0C6h,001h ; 00004FBE add esi, 1
    DB 00Fh,0A3h,004h,024h ; 00004FC1 bt dword ptr [esp], eax
    DB 073h,0F1h ; 00004FC5 jae 0x4fb8
    DB 08Dh,046h,0FFh ; 00004FC7 lea eax, [esi - 1]
    DB 083h,0C4h,020h ; 00004FCA add esp, 0x20
    DB 05Eh ; 00004FCD pop esi
    DB 0C9h ; 00004FCE leave
    DB 0C3h ; 00004FCF ret
    DB 06Ah,038h ; 00004FD0 push 0x38
    DB 068h,018h,06Fh,000h,010h ; 00004FD2 push 0x10006f18
    DB 0E8h,0A0h,0D3h,0FFh,0FFh ; 00004FD7 call 0x237c
    DB 033h,0DBh ; 00004FDC xor ebx, ebx
    DB 039h,01Dh,0D0h,08Ch,000h,010h ; 00004FDE cmp dword ptr [0x10008cd0], ebx
    DB 075h,038h ; 00004FE4 jne 0x501e
    DB 053h ; 00004FE6 push ebx
    DB 053h ; 00004FE7 push ebx
    DB 033h,0F6h ; 00004FE8 xor esi, esi
    DB 046h ; 00004FEA inc esi
    DB 056h ; 00004FEB push esi
    DB 068h,004h,06Fh,000h,010h ; 00004FEC push 0x10006f04
    DB 068h,000h,001h,000h,000h ; 00004FF1 push 0x100
    DB 053h ; 00004FF6 push ebx
    DB 0FFh,015h,0D4h,060h,000h,010h ; 00004FF7 call dword ptr [0x100060d4]
    DB 085h,0C0h ; 00004FFD test eax, eax
    DB 074h,008h ; 00004FFF je 0x5009
    DB 089h,035h,0D0h,08Ch,000h,010h ; 00005001 mov dword ptr [0x10008cd0], esi
    DB 0EBh,015h ; 00005007 jmp 0x501e
    DB 0FFh,015h,038h,060h,000h,010h ; 00005009 call dword ptr [0x10006038]
    DB 083h,0F8h,078h ; 0000500F cmp eax, 0x78
    DB 075h,00Ah ; 00005012 jne 0x501e
    DB 0C7h,005h,0D0h,08Ch,000h,010h,002h,000h,000h,000h ; 00005014 mov dword ptr [0x10008cd0], 2
    DB 039h,05Dh,014h ; 0000501E cmp dword ptr [ebp + 0x14], ebx
    DB 07Eh,01Bh ; 00005021 jle 0x503e
    DB 08Bh,04Dh,014h ; 00005023 mov ecx, dword ptr [ebp + 0x14]
    DB 08Bh,045h,010h ; 00005026 mov eax, dword ptr [ebp + 0x10]
    DB 049h ; 00005029 dec ecx
    DB 038h,018h ; 0000502A cmp byte ptr [eax], bl
    DB 074h,008h ; 0000502C je 0x5036
    DB 040h ; 0000502E inc eax
    DB 03Bh,0CBh ; 0000502F cmp ecx, ebx
    DB 075h,0F6h ; 00005031 jne 0x5029
    DB 083h,0C9h,0FFh ; 00005033 or ecx, 0xffffffff
    DB 083h,0C8h,0FFh ; 00005036 or eax, 0xffffffff
    DB 02Bh,0C1h ; 00005039 sub eax, ecx
    DB 001h,045h,014h ; 0000503B add dword ptr [ebp + 0x14], eax
    DB 0A1h,0D0h,08Ch,000h,010h ; 0000503E mov eax, dword ptr [0x10008cd0]
    DB 083h,0F8h,002h ; 00005043 cmp eax, 2
    DB 00Fh,084h,0DCh,001h,000h,000h ; 00005046 je 0x5228
    DB 03Bh,0C3h ; 0000504C cmp eax, ebx
    DB 00Fh,084h,0D4h,001h,000h,000h ; 0000504E je 0x5228
    DB 083h,0F8h,001h ; 00005054 cmp eax, 1
    DB 00Fh,085h,0FEh,001h,000h,000h ; 00005057 jne 0x525b
    DB 033h,0FFh ; 0000505D xor edi, edi
    DB 089h,07Dh,0D4h ; 0000505F mov dword ptr [ebp - 0x2c], edi
    DB 089h,05Dh,0C8h ; 00005062 mov dword ptr [ebp - 0x38], ebx
    DB 089h,05Dh,0CCh ; 00005065 mov dword ptr [ebp - 0x34], ebx
    DB 039h,05Dh,020h ; 00005068 cmp dword ptr [ebp + 0x20], ebx
    DB 075h,008h ; 0000506B jne 0x5075
    DB 0A1h,0A0h,08Ch,000h,010h ; 0000506D mov eax, dword ptr [0x10008ca0]
    DB 089h,045h,020h ; 00005072 mov dword ptr [ebp + 0x20], eax
    DB 053h ; 00005075 push ebx
    DB 053h ; 00005076 push ebx
    DB 0FFh,075h,014h ; 00005077 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 0000507A push dword ptr [ebp + 0x10]
    DB 033h,0C0h ; 0000507D xor eax, eax
    DB 039h,05Dh,024h ; 0000507F cmp dword ptr [ebp + 0x24], ebx
    DB 00Fh,095h,0C0h ; 00005082 setne al
    DB 08Dh,004h,0C5h,001h,000h,000h,000h ; 00005085 lea eax, [eax*8 + 1]
    DB 050h ; 0000508C push eax
    DB 0FFh,075h,020h ; 0000508D push dword ptr [ebp + 0x20]
    DB 0FFh,015h,0C8h,060h,000h,010h ; 00005090 call dword ptr [0x100060c8]
    DB 08Bh,0F0h ; 00005096 mov esi, eax
    DB 089h,075h,0D0h ; 00005098 mov dword ptr [ebp - 0x30], esi
    DB 03Bh,0F3h ; 0000509B cmp esi, ebx
    DB 00Fh,084h,0B8h,001h,000h,000h ; 0000509D je 0x525b
    DB 0C7h,045h,0FCh,001h,000h,000h,000h ; 000050A3 mov dword ptr [ebp - 4], 1
    DB 08Dh,004h,036h ; 000050AA lea eax, [esi + esi]
    DB 083h,0C0h,003h ; 000050AD add eax, 3
    DB 083h,0E0h,0FCh ; 000050B0 and eax, 0xfffffffc
    DB 0E8h,008h,0D1h,0FFh,0FFh ; 000050B3 call 0x21c0
    DB 089h,065h,0E8h ; 000050B8 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0C4h ; 000050BB mov eax, esp
    DB 089h,045h,0E4h ; 000050BD mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 000050C0 or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,01Bh ; 000050C4 jmp 0x50e1
    DB 033h,0C0h ; 000050C6 xor eax, eax
    DB 040h ; 000050C8 inc eax
    DB 0C3h ; 000050C9 ret
    DB 08Bh,065h,0E8h ; 000050CA mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,0FCh,007h,000h,000h ; 000050CD call 0x58ce
    DB 033h,0DBh ; 000050D2 xor ebx, ebx
    DB 089h,05Dh,0E4h ; 000050D4 mov dword ptr [ebp - 0x1c], ebx
    DB 083h,04Dh,0FCh,0FFh ; 000050D7 or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,07Dh,0D4h ; 000050DB mov edi, dword ptr [ebp - 0x2c]
    DB 08Bh,075h,0D0h ; 000050DE mov esi, dword ptr [ebp - 0x30]
    DB 039h,05Dh,0E4h ; 000050E1 cmp dword ptr [ebp - 0x1c], ebx
    DB 075h,01Ch ; 000050E4 jne 0x5102
    DB 08Dh,004h,036h ; 000050E6 lea eax, [esi + esi]
    DB 050h ; 000050E9 push eax
    DB 0E8h,0A3h,0EBh,0FFh,0FFh ; 000050EA call 0x3c92
    DB 059h ; 000050EF pop ecx
    DB 089h,045h,0E4h ; 000050F0 mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C3h ; 000050F3 cmp eax, ebx
    DB 00Fh,084h,060h,001h,000h,000h ; 000050F5 je 0x525b
    DB 0C7h,045h,0C8h,001h,000h,000h,000h ; 000050FB mov dword ptr [ebp - 0x38], 1
    DB 056h ; 00005102 push esi
    DB 0FFh,075h,0E4h ; 00005103 push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,014h ; 00005106 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 00005109 push dword ptr [ebp + 0x10]
    DB 06Ah,001h ; 0000510C push 1
    DB 0FFh,075h,020h ; 0000510E push dword ptr [ebp + 0x20]
    DB 0FFh,015h,0C8h,060h,000h,010h ; 00005111 call dword ptr [0x100060c8]
    DB 085h,0C0h ; 00005117 test eax, eax
    DB 00Fh,084h,0E6h,000h,000h,000h ; 00005119 je 0x5205
    DB 053h ; 0000511F push ebx
    DB 053h ; 00005120 push ebx
    DB 056h ; 00005121 push esi
    DB 0FFh,075h,0E4h ; 00005122 push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,00Ch ; 00005125 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005128 push dword ptr [ebp + 8]
    DB 0FFh,015h,0D4h,060h,000h,010h ; 0000512B call dword ptr [0x100060d4]
    DB 08Bh,0F8h ; 00005131 mov edi, eax
    DB 089h,07Dh,0D4h ; 00005133 mov dword ptr [ebp - 0x2c], edi
    DB 03Bh,0FBh ; 00005136 cmp edi, ebx
    DB 00Fh,084h,0C7h,000h,000h,000h ; 00005138 je 0x5205
    DB 0F6h,045h,00Dh,004h ; 0000513E test byte ptr [ebp + 0xd], 4
    DB 074h,02Dh ; 00005142 je 0x5171
    DB 039h,05Dh,01Ch ; 00005144 cmp dword ptr [ebp + 0x1c], ebx
    DB 00Fh,084h,0B8h,000h,000h,000h ; 00005147 je 0x5205
    DB 03Bh,07Dh,01Ch ; 0000514D cmp edi, dword ptr [ebp + 0x1c]
    DB 00Fh,08Fh,0AFh,000h,000h,000h ; 00005150 jg 0x5205
    DB 0FFh,075h,01Ch ; 00005156 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 00005159 push dword ptr [ebp + 0x18]
    DB 056h ; 0000515C push esi
    DB 0FFh,075h,0E4h ; 0000515D push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,00Ch ; 00005160 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005163 push dword ptr [ebp + 8]
    DB 0FFh,015h,0D4h,060h,000h,010h ; 00005166 call dword ptr [0x100060d4]
    DB 0E9h,094h,000h,000h,000h ; 0000516C jmp 0x5205
    DB 0C7h,045h,0FCh,002h,000h,000h,000h ; 00005171 mov dword ptr [ebp - 4], 2
    DB 08Dh,004h,03Fh ; 00005178 lea eax, [edi + edi]
    DB 083h,0C0h,003h ; 0000517B add eax, 3
    DB 083h,0E0h,0FCh ; 0000517E and eax, 0xfffffffc
    DB 0E8h,03Ah,0D0h,0FFh,0FFh ; 00005181 call 0x21c0
    DB 089h,065h,0E8h ; 00005186 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0C4h ; 00005189 mov eax, esp
    DB 089h,045h,0E0h ; 0000518B mov dword ptr [ebp - 0x20], eax
    DB 083h,04Dh,0FCh,0FFh ; 0000518E or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,01Bh ; 00005192 jmp 0x51af
    DB 033h,0C0h ; 00005194 xor eax, eax
    DB 040h ; 00005196 inc eax
    DB 0C3h ; 00005197 ret
    DB 08Bh,065h,0E8h ; 00005198 mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,02Eh,007h,000h,000h ; 0000519B call 0x58ce
    DB 033h,0DBh ; 000051A0 xor ebx, ebx
    DB 089h,05Dh,0E0h ; 000051A2 mov dword ptr [ebp - 0x20], ebx
    DB 083h,04Dh,0FCh,0FFh ; 000051A5 or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,07Dh,0D4h ; 000051A9 mov edi, dword ptr [ebp - 0x2c]
    DB 08Bh,075h,0D0h ; 000051AC mov esi, dword ptr [ebp - 0x30]
    DB 039h,05Dh,0E0h ; 000051AF cmp dword ptr [ebp - 0x20], ebx
    DB 075h,018h ; 000051B2 jne 0x51cc
    DB 08Dh,004h,03Fh ; 000051B4 lea eax, [edi + edi]
    DB 050h ; 000051B7 push eax
    DB 0E8h,0D5h,0EAh,0FFh,0FFh ; 000051B8 call 0x3c92
    DB 059h ; 000051BD pop ecx
    DB 089h,045h,0E0h ; 000051BE mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C3h ; 000051C1 cmp eax, ebx
    DB 074h,040h ; 000051C3 je 0x5205
    DB 0C7h,045h,0CCh,001h,000h,000h,000h ; 000051C5 mov dword ptr [ebp - 0x34], 1
    DB 057h ; 000051CC push edi
    DB 0FFh,075h,0E0h ; 000051CD push dword ptr [ebp - 0x20]
    DB 056h ; 000051D0 push esi
    DB 0FFh,075h,0E4h ; 000051D1 push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,00Ch ; 000051D4 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 000051D7 push dword ptr [ebp + 8]
    DB 0FFh,015h,0D4h,060h,000h,010h ; 000051DA call dword ptr [0x100060d4]
    DB 085h,0C0h ; 000051E0 test eax, eax
    DB 074h,021h ; 000051E2 je 0x5205
    DB 053h ; 000051E4 push ebx
    DB 053h ; 000051E5 push ebx
    DB 039h,05Dh,01Ch ; 000051E6 cmp dword ptr [ebp + 0x1c], ebx
    DB 075h,004h ; 000051E9 jne 0x51ef
    DB 053h ; 000051EB push ebx
    DB 053h ; 000051EC push ebx
    DB 0EBh,006h ; 000051ED jmp 0x51f5
    DB 0FFh,075h,01Ch ; 000051EF push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 000051F2 push dword ptr [ebp + 0x18]
    DB 057h ; 000051F5 push edi
    DB 0FFh,075h,0E0h ; 000051F6 push dword ptr [ebp - 0x20]
    DB 053h ; 000051F9 push ebx
    DB 0FFh,075h,020h ; 000051FA push dword ptr [ebp + 0x20]
    DB 0FFh,015h,070h,060h,000h,010h ; 000051FD call dword ptr [0x10006070]
    DB 08Bh,0F8h ; 00005203 mov edi, eax
    DB 039h,05Dh,0CCh ; 00005205 cmp dword ptr [ebp - 0x34], ebx
    DB 074h,009h ; 00005208 je 0x5213
    DB 0FFh,075h,0E0h ; 0000520A push dword ptr [ebp - 0x20]
    DB 0E8h,0C2h,0C6h,0FFh,0FFh ; 0000520D call 0x18d4
    DB 059h ; 00005212 pop ecx
    DB 039h,05Dh,0C8h ; 00005213 cmp dword ptr [ebp - 0x38], ebx
    DB 074h,009h ; 00005216 je 0x5221
    DB 0FFh,075h,0E4h ; 00005218 push dword ptr [ebp - 0x1c]
    DB 0E8h,0B4h,0C6h,0FFh,0FFh ; 0000521B call 0x18d4
    DB 059h ; 00005220 pop ecx
    DB 08Bh,0C7h ; 00005221 mov eax, edi
    DB 0E9h,05Bh,001h,000h,000h ; 00005223 jmp 0x5383
    DB 089h,05Dh,0D8h ; 00005228 mov dword ptr [ebp - 0x28], ebx
    DB 033h,0FFh ; 0000522B xor edi, edi
    DB 089h,05Dh,0C4h ; 0000522D mov dword ptr [ebp - 0x3c], ebx
    DB 039h,05Dh,008h ; 00005230 cmp dword ptr [ebp + 8], ebx
    DB 075h,008h ; 00005233 jne 0x523d
    DB 0A1h,090h,08Ch,000h,010h ; 00005235 mov eax, dword ptr [0x10008c90]
    DB 089h,045h,008h ; 0000523A mov dword ptr [ebp + 8], eax
    DB 039h,05Dh,020h ; 0000523D cmp dword ptr [ebp + 0x20], ebx
    DB 075h,008h ; 00005240 jne 0x524a
    DB 0A1h,0A0h,08Ch,000h,010h ; 00005242 mov eax, dword ptr [0x10008ca0]
    DB 089h,045h,020h ; 00005247 mov dword ptr [ebp + 0x20], eax
    DB 0FFh,075h,008h ; 0000524A push dword ptr [ebp + 8]
    DB 0E8h,0E7h,007h,000h,000h ; 0000524D call 0x5a39
    DB 059h ; 00005252 pop ecx
    DB 089h,045h,0C0h ; 00005253 mov dword ptr [ebp - 0x40], eax
    DB 083h,0F8h,0FFh ; 00005256 cmp eax, -1
    DB 075h,007h ; 00005259 jne 0x5262
    DB 033h,0C0h ; 0000525B xor eax, eax
    DB 0E9h,021h,001h,000h,000h ; 0000525D jmp 0x5383
    DB 03Bh,045h,020h ; 00005262 cmp eax, dword ptr [ebp + 0x20]
    DB 00Fh,084h,0EEh,000h,000h,000h ; 00005265 je 0x5359
    DB 053h ; 0000526B push ebx
    DB 053h ; 0000526C push ebx
    DB 08Dh,04Dh,014h ; 0000526D lea ecx, [ebp + 0x14]
    DB 051h ; 00005270 push ecx
    DB 0FFh,075h,010h ; 00005271 push dword ptr [ebp + 0x10]
    DB 050h ; 00005274 push eax
    DB 0FFh,075h,020h ; 00005275 push dword ptr [ebp + 0x20]
    DB 0E8h,0FFh,007h,000h,000h ; 00005278 call 0x5a7c
    DB 083h,0C4h,018h ; 0000527D add esp, 0x18
    DB 089h,045h,0D8h ; 00005280 mov dword ptr [ebp - 0x28], eax
    DB 03Bh,0C3h ; 00005283 cmp eax, ebx
    DB 074h,0D4h ; 00005285 je 0x525b
    DB 053h ; 00005287 push ebx
    DB 053h ; 00005288 push ebx
    DB 0FFh,075h,014h ; 00005289 push dword ptr [ebp + 0x14]
    DB 050h ; 0000528C push eax
    DB 0FFh,075h,00Ch ; 0000528D push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005290 push dword ptr [ebp + 8]
    DB 0FFh,015h,0D0h,060h,000h,010h ; 00005293 call dword ptr [0x100060d0]
    DB 08Bh,0F0h ; 00005299 mov esi, eax
    DB 089h,075h,0DCh ; 0000529B mov dword ptr [ebp - 0x24], esi
    DB 03Bh,0F3h ; 0000529E cmp esi, ebx
    DB 00Fh,084h,0A2h,000h,000h,000h ; 000052A0 je 0x5348
    DB 089h,05Dh,0FCh ; 000052A6 mov dword ptr [ebp - 4], ebx
    DB 083h,0C0h,003h ; 000052A9 add eax, 3
    DB 083h,0E0h,0FCh ; 000052AC and eax, 0xfffffffc
    DB 0E8h,00Ch,0CFh,0FFh,0FFh ; 000052AF call 0x21c0
    DB 089h,065h,0E8h ; 000052B4 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0FCh ; 000052B7 mov edi, esp
    DB 089h,07Dh,0BCh ; 000052B9 mov dword ptr [ebp - 0x44], edi
    DB 056h ; 000052BC push esi
    DB 053h ; 000052BD push ebx
    DB 057h ; 000052BE push edi
    DB 0E8h,02Ch,0E8h,0FFh,0FFh ; 000052BF call 0x3af0
    DB 083h,0C4h,00Ch ; 000052C4 add esp, 0xc
    DB 0EBh,010h ; 000052C7 jmp 0x52d9
    DB 033h,0C0h ; 000052C9 xor eax, eax
    DB 040h ; 000052CB inc eax
    DB 0C3h ; 000052CC ret
    DB 08Bh,065h,0E8h ; 000052CD mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,0F9h,005h,000h,000h ; 000052D0 call 0x58ce
    DB 033h,0DBh ; 000052D5 xor ebx, ebx
    DB 033h,0FFh ; 000052D7 xor edi, edi
    DB 083h,04Dh,0FCh,0FFh ; 000052D9 or dword ptr [ebp - 4], 0xffffffff
    DB 03Bh,0FBh ; 000052DD cmp edi, ebx
    DB 075h,023h ; 000052DF jne 0x5304
    DB 0FFh,075h,0DCh ; 000052E1 push dword ptr [ebp - 0x24]
    DB 0E8h,0A9h,0E9h,0FFh,0FFh ; 000052E4 call 0x3c92
    DB 059h ; 000052E9 pop ecx
    DB 08Bh,0F8h ; 000052EA mov edi, eax
    DB 03Bh,0FBh ; 000052EC cmp edi, ebx
    DB 074h,031h ; 000052EE je 0x5321
    DB 0FFh,075h,0DCh ; 000052F0 push dword ptr [ebp - 0x24]
    DB 053h ; 000052F3 push ebx
    DB 057h ; 000052F4 push edi
    DB 0E8h,0F6h,0E7h,0FFh,0FFh ; 000052F5 call 0x3af0
    DB 083h,0C4h,00Ch ; 000052FA add esp, 0xc
    DB 0C7h,045h,0C4h,001h,000h,000h,000h ; 000052FD mov dword ptr [ebp - 0x3c], 1
    DB 0FFh,075h,0DCh ; 00005304 push dword ptr [ebp - 0x24]
    DB 057h ; 00005307 push edi
    DB 0FFh,075h,014h ; 00005308 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,0D8h ; 0000530B push dword ptr [ebp - 0x28]
    DB 0FFh,075h,00Ch ; 0000530E push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005311 push dword ptr [ebp + 8]
    DB 0FFh,015h,0D0h,060h,000h,010h ; 00005314 call dword ptr [0x100060d0]
    DB 089h,045h,0DCh ; 0000531A mov dword ptr [ebp - 0x24], eax
    DB 03Bh,0C3h ; 0000531D cmp eax, ebx
    DB 075h,004h ; 0000531F jne 0x5325
    DB 033h,0F6h ; 00005321 xor esi, esi
    DB 0EBh,026h ; 00005323 jmp 0x534b
    DB 0FFh,075h,01Ch ; 00005325 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 00005328 push dword ptr [ebp + 0x18]
    DB 08Dh,045h,0DCh ; 0000532B lea eax, [ebp - 0x24]
    DB 050h ; 0000532E push eax
    DB 057h ; 0000532F push edi
    DB 0FFh,075h,020h ; 00005330 push dword ptr [ebp + 0x20]
    DB 0FFh,075h,0C0h ; 00005333 push dword ptr [ebp - 0x40]
    DB 0E8h,041h,007h,000h,000h ; 00005336 call 0x5a7c
    DB 083h,0C4h,018h ; 0000533B add esp, 0x18
    DB 08Bh,0F0h ; 0000533E mov esi, eax
    DB 0F7h,0DEh ; 00005340 neg esi
    DB 01Bh,0F6h ; 00005342 sbb esi, esi
    DB 0F7h,0DEh ; 00005344 neg esi
    DB 0EBh,003h ; 00005346 jmp 0x534b
    DB 08Bh,075h,0B8h ; 00005348 mov esi, dword ptr [ebp - 0x48]
    DB 039h,05Dh,0C4h ; 0000534B cmp dword ptr [ebp - 0x3c], ebx
    DB 074h,023h ; 0000534E je 0x5373
    DB 057h ; 00005350 push edi
    DB 0E8h,07Eh,0C5h,0FFh,0FFh ; 00005351 call 0x18d4
    DB 059h ; 00005356 pop ecx
    DB 0EBh,01Ah ; 00005357 jmp 0x5373
    DB 0FFh,075h,01Ch ; 00005359 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 0000535C push dword ptr [ebp + 0x18]
    DB 0FFh,075h,014h ; 0000535F push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 00005362 push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 00005365 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005368 push dword ptr [ebp + 8]
    DB 0FFh,015h,0D0h,060h,000h,010h ; 0000536B call dword ptr [0x100060d0]
    DB 08Bh,0F0h ; 00005371 mov esi, eax
    DB 039h,05Dh,0D8h ; 00005373 cmp dword ptr [ebp - 0x28], ebx
    DB 074h,009h ; 00005376 je 0x5381
    DB 0FFh,075h,0D8h ; 00005378 push dword ptr [ebp - 0x28]
    DB 0E8h,054h,0C5h,0FFh,0FFh ; 0000537B call 0x18d4
    DB 059h ; 00005380 pop ecx
    DB 08Bh,0C6h ; 00005381 mov eax, esi
    DB 08Dh,065h,0ACh ; 00005383 lea esp, [ebp - 0x54]
    DB 0E8h,02Ch,0D0h,0FFh,0FFh ; 00005386 call 0x23b7
    DB 0C3h ; 0000538B ret
    DB 0CCh ; 0000538C int3
    DB 0CCh ; 0000538D int3
    DB 0CCh ; 0000538E int3
    DB 0CCh ; 0000538F int3
    DB 055h ; 00005390 push ebp
    DB 08Bh,0ECh ; 00005391 mov ebp, esp
    DB 057h ; 00005393 push edi
    DB 056h ; 00005394 push esi
    DB 08Bh,075h,00Ch ; 00005395 mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,04Dh,010h ; 00005398 mov ecx, dword ptr [ebp + 0x10]
    DB 08Bh,07Dh,008h ; 0000539B mov edi, dword ptr [ebp + 8]
    DB 08Bh,0C1h ; 0000539E mov eax, ecx
    DB 08Bh,0D1h ; 000053A0 mov edx, ecx
    DB 003h,0C6h ; 000053A2 add eax, esi
    DB 03Bh,0FEh ; 000053A4 cmp edi, esi
    DB 076h,008h ; 000053A6 jbe 0x53b0
    DB 03Bh,0F8h ; 000053A8 cmp edi, eax
    DB 00Fh,082h,07Ch,001h,000h,000h ; 000053AA jb 0x552c
    DB 0F7h,0C7h,003h,000h,000h,000h ; 000053B0 test edi, 3
    DB 075h,014h ; 000053B6 jne 0x53cc
    DB 0C1h,0E9h,002h ; 000053B8 shr ecx, 2
    DB 083h,0E2h,003h ; 000053BB and edx, 3
    DB 083h,0F9h,008h ; 000053BE cmp ecx, 8
    DB 072h,029h ; 000053C1 jb 0x53ec
    DB 0F3h,0A5h ; 000053C3 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,0DCh,054h,000h,010h ; 000053C5 jmp dword ptr [edx*4 + 0x100054dc]
    DB 08Bh,0C7h ; 000053CC mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 000053CE mov edx, 3
    DB 083h,0E9h,004h ; 000053D3 sub ecx, 4
    DB 072h,00Ch ; 000053D6 jb 0x53e4
    DB 083h,0E0h,003h ; 000053D8 and eax, 3
    DB 003h,0C8h ; 000053DB add ecx, eax
    DB 0FFh,024h,085h,0F0h,053h,000h,010h ; 000053DD jmp dword ptr [eax*4 + 0x100053f0]
    DB 0FFh,024h,08Dh,0ECh,054h,000h,010h ; 000053E4 jmp dword ptr [ecx*4 + 0x100054ec]
    DB 090h ; 000053EB nop
    DB 0FFh,024h,08Dh,070h,054h,000h,010h ; 000053EC jmp dword ptr [ecx*4 + 0x10005470]
    DB 090h ; 000053F3 nop
    DB 000h,054h,000h,010h ; 000053F4 add byte ptr [eax + eax + 0x10], dl
    DB 02Ch,054h ; 000053F8 sub al, 0x54
    DB 000h,010h ; 000053FA add byte ptr [eax], dl
    DB 050h ; 000053FC push eax
    DB 054h ; 000053FD push esp
    DB 000h,010h ; 000053FE add byte ptr [eax], dl
    DB 023h,0D1h ; 00005400 and edx, ecx
    DB 08Ah,006h ; 00005402 mov al, byte ptr [esi]
    DB 088h,007h ; 00005404 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00005406 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00005409 mov byte ptr [edi + 1], al
    DB 08Ah,046h,002h ; 0000540C mov al, byte ptr [esi + 2]
    DB 0C1h,0E9h,002h ; 0000540F shr ecx, 2
    DB 088h,047h,002h ; 00005412 mov byte ptr [edi + 2], al
    DB 083h,0C6h,003h ; 00005415 add esi, 3
    DB 083h,0C7h,003h ; 00005418 add edi, 3
    DB 083h,0F9h,008h ; 0000541B cmp ecx, 8
    DB 072h,0CCh ; 0000541E jb 0x53ec
    DB 0F3h,0A5h ; 00005420 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,0DCh,054h,000h,010h ; 00005422 jmp dword ptr [edx*4 + 0x100054dc]
    DB 08Dh,049h,000h ; 00005429 lea ecx, [ecx]
    DB 023h,0D1h ; 0000542C and edx, ecx
    DB 08Ah,006h ; 0000542E mov al, byte ptr [esi]
    DB 088h,007h ; 00005430 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00005432 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 00005435 shr ecx, 2
    DB 088h,047h,001h ; 00005438 mov byte ptr [edi + 1], al
    DB 083h,0C6h,002h ; 0000543B add esi, 2
    DB 083h,0C7h,002h ; 0000543E add edi, 2
    DB 083h,0F9h,008h ; 00005441 cmp ecx, 8
    DB 072h,0A6h ; 00005444 jb 0x53ec
    DB 0F3h,0A5h ; 00005446 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,0DCh,054h,000h,010h ; 00005448 jmp dword ptr [edx*4 + 0x100054dc]
    DB 090h ; 0000544F nop
    DB 023h,0D1h ; 00005450 and edx, ecx
    DB 08Ah,006h ; 00005452 mov al, byte ptr [esi]
    DB 088h,007h ; 00005454 mov byte ptr [edi], al
    DB 083h,0C6h,001h ; 00005456 add esi, 1
    DB 0C1h,0E9h,002h ; 00005459 shr ecx, 2
    DB 083h,0C7h,001h ; 0000545C add edi, 1
    DB 083h,0F9h,008h ; 0000545F cmp ecx, 8
    DB 072h,088h ; 00005462 jb 0x53ec
    DB 0F3h,0A5h ; 00005464 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,0DCh,054h,000h,010h ; 00005466 jmp dword ptr [edx*4 + 0x100054dc]
    DB 08Dh,049h,000h ; 0000546D lea ecx, [ecx]
    DB 0D3h,054h,000h,010h ; 00005470 rcl dword ptr [eax + eax + 0x10], cl
    DB 0C0h,054h,000h,010h,0B8h ; 00005474 rcl byte ptr [eax + eax + 0x10], 0xb8
    DB 054h ; 00005479 push esp
    DB 000h,010h ; 0000547A add byte ptr [eax], dl
    DB 0B0h,054h ; 0000547C mov al, 0x54
    DB 000h,010h ; 0000547E add byte ptr [eax], dl
    DB 0A8h,054h ; 00005480 test al, 0x54
    DB 000h,010h ; 00005482 add byte ptr [eax], dl
    DB 0A0h,054h,000h,010h,098h ; 00005484 mov al, byte ptr [0x98100054]
    DB 054h ; 00005489 push esp
    DB 000h,010h ; 0000548A add byte ptr [eax], dl
    DB 090h ; 0000548C nop
    DB 054h ; 0000548D push esp
    DB 000h,010h ; 0000548E add byte ptr [eax], dl
    DB 08Bh,044h,08Eh,0E4h ; 00005490 mov eax, dword ptr [esi + ecx*4 - 0x1c]
    DB 089h,044h,08Fh,0E4h ; 00005494 mov dword ptr [edi + ecx*4 - 0x1c], eax
    DB 08Bh,044h,08Eh,0E8h ; 00005498 mov eax, dword ptr [esi + ecx*4 - 0x18]
    DB 089h,044h,08Fh,0E8h ; 0000549C mov dword ptr [edi + ecx*4 - 0x18], eax
    DB 08Bh,044h,08Eh,0ECh ; 000054A0 mov eax, dword ptr [esi + ecx*4 - 0x14]
    DB 089h,044h,08Fh,0ECh ; 000054A4 mov dword ptr [edi + ecx*4 - 0x14], eax
    DB 08Bh,044h,08Eh,0F0h ; 000054A8 mov eax, dword ptr [esi + ecx*4 - 0x10]
    DB 089h,044h,08Fh,0F0h ; 000054AC mov dword ptr [edi + ecx*4 - 0x10], eax
    DB 08Bh,044h,08Eh,0F4h ; 000054B0 mov eax, dword ptr [esi + ecx*4 - 0xc]
    DB 089h,044h,08Fh,0F4h ; 000054B4 mov dword ptr [edi + ecx*4 - 0xc], eax
    DB 08Bh,044h,08Eh,0F8h ; 000054B8 mov eax, dword ptr [esi + ecx*4 - 8]
    DB 089h,044h,08Fh,0F8h ; 000054BC mov dword ptr [edi + ecx*4 - 8], eax
    DB 08Bh,044h,08Eh,0FCh ; 000054C0 mov eax, dword ptr [esi + ecx*4 - 4]
    DB 089h,044h,08Fh,0FCh ; 000054C4 mov dword ptr [edi + ecx*4 - 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 000054C8 lea eax, [ecx*4]
    DB 003h,0F0h ; 000054CF add esi, eax
    DB 003h,0F8h ; 000054D1 add edi, eax
    DB 0FFh,024h,095h,0DCh,054h,000h,010h ; 000054D3 jmp dword ptr [edx*4 + 0x100054dc]
    DB 08Bh,0FFh ; 000054DA mov edi, edi
    DB 0ECh ; 000054DC in al, dx
    DB 054h ; 000054DD push esp
    DB 000h,010h ; 000054DE add byte ptr [eax], dl
    DB 0F4h ; 000054E0 hlt
    DB 054h ; 000054E1 push esp
    DB 000h,010h ; 000054E2 add byte ptr [eax], dl
    DB 000h,055h,000h ; 000054E4 add byte ptr [ebp], dl
    DB 010h,014h,055h,000h,010h,08Bh,045h ; 000054E7 adc byte ptr [edx*2 + 0x458b1000], dl
    DB 008h,05Eh,05Fh ; 000054EE or byte ptr [esi + 0x5f], bl
    DB 0C9h ; 000054F1 leave
    DB 0C3h ; 000054F2 ret
    DB 090h ; 000054F3 nop
    DB 08Ah,006h ; 000054F4 mov al, byte ptr [esi]
    DB 088h,007h ; 000054F6 mov byte ptr [edi], al
    DB 08Bh,045h,008h ; 000054F8 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000054FB pop esi
    DB 05Fh ; 000054FC pop edi
    DB 0C9h ; 000054FD leave
    DB 0C3h ; 000054FE ret
    DB 090h ; 000054FF nop
    DB 08Ah,006h ; 00005500 mov al, byte ptr [esi]
    DB 088h,007h ; 00005502 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00005504 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00005507 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 0000550A mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000550D pop esi
    DB 05Fh ; 0000550E pop edi
    DB 0C9h ; 0000550F leave
    DB 0C3h ; 00005510 ret
    DB 08Dh,049h,000h ; 00005511 lea ecx, [ecx]
    DB 08Ah,006h ; 00005514 mov al, byte ptr [esi]
    DB 088h,007h ; 00005516 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00005518 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 0000551B mov byte ptr [edi + 1], al
    DB 08Ah,046h,002h ; 0000551E mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00005521 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 00005524 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00005527 pop esi
    DB 05Fh ; 00005528 pop edi
    DB 0C9h ; 00005529 leave
    DB 0C3h ; 0000552A ret
    DB 090h ; 0000552B nop
    DB 08Dh,074h,031h,0FCh ; 0000552C lea esi, [ecx + esi - 4]
    DB 08Dh,07Ch,039h,0FCh ; 00005530 lea edi, [ecx + edi - 4]
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00005534 test edi, 3
    DB 075h,024h ; 0000553A jne 0x5560
    DB 0C1h,0E9h,002h ; 0000553C shr ecx, 2
    DB 083h,0E2h,003h ; 0000553F and edx, 3
    DB 083h,0F9h,008h ; 00005542 cmp ecx, 8
    DB 072h,00Dh ; 00005545 jb 0x5554
    DB 0FDh ; 00005547 std
    DB 0F3h,0A5h ; 00005548 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 0000554A cld
    DB 0FFh,024h,095h,078h,056h,000h,010h ; 0000554B jmp dword ptr [edx*4 + 0x10005678]
    DB 08Bh,0FFh ; 00005552 mov edi, edi
    DB 0F7h,0D9h ; 00005554 neg ecx
    DB 0FFh,024h,08Dh,028h,056h,000h,010h ; 00005556 jmp dword ptr [ecx*4 + 0x10005628]
    DB 08Dh,049h,000h ; 0000555D lea ecx, [ecx]
    DB 08Bh,0C7h ; 00005560 mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 00005562 mov edx, 3
    DB 083h,0F9h,004h ; 00005567 cmp ecx, 4
    DB 072h,00Ch ; 0000556A jb 0x5578
    DB 083h,0E0h,003h ; 0000556C and eax, 3
    DB 02Bh,0C8h ; 0000556F sub ecx, eax
    DB 0FFh,024h,085h,07Ch,055h,000h,010h ; 00005571 jmp dword ptr [eax*4 + 0x1000557c]
    DB 0FFh,024h,08Dh,078h,056h,000h,010h ; 00005578 jmp dword ptr [ecx*4 + 0x10005678]
    DB 090h ; 0000557F nop
    DB 08Ch,055h,000h ; 00005580 mov word ptr [ebp], ss
    DB 010h,0B0h,055h,000h,010h,0D8h ; 00005583 adc byte ptr [eax - 0x27efffab], dh
    DB 055h ; 00005589 push ebp
    DB 000h,010h ; 0000558A add byte ptr [eax], dl
    DB 08Ah,046h,003h ; 0000558C mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 0000558F and edx, ecx
    DB 088h,047h,003h ; 00005591 mov byte ptr [edi + 3], al
    DB 083h,0EEh,001h ; 00005594 sub esi, 1
    DB 0C1h,0E9h,002h ; 00005597 shr ecx, 2
    DB 083h,0EFh,001h ; 0000559A sub edi, 1
    DB 083h,0F9h,008h ; 0000559D cmp ecx, 8
    DB 072h,0B2h ; 000055A0 jb 0x5554
    DB 0FDh ; 000055A2 std
    DB 0F3h,0A5h ; 000055A3 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 000055A5 cld
    DB 0FFh,024h,095h,078h,056h,000h,010h ; 000055A6 jmp dword ptr [edx*4 + 0x10005678]
    DB 08Dh,049h,000h ; 000055AD lea ecx, [ecx]
    DB 08Ah,046h,003h ; 000055B0 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 000055B3 and edx, ecx
    DB 088h,047h,003h ; 000055B5 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 000055B8 mov al, byte ptr [esi + 2]
    DB 0C1h,0E9h,002h ; 000055BB shr ecx, 2
    DB 088h,047h,002h ; 000055BE mov byte ptr [edi + 2], al
    DB 083h,0EEh,002h ; 000055C1 sub esi, 2
    DB 083h,0EFh,002h ; 000055C4 sub edi, 2
    DB 083h,0F9h,008h ; 000055C7 cmp ecx, 8
    DB 072h,088h ; 000055CA jb 0x5554
    DB 0FDh ; 000055CC std
    DB 0F3h,0A5h ; 000055CD rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 000055CF cld
    DB 0FFh,024h,095h,078h,056h,000h,010h ; 000055D0 jmp dword ptr [edx*4 + 0x10005678]
    DB 090h ; 000055D7 nop
    DB 08Ah,046h,003h ; 000055D8 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 000055DB and edx, ecx
    DB 088h,047h,003h ; 000055DD mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 000055E0 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 000055E3 mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 000055E6 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 000055E9 shr ecx, 2
    DB 088h,047h,001h ; 000055EC mov byte ptr [edi + 1], al
    DB 083h,0EEh,003h ; 000055EF sub esi, 3
    DB 083h,0EFh,003h ; 000055F2 sub edi, 3
    DB 083h,0F9h,008h ; 000055F5 cmp ecx, 8
    DB 00Fh,082h,056h,0FFh,0FFh,0FFh ; 000055F8 jb 0x5554
    DB 0FDh ; 000055FE std
    DB 0F3h,0A5h ; 000055FF rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 00005601 cld
    DB 0FFh,024h,095h,078h,056h,000h,010h ; 00005602 jmp dword ptr [edx*4 + 0x10005678]
    DB 08Dh,049h,000h ; 00005609 lea ecx, [ecx]
    DB 02Ch,056h ; 0000560C sub al, 0x56
    DB 000h,010h ; 0000560E add byte ptr [eax], dl
    DB 034h,056h ; 00005610 xor al, 0x56
    DB 000h,010h ; 00005612 add byte ptr [eax], dl
    DB 03Ch,056h ; 00005614 cmp al, 0x56
    DB 000h,010h ; 00005616 add byte ptr [eax], dl
    DB 044h ; 00005618 inc esp
    DB 056h ; 00005619 push esi
    DB 000h,010h ; 0000561A add byte ptr [eax], dl
    DB 04Ch ; 0000561C dec esp
    DB 056h ; 0000561D push esi
    DB 000h,010h ; 0000561E add byte ptr [eax], dl
    DB 054h ; 00005620 push esp
    DB 056h ; 00005621 push esi
    DB 000h,010h ; 00005622 add byte ptr [eax], dl
    DB 05Ch ; 00005624 pop esp
    DB 056h ; 00005625 push esi
    DB 000h,010h ; 00005626 add byte ptr [eax], dl
    DB 06Fh ; 00005628 outsd dx, dword ptr [esi]
    DB 056h ; 00005629 push esi
    DB 000h,010h ; 0000562A add byte ptr [eax], dl
    DB 08Bh,044h,08Eh,01Ch ; 0000562C mov eax, dword ptr [esi + ecx*4 + 0x1c]
    DB 089h,044h,08Fh,01Ch ; 00005630 mov dword ptr [edi + ecx*4 + 0x1c], eax
    DB 08Bh,044h,08Eh,018h ; 00005634 mov eax, dword ptr [esi + ecx*4 + 0x18]
    DB 089h,044h,08Fh,018h ; 00005638 mov dword ptr [edi + ecx*4 + 0x18], eax
    DB 08Bh,044h,08Eh,014h ; 0000563C mov eax, dword ptr [esi + ecx*4 + 0x14]
    DB 089h,044h,08Fh,014h ; 00005640 mov dword ptr [edi + ecx*4 + 0x14], eax
    DB 08Bh,044h,08Eh,010h ; 00005644 mov eax, dword ptr [esi + ecx*4 + 0x10]
    DB 089h,044h,08Fh,010h ; 00005648 mov dword ptr [edi + ecx*4 + 0x10], eax
    DB 08Bh,044h,08Eh,00Ch ; 0000564C mov eax, dword ptr [esi + ecx*4 + 0xc]
    DB 089h,044h,08Fh,00Ch ; 00005650 mov dword ptr [edi + ecx*4 + 0xc], eax
    DB 08Bh,044h,08Eh,008h ; 00005654 mov eax, dword ptr [esi + ecx*4 + 8]
    DB 089h,044h,08Fh,008h ; 00005658 mov dword ptr [edi + ecx*4 + 8], eax
    DB 08Bh,044h,08Eh,004h ; 0000565C mov eax, dword ptr [esi + ecx*4 + 4]
    DB 089h,044h,08Fh,004h ; 00005660 mov dword ptr [edi + ecx*4 + 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 00005664 lea eax, [ecx*4]
    DB 003h,0F0h ; 0000566B add esi, eax
    DB 003h,0F8h ; 0000566D add edi, eax
    DB 0FFh,024h,095h,078h,056h,000h,010h ; 0000566F jmp dword ptr [edx*4 + 0x10005678]
    DB 08Bh,0FFh ; 00005676 mov edi, edi
    DB 088h,056h,000h ; 00005678 mov byte ptr [esi], dl
    DB 010h,090h,056h,000h,010h,0A0h ; 0000567B adc byte ptr [eax - 0x5fefffaa], dl
    DB 056h ; 00005681 push esi
    DB 000h,010h ; 00005682 add byte ptr [eax], dl
    DB 0B4h,056h ; 00005684 mov ah, 0x56
    DB 000h,010h ; 00005686 add byte ptr [eax], dl
    DB 08Bh,045h,008h ; 00005688 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000568B pop esi
    DB 05Fh ; 0000568C pop edi
    DB 0C9h ; 0000568D leave
    DB 0C3h ; 0000568E ret
    DB 090h ; 0000568F nop
    DB 08Ah,046h,003h ; 00005690 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00005693 mov byte ptr [edi + 3], al
    DB 08Bh,045h,008h ; 00005696 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00005699 pop esi
    DB 05Fh ; 0000569A pop edi
    DB 0C9h ; 0000569B leave
    DB 0C3h ; 0000569C ret
    DB 08Dh,049h,000h ; 0000569D lea ecx, [ecx]
    DB 08Ah,046h,003h ; 000056A0 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 000056A3 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 000056A6 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 000056A9 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 000056AC mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000056AF pop esi
    DB 05Fh ; 000056B0 pop edi
    DB 0C9h ; 000056B1 leave
    DB 0C3h ; 000056B2 ret
    DB 090h ; 000056B3 nop
    DB 08Ah,046h,003h ; 000056B4 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 000056B7 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 000056BA mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 000056BD mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 000056C0 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 000056C3 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 000056C6 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000056C9 pop esi
    DB 05Fh ; 000056CA pop edi
    DB 0C9h ; 000056CB leave
    DB 0C3h ; 000056CC ret
    DB 055h ; 000056CD push ebp
    DB 08Bh,0ECh ; 000056CE mov ebp, esp
    DB 083h,0ECh,010h ; 000056D0 sub esp, 0x10
    DB 0A1h,050h,085h,000h,010h ; 000056D3 mov eax, dword ptr [0x10008550]
    DB 085h,0C0h ; 000056D8 test eax, eax
    DB 074h,007h ; 000056DA je 0x56e3
    DB 03Dh,04Eh,0E6h,040h,0BBh ; 000056DC cmp eax, 0xbb40e64e
    DB 075h,04Eh ; 000056E1 jne 0x5731
    DB 056h ; 000056E3 push esi
    DB 08Dh,045h,0F8h ; 000056E4 lea eax, [ebp - 8]
    DB 050h ; 000056E7 push eax
    DB 0FFh,015h,0E4h,060h,000h,010h ; 000056E8 call dword ptr [0x100060e4]
    DB 08Bh,075h,0FCh ; 000056EE mov esi, dword ptr [ebp - 4]
    DB 033h,075h,0F8h ; 000056F1 xor esi, dword ptr [ebp - 8]
    DB 0FFh,015h,0E0h,060h,000h,010h ; 000056F4 call dword ptr [0x100060e0]
    DB 033h,0F0h ; 000056FA xor esi, eax
    DB 0FFh,015h,010h,060h,000h,010h ; 000056FC call dword ptr [0x10006010]
    DB 033h,0F0h ; 00005702 xor esi, eax
    DB 0FFh,015h,0DCh,060h,000h,010h ; 00005704 call dword ptr [0x100060dc]
    DB 033h,0F0h ; 0000570A xor esi, eax
    DB 08Dh,045h,0F0h ; 0000570C lea eax, [ebp - 0x10]
    DB 050h ; 0000570F push eax
    DB 0FFh,015h,0D8h,060h,000h,010h ; 00005710 call dword ptr [0x100060d8]
    DB 08Bh,045h,0F4h ; 00005716 mov eax, dword ptr [ebp - 0xc]
    DB 033h,045h,0F0h ; 00005719 xor eax, dword ptr [ebp - 0x10]
    DB 033h,0F0h ; 0000571C xor esi, eax
    DB 089h,035h,050h,085h,000h,010h ; 0000571E mov dword ptr [0x10008550], esi
    DB 075h,00Ah ; 00005724 jne 0x5730
    DB 0C7h,005h,050h,085h,000h,010h,04Eh,0E6h,040h,0BBh ; 00005726 mov dword ptr [0x10008550], 0xbb40e64e
    DB 05Eh ; 00005730 pop esi
    DB 0C9h ; 00005731 leave
    DB 0C3h ; 00005732 ret
    DB 068h,018h,001h,000h,000h ; 00005733 push 0x118
    DB 068h,0E0h,070h,000h,010h ; 00005738 push 0x100070e0
    DB 0E8h,03Ah,0CCh,0FFh,0FFh ; 0000573D call 0x237c
    DB 0A1h,050h,085h,000h,010h ; 00005742 mov eax, dword ptr [0x10008550]
    DB 089h,045h,0E4h ; 00005747 mov dword ptr [ebp - 0x1c], eax
    DB 0A1h,0D4h,08Ch,000h,010h ; 0000574A mov eax, dword ptr [0x10008cd4]
    DB 033h,0C9h ; 0000574F xor ecx, ecx
    DB 03Bh,0C1h ; 00005751 cmp eax, ecx
    DB 074h,01Fh ; 00005753 je 0x5774
    DB 089h,04Dh,0FCh ; 00005755 mov dword ptr [ebp - 4], ecx
    DB 0FFh,075h,00Ch ; 00005758 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 0000575B push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 0000575E call eax
    DB 059h ; 00005760 pop ecx
    DB 059h ; 00005761 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00005762 or dword ptr [ebp - 4], 0xffffffff
    DB 0E9h,008h,001h,000h,000h ; 00005766 jmp 0x5873
    DB 033h,0C0h ; 0000576B xor eax, eax
    DB 040h ; 0000576D inc eax
    DB 0C3h ; 0000576E ret
    DB 08Bh,065h,0E8h ; 0000576F mov esp, dword ptr [ebp - 0x18]
    DB 0EBh,0EEh ; 00005772 jmp 0x5762
    DB 08Bh,045h,008h ; 00005774 mov eax, dword ptr [ebp + 8]
    DB 048h ; 00005777 dec eax
    DB 074h,016h ; 00005778 je 0x5790
    DB 0BFh,0BCh,070h,000h,010h ; 0000577A mov edi, 0x100070bc
    DB 0C7h,085h,0D8h,0FEh,0FFh,0FFh,008h,070h,000h,010h ; 0000577F mov dword ptr [ebp - 0x128], 0x10007008
    DB 0BEh,0D4h,000h,000h,000h ; 00005789 mov esi, 0xd4
    DB 0EBh,014h ; 0000578E jmp 0x57a4
    DB 0BFh,0E8h,06Fh,000h,010h ; 00005790 mov edi, 0x10006fe8
    DB 0C7h,085h,0D8h,0FEh,0FFh,0FFh,048h,06Fh,000h,010h ; 00005795 mov dword ptr [ebp - 0x128], 0x10006f48
    DB 0BEh,0B9h,000h,000h,000h ; 0000579F mov esi, 0xb9
    DB 088h,04Dh,0E0h ; 000057A4 mov byte ptr [ebp - 0x20], cl
    DB 068h,004h,001h,000h,000h ; 000057A7 push 0x104
    DB 08Dh,085h,0DCh,0FEh,0FFh,0FFh ; 000057AC lea eax, [ebp - 0x124]
    DB 050h ; 000057B2 push eax
    DB 051h ; 000057B3 push ecx
    DB 0FFh,015h,060h,060h,000h,010h ; 000057B4 call dword ptr [0x10006060]
    DB 085h,0C0h ; 000057BA test eax, eax
    DB 075h,013h ; 000057BC jne 0x57d1
    DB 068h,014h,066h,000h,010h ; 000057BE push 0x10006614
    DB 08Dh,085h,0DCh,0FEh,0FFh,0FFh ; 000057C3 lea eax, [ebp - 0x124]
    DB 050h ; 000057C9 push eax
    DB 0E8h,0E1h,0E4h,0FFh,0FFh ; 000057CA call 0x3cb0
    DB 059h ; 000057CF pop ecx
    DB 059h ; 000057D0 pop ecx
    DB 08Dh,09Dh,0DCh,0FEh,0FFh,0FFh ; 000057D1 lea ebx, [ebp - 0x124]
    DB 08Bh,0C3h ; 000057D7 mov eax, ebx
    DB 050h ; 000057D9 push eax
    DB 0E8h,0D1h,0E5h,0FFh,0FFh ; 000057DA call 0x3db0
    DB 059h ; 000057DF pop ecx
    DB 083h,0C0h,00Bh ; 000057E0 add eax, 0xb
    DB 083h,0F8h,03Ch ; 000057E3 cmp eax, 0x3c
    DB 076h,025h ; 000057E6 jbe 0x580d
    DB 08Bh,0C3h ; 000057E8 mov eax, ebx
    DB 050h ; 000057EA push eax
    DB 0E8h,0C0h,0E5h,0FFh,0FFh ; 000057EB call 0x3db0
    DB 08Bh,0D8h ; 000057F0 mov ebx, eax
    DB 08Dh,085h,0DCh,0FEh,0FFh,0FFh ; 000057F2 lea eax, [ebp - 0x124]
    DB 083h,0E8h,031h ; 000057F8 sub eax, 0x31
    DB 003h,0D8h ; 000057FB add ebx, eax
    DB 06Ah,003h ; 000057FD push 3
    DB 068h,010h,066h,000h,010h ; 000057FF push 0x10006610
    DB 053h ; 00005804 push ebx
    DB 0E8h,086h,0EDh,0FFh,0FFh ; 00005805 call 0x4590
    DB 083h,0C4h,010h ; 0000580A add esp, 0x10
    DB 053h ; 0000580D push ebx
    DB 0E8h,09Dh,0E5h,0FFh,0FFh ; 0000580E call 0x3db0
    DB 059h ; 00005813 pop ecx
    DB 08Dh,044h,030h,00Ch ; 00005814 lea eax, [eax + esi + 0xc]
    DB 083h,0C0h,003h ; 00005818 add eax, 3
    DB 083h,0E0h,0FCh ; 0000581B and eax, 0xfffffffc
    DB 0E8h,09Dh,0C9h,0FFh,0FFh ; 0000581E call 0x21c0
    DB 089h,065h,0E8h ; 00005823 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0F4h ; 00005826 mov esi, esp
    DB 057h ; 00005828 push edi
    DB 056h ; 00005829 push esi
    DB 0E8h,081h,0E4h,0FFh,0FFh ; 0000582A call 0x3cb0
    DB 0BFh,0F0h,065h,000h,010h ; 0000582F mov edi, 0x100065f0
    DB 057h ; 00005834 push edi
    DB 056h ; 00005835 push esi
    DB 0E8h,085h,0E4h,0FFh,0FFh ; 00005836 call 0x3cc0
    DB 068h,03Ch,06Fh,000h,010h ; 0000583B push 0x10006f3c
    DB 056h ; 00005840 push esi
    DB 0E8h,07Ah,0E4h,0FFh,0FFh ; 00005841 call 0x3cc0
    DB 053h ; 00005846 push ebx
    DB 056h ; 00005847 push esi
    DB 0E8h,073h,0E4h,0FFh,0FFh ; 00005848 call 0x3cc0
    DB 057h ; 0000584D push edi
    DB 056h ; 0000584E push esi
    DB 0E8h,06Ch,0E4h,0FFh,0FFh ; 0000584F call 0x3cc0
    DB 0FFh,0B5h,0D8h,0FEh,0FFh,0FFh ; 00005854 push dword ptr [ebp - 0x128]
    DB 056h ; 0000585A push esi
    DB 0E8h,060h,0E4h,0FFh,0FFh ; 0000585B call 0x3cc0
    DB 068h,010h,020h,001h,000h ; 00005860 push 0x12010
    DB 068h,0C8h,065h,000h,010h ; 00005865 push 0x100065c8
    DB 056h ; 0000586A push esi
    DB 0E8h,027h,0ECh,0FFh,0FFh ; 0000586B call 0x4497
    DB 083h,0C4h,03Ch ; 00005870 add esp, 0x3c
    DB 06Ah,003h ; 00005873 push 3
    DB 0E8h,02Bh,0BDh,0FFh,0FFh ; 00005875 call 0x15a5
    DB 0CCh ; 0000587A int3
    DB 0CCh ; 0000587B int3
    DB 0CCh ; 0000587C int3
    DB 0CCh ; 0000587D int3
    DB 0CCh ; 0000587E int3
    DB 0CCh ; 0000587F int3
    DB 055h ; 00005880 push ebp
    DB 08Bh,0ECh ; 00005881 mov ebp, esp
    DB 057h ; 00005883 push edi
    DB 056h ; 00005884 push esi
    DB 053h ; 00005885 push ebx
    DB 08Bh,075h,00Ch ; 00005886 mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,07Dh,008h ; 00005889 mov edi, dword ptr [ebp + 8]
    DB 0B0h,0FFh ; 0000588C mov al, 0xff
    DB 08Bh,0FFh ; 0000588E mov edi, edi
    DB 00Ah,0C0h ; 00005890 or al, al
    DB 074h,032h ; 00005892 je 0x58c6
    DB 08Ah,006h ; 00005894 mov al, byte ptr [esi]
    DB 083h,0C6h,001h ; 00005896 add esi, 1
    DB 08Ah,027h ; 00005899 mov ah, byte ptr [edi]
    DB 083h,0C7h,001h ; 0000589B add edi, 1
    DB 038h,0C4h ; 0000589E cmp ah, al
    DB 074h,0EEh ; 000058A0 je 0x5890
    DB 02Ch,041h ; 000058A2 sub al, 0x41
    DB 03Ch,01Ah ; 000058A4 cmp al, 0x1a
    DB 01Ah,0C9h ; 000058A6 sbb cl, cl
    DB 080h,0E1h,020h ; 000058A8 and cl, 0x20
    DB 002h,0C1h ; 000058AB add al, cl
    DB 004h,041h ; 000058AD add al, 0x41
    DB 086h,0E0h ; 000058AF xchg al, ah
    DB 02Ch,041h ; 000058B1 sub al, 0x41
    DB 03Ch,01Ah ; 000058B3 cmp al, 0x1a
    DB 01Ah,0C9h ; 000058B5 sbb cl, cl
    DB 080h,0E1h,020h ; 000058B7 and cl, 0x20
    DB 002h,0C1h ; 000058BA add al, cl
    DB 004h,041h ; 000058BC add al, 0x41
    DB 038h,0E0h ; 000058BE cmp al, ah
    DB 074h,0CEh ; 000058C0 je 0x5890
    DB 01Ah,0C0h ; 000058C2 sbb al, al
    DB 01Ch,0FFh ; 000058C4 sbb al, 0xff
    DB 00Fh,0BEh,0C0h ; 000058C6 movsx eax, al
    DB 05Bh ; 000058C9 pop ebx
    DB 05Eh ; 000058CA pop esi
    DB 05Fh ; 000058CB pop edi
    DB 0C9h ; 000058CC leave
    DB 0C3h ; 000058CD ret
    DB 055h ; 000058CE push ebp
    DB 08Bh,0ECh ; 000058CF mov ebp, esp
    DB 083h,0ECh,04Ch ; 000058D1 sub esp, 0x4c
    DB 053h ; 000058D4 push ebx
    DB 056h ; 000058D5 push esi
    DB 057h ; 000058D6 push edi
    DB 06Ah,004h ; 000058D7 push 4
    DB 058h ; 000058D9 pop eax
    DB 0E8h,0E1h,0C8h,0FFh,0FFh ; 000058DA call 0x21c0
    DB 08Bh,0F4h ; 000058DF mov esi, esp
    DB 06Ah,01Ch ; 000058E1 push 0x1c
    DB 08Dh,045h,0D8h ; 000058E3 lea eax, [ebp - 0x28]
    DB 050h ; 000058E6 push eax
    DB 056h ; 000058E7 push esi
    DB 0FFh,015h,0B4h,060h,000h,010h ; 000058E8 call dword ptr [0x100060b4]
    DB 085h,0C0h ; 000058EE test eax, eax
    DB 074h,077h ; 000058F0 je 0x5969
    DB 08Bh,05Dh,0DCh ; 000058F2 mov ebx, dword ptr [ebp - 0x24]
    DB 08Dh,045h,0B4h ; 000058F5 lea eax, [ebp - 0x4c]
    DB 050h ; 000058F8 push eax
    DB 0FFh,015h,00Ch,060h,000h,010h ; 000058F9 call dword ptr [0x1000600c]
    DB 08Bh,04Dh,0B8h ; 000058FF mov ecx, dword ptr [ebp - 0x48]
    DB 0A1h,020h,089h,000h,010h ; 00005902 mov eax, dword ptr [0x10008920]
    DB 08Dh,079h,0FFh ; 00005907 lea edi, [ecx - 1]
    DB 0F7h,0D7h ; 0000590A not edi
    DB 023h,0FEh ; 0000590C and edi, esi
    DB 02Bh,0F9h ; 0000590E sub edi, ecx
    DB 08Bh,0F0h ; 00005910 mov esi, eax
    DB 04Eh ; 00005912 dec esi
    DB 0F7h,0DEh ; 00005913 neg esi
    DB 01Bh,0F6h ; 00005915 sbb esi, esi
    DB 083h,0E6h,0F1h ; 00005917 and esi, 0xfffffff1
    DB 083h,0C6h,011h ; 0000591A add esi, 0x11
    DB 00Fh,0AFh,0F1h ; 0000591D imul esi, ecx
    DB 003h,0F3h ; 00005920 add esi, ebx
    DB 03Bh,0FEh ; 00005922 cmp edi, esi
    DB 089h,04Dh,0F8h ; 00005924 mov dword ptr [ebp - 8], ecx
    DB 072h,040h ; 00005927 jb 0x5969
    DB 083h,0F8h,001h ; 00005929 cmp eax, 1
    DB 074h,05Ch ; 0000592C je 0x598a
    DB 089h,05Dh,0FCh ; 0000592E mov dword ptr [ebp - 4], ebx
    DB 0BBh,000h,010h,000h,000h ; 00005931 mov ebx, 0x1000
    DB 06Ah,01Ch ; 00005936 push 0x1c
    DB 08Dh,045h,0D8h ; 00005938 lea eax, [ebp - 0x28]
    DB 050h ; 0000593B push eax
    DB 0FFh,075h,0FCh ; 0000593C push dword ptr [ebp - 4]
    DB 0FFh,015h,0B4h,060h,000h,010h ; 0000593F call dword ptr [0x100060b4]
    DB 085h,0C0h ; 00005945 test eax, eax
    DB 074h,020h ; 00005947 je 0x5969
    DB 08Bh,045h,0E4h ; 00005949 mov eax, dword ptr [ebp - 0x1c]
    DB 001h,045h,0FCh ; 0000594C add dword ptr [ebp - 4], eax
    DB 085h,05Dh,0E8h ; 0000594F test dword ptr [ebp - 0x18], ebx
    DB 074h,0E2h ; 00005952 je 0x5936
    DB 0F6h,045h,0EDh,001h ; 00005954 test byte ptr [ebp - 0x13], 1
    DB 08Bh,045h,0D8h ; 00005958 mov eax, dword ptr [ebp - 0x28]
    DB 089h,045h,0FCh ; 0000595B mov dword ptr [ebp - 4], eax
    DB 074h,005h ; 0000595E je 0x5965
    DB 033h,0C0h ; 00005960 xor eax, eax
    DB 040h ; 00005962 inc eax
    DB 0EBh,044h ; 00005963 jmp 0x59a9
    DB 03Bh,0F8h ; 00005965 cmp edi, eax
    DB 073h,004h ; 00005967 jae 0x596d
    DB 033h,0C0h ; 00005969 xor eax, eax
    DB 0EBh,03Ch ; 0000596B jmp 0x59a9
    DB 03Bh,0C6h ; 0000596D cmp eax, esi
    DB 073h,003h ; 0000596F jae 0x5974
    DB 089h,075h,0FCh ; 00005971 mov dword ptr [ebp - 4], esi
    DB 06Ah,004h ; 00005974 push 4
    DB 053h ; 00005976 push ebx
    DB 0FFh,075h,0F8h ; 00005977 push dword ptr [ebp - 8]
    DB 0FFh,075h,0FCh ; 0000597A push dword ptr [ebp - 4]
    DB 0FFh,015h,0A0h,060h,000h,010h ; 0000597D call dword ptr [0x100060a0]
    DB 0A1h,020h,089h,000h,010h ; 00005983 mov eax, dword ptr [0x10008920]
    DB 0EBh,003h ; 00005988 jmp 0x598d
    DB 089h,07Dh,0FCh ; 0000598A mov dword ptr [ebp - 4], edi
    DB 048h ; 0000598D dec eax
    DB 0F7h,0D8h ; 0000598E neg eax
    DB 01Bh,0C0h ; 00005990 sbb eax, eax
    DB 025h,003h,001h,000h,000h ; 00005992 and eax, 0x103
    DB 08Dh,04Dh,0F4h ; 00005997 lea ecx, [ebp - 0xc]
    DB 051h ; 0000599A push ecx
    DB 040h ; 0000599B inc eax
    DB 050h ; 0000599C push eax
    DB 0FFh,075h,0F8h ; 0000599D push dword ptr [ebp - 8]
    DB 0FFh,075h,0FCh ; 000059A0 push dword ptr [ebp - 4]
    DB 0FFh,015h,0E8h,060h,000h,010h ; 000059A3 call dword ptr [0x100060e8]
    DB 08Dh,065h,0A8h ; 000059A9 lea esp, [ebp - 0x58]
    DB 05Fh ; 000059AC pop edi
    DB 05Eh ; 000059AD pop esi
    DB 05Bh ; 000059AE pop ebx
    DB 0C9h ; 000059AF leave
    DB 0C3h ; 000059B0 ret
    DB 056h ; 000059B1 push esi
    DB 057h ; 000059B2 push edi
    DB 0E8h,046h,0BCh,0FFh,0FFh ; 000059B3 call 0x15fe
    DB 08Bh,078h,064h ; 000059B8 mov edi, dword ptr [eax + 0x64]
    DB 03Bh,03Dh,00Ch,083h,000h,010h ; 000059BB cmp edi, dword ptr [0x1000830c]
    DB 074h,007h ; 000059C1 je 0x59ca
    DB 0E8h,0C0h,0D0h,0FFh,0FFh ; 000059C3 call 0x2a88
    DB 08Bh,0F8h ; 000059C8 mov edi, eax
    DB 08Bh,074h,024h,00Ch ; 000059CA mov esi, dword ptr [esp + 0xc]
    DB 083h,07Fh,028h,001h ; 000059CE cmp dword ptr [edi + 0x28], 1
    DB 00Fh,0B6h,006h ; 000059D2 movzx eax, byte ptr [esi]
    DB 07Eh,00Eh ; 000059D5 jle 0x59e5
    DB 06Ah,008h ; 000059D7 push 8
    DB 050h ; 000059D9 push eax
    DB 057h ; 000059DA push edi
    DB 0E8h,065h,002h,000h,000h ; 000059DB call 0x5c45
    DB 083h,0C4h,00Ch ; 000059E0 add esp, 0xc
    DB 0EBh,00Ah ; 000059E3 jmp 0x59ef
    DB 08Bh,04Fh,048h ; 000059E5 mov ecx, dword ptr [edi + 0x48]
    DB 00Fh,0B6h,004h,041h ; 000059E8 movzx eax, byte ptr [ecx + eax*2]
    DB 083h,0E0h,008h ; 000059EC and eax, 8
    DB 085h,0C0h ; 000059EF test eax, eax
    DB 074h,003h ; 000059F1 je 0x59f6
    DB 046h ; 000059F3 inc esi
    DB 0EBh,0D8h ; 000059F4 jmp 0x59ce
    DB 00Fh,0B6h,00Eh ; 000059F6 movzx ecx, byte ptr [esi]
    DB 046h ; 000059F9 inc esi
    DB 083h,0F9h,02Dh ; 000059FA cmp ecx, 0x2d
    DB 08Bh,0D1h ; 000059FD mov edx, ecx
    DB 074h,005h ; 000059FF je 0x5a06
    DB 083h,0F9h,02Bh ; 00005A01 cmp ecx, 0x2b
    DB 075h,004h ; 00005A04 jne 0x5a0a
    DB 00Fh,0B6h,00Eh ; 00005A06 movzx ecx, byte ptr [esi]
    DB 046h ; 00005A09 inc esi
    DB 033h,0C0h ; 00005A0A xor eax, eax
    DB 083h,0F9h,030h ; 00005A0C cmp ecx, 0x30
    DB 07Ch,00Ah ; 00005A0F jl 0x5a1b
    DB 083h,0F9h,039h ; 00005A11 cmp ecx, 0x39
    DB 07Fh,005h ; 00005A14 jg 0x5a1b
    DB 083h,0E9h,030h ; 00005A16 sub ecx, 0x30
    DB 0EBh,003h ; 00005A19 jmp 0x5a1e
    DB 083h,0C9h,0FFh ; 00005A1B or ecx, 0xffffffff
    DB 083h,0F9h,0FFh ; 00005A1E cmp ecx, -1
    DB 074h,00Ch ; 00005A21 je 0x5a2f
    DB 08Dh,004h,080h ; 00005A23 lea eax, [eax + eax*4]
    DB 08Dh,004h,041h ; 00005A26 lea eax, [ecx + eax*2]
    DB 00Fh,0B6h,00Eh ; 00005A29 movzx ecx, byte ptr [esi]
    DB 046h ; 00005A2C inc esi
    DB 0EBh,0DDh ; 00005A2D jmp 0x5a0c
    DB 083h,0FAh,02Dh ; 00005A2F cmp edx, 0x2d
    DB 05Fh ; 00005A32 pop edi
    DB 05Eh ; 00005A33 pop esi
    DB 075h,002h ; 00005A34 jne 0x5a38
    DB 0F7h,0D8h ; 00005A36 neg eax
    DB 0C3h ; 00005A38 ret
    DB 055h ; 00005A39 push ebp
    DB 08Bh,0ECh ; 00005A3A mov ebp, esp
    DB 083h,0ECh,00Ch ; 00005A3C sub esp, 0xc
    DB 0A1h,050h,085h,000h,010h ; 00005A3F mov eax, dword ptr [0x10008550]
    DB 06Ah,006h ; 00005A44 push 6
    DB 089h,045h,0FCh ; 00005A46 mov dword ptr [ebp - 4], eax
    DB 08Dh,045h,0F4h ; 00005A49 lea eax, [ebp - 0xc]
    DB 050h ; 00005A4C push eax
    DB 068h,004h,010h,000h,000h ; 00005A4D push 0x1004
    DB 0FFh,075h,008h ; 00005A52 push dword ptr [ebp + 8]
    DB 0C6h,045h,0FAh,000h ; 00005A55 mov byte ptr [ebp - 6], 0
    DB 0FFh,015h,0C0h,060h,000h,010h ; 00005A59 call dword ptr [0x100060c0]
    DB 085h,0C0h ; 00005A5F test eax, eax
    DB 075h,005h ; 00005A61 jne 0x5a68
    DB 083h,0C8h,0FFh ; 00005A63 or eax, 0xffffffff
    DB 0EBh,00Ah ; 00005A66 jmp 0x5a72
    DB 08Dh,045h,0F4h ; 00005A68 lea eax, [ebp - 0xc]
    DB 050h ; 00005A6B push eax
    DB 0E8h,040h,0FFh,0FFh,0FFh ; 00005A6C call 0x59b1
    DB 059h ; 00005A71 pop ecx
    DB 08Bh,04Dh,0FCh ; 00005A72 mov ecx, dword ptr [ebp - 4]
    DB 0E8h,06Bh,0ECh,0FFh,0FFh ; 00005A75 call 0x46e5
    DB 0C9h ; 00005A7A leave
    DB 0C3h ; 00005A7B ret
    DB 06Ah,038h ; 00005A7C push 0x38
    DB 068h,030h,071h,000h,010h ; 00005A7E push 0x10007130
    DB 0E8h,0F4h,0C8h,0FFh,0FFh ; 00005A83 call 0x237c
    DB 0A1h,050h,085h,000h,010h ; 00005A88 mov eax, dword ptr [0x10008550]
    DB 089h,045h,0E4h ; 00005A8D mov dword ptr [ebp - 0x1c], eax
    DB 033h,0FFh ; 00005A90 xor edi, edi
    DB 089h,07Dh,0CCh ; 00005A92 mov dword ptr [ebp - 0x34], edi
    DB 089h,07Dh,0BCh ; 00005A95 mov dword ptr [ebp - 0x44], edi
    DB 08Bh,045h,014h ; 00005A98 mov eax, dword ptr [ebp + 0x14]
    DB 08Bh,018h ; 00005A9B mov ebx, dword ptr [eax]
    DB 089h,05Dh,0C0h ; 00005A9D mov dword ptr [ebp - 0x40], ebx
    DB 089h,07Dh,0C4h ; 00005AA0 mov dword ptr [ebp - 0x3c], edi
    DB 08Bh,045h,008h ; 00005AA3 mov eax, dword ptr [ebp + 8]
    DB 03Bh,045h,00Ch ; 00005AA6 cmp eax, dword ptr [ebp + 0xc]
    DB 00Fh,084h,073h,001h,000h,000h ; 00005AA9 je 0x5c22
    DB 08Dh,04Dh,0D0h ; 00005AAF lea ecx, [ebp - 0x30]
    DB 051h ; 00005AB2 push ecx
    DB 050h ; 00005AB3 push eax
    DB 08Bh,035h,09Ch,060h,000h,010h ; 00005AB4 mov esi, dword ptr [0x1000609c]
    DB 0FFh,0D6h ; 00005ABA call esi
    DB 085h,0C0h ; 00005ABC test eax, eax
    DB 074h,020h ; 00005ABE je 0x5ae0
    DB 083h,07Dh,0D0h,001h ; 00005AC0 cmp dword ptr [ebp - 0x30], 1
    DB 075h,01Ah ; 00005AC4 jne 0x5ae0
    DB 08Dh,045h,0D0h ; 00005AC6 lea eax, [ebp - 0x30]
    DB 050h ; 00005AC9 push eax
    DB 0FFh,075h,00Ch ; 00005ACA push dword ptr [ebp + 0xc]
    DB 0FFh,0D6h ; 00005ACD call esi
    DB 085h,0C0h ; 00005ACF test eax, eax
    DB 074h,00Dh ; 00005AD1 je 0x5ae0
    DB 083h,07Dh,0D0h,001h ; 00005AD3 cmp dword ptr [ebp - 0x30], 1
    DB 075h,007h ; 00005AD7 jne 0x5ae0
    DB 0C7h,045h,0C4h,001h,000h,000h,000h ; 00005AD9 mov dword ptr [ebp - 0x3c], 1
    DB 039h,07Dh,0C4h ; 00005AE0 cmp dword ptr [ebp - 0x3c], edi
    DB 074h,01Ah ; 00005AE3 je 0x5aff
    DB 083h,0FBh,0FFh ; 00005AE5 cmp ebx, -1
    DB 074h,004h ; 00005AE8 je 0x5aee
    DB 08Bh,0F3h ; 00005AEA mov esi, ebx
    DB 0EBh,00Ch ; 00005AEC jmp 0x5afa
    DB 0FFh,075h,010h ; 00005AEE push dword ptr [ebp + 0x10]
    DB 0E8h,0BAh,0E2h,0FFh,0FFh ; 00005AF1 call 0x3db0
    DB 059h ; 00005AF6 pop ecx
    DB 08Bh,0F0h ; 00005AF7 mov esi, eax
    DB 046h ; 00005AF9 inc esi
    DB 089h,075h,0C8h ; 00005AFA mov dword ptr [ebp - 0x38], esi
    DB 0EBh,003h ; 00005AFD jmp 0x5b02
    DB 08Bh,075h,0C8h ; 00005AFF mov esi, dword ptr [ebp - 0x38]
    DB 039h,07Dh,0C4h ; 00005B02 cmp dword ptr [ebp - 0x3c], edi
    DB 075h,01Ah ; 00005B05 jne 0x5b21
    DB 057h ; 00005B07 push edi
    DB 057h ; 00005B08 push edi
    DB 053h ; 00005B09 push ebx
    DB 0FFh,075h,010h ; 00005B0A push dword ptr [ebp + 0x10]
    DB 06Ah,001h ; 00005B0D push 1
    DB 0FFh,075h,008h ; 00005B0F push dword ptr [ebp + 8]
    DB 0FFh,015h,0C8h,060h,000h,010h ; 00005B12 call dword ptr [0x100060c8]
    DB 08Bh,0F0h ; 00005B18 mov esi, eax
    DB 089h,075h,0C8h ; 00005B1A mov dword ptr [ebp - 0x38], esi
    DB 03Bh,0F7h ; 00005B1D cmp esi, edi
    DB 074h,058h ; 00005B1F je 0x5b79
    DB 089h,07Dh,0FCh ; 00005B21 mov dword ptr [ebp - 4], edi
    DB 08Dh,004h,036h ; 00005B24 lea eax, [esi + esi]
    DB 083h,0C0h,003h ; 00005B27 add eax, 3
    DB 083h,0E0h,0FCh ; 00005B2A and eax, 0xfffffffc
    DB 0E8h,08Eh,0C6h,0FFh,0FFh ; 00005B2D call 0x21c0
    DB 089h,065h,0E8h ; 00005B32 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0DCh ; 00005B35 mov ebx, esp
    DB 089h,05Dh,0B8h ; 00005B37 mov dword ptr [ebp - 0x48], ebx
    DB 08Dh,004h,036h ; 00005B3A lea eax, [esi + esi]
    DB 050h ; 00005B3D push eax
    DB 057h ; 00005B3E push edi
    DB 053h ; 00005B3F push ebx
    DB 0E8h,0ABh,0DFh,0FFh,0FFh ; 00005B40 call 0x3af0
    DB 083h,0C4h,00Ch ; 00005B45 add esp, 0xc
    DB 083h,04Dh,0FCh,0FFh ; 00005B48 or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,017h ; 00005B4C jmp 0x5b65
    DB 033h,0C0h ; 00005B4E xor eax, eax
    DB 040h ; 00005B50 inc eax
    DB 0C3h ; 00005B51 ret
    DB 08Bh,065h,0E8h ; 00005B52 mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,074h,0FDh,0FFh,0FFh ; 00005B55 call 0x58ce
    DB 033h,0FFh ; 00005B5A xor edi, edi
    DB 033h,0DBh ; 00005B5C xor ebx, ebx
    DB 083h,04Dh,0FCh,0FFh ; 00005B5E or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,075h,0C8h ; 00005B62 mov esi, dword ptr [ebp - 0x38]
    DB 03Bh,0DFh ; 00005B65 cmp ebx, edi
    DB 075h,01Eh ; 00005B67 jne 0x5b87
    DB 056h ; 00005B69 push esi
    DB 06Ah,002h ; 00005B6A push 2
    DB 0E8h,0D4h,0BDh,0FFh,0FFh ; 00005B6C call 0x1945
    DB 059h ; 00005B71 pop ecx
    DB 059h ; 00005B72 pop ecx
    DB 08Bh,0D8h ; 00005B73 mov ebx, eax
    DB 03Bh,0DFh ; 00005B75 cmp ebx, edi
    DB 075h,007h ; 00005B77 jne 0x5b80
    DB 033h,0C0h ; 00005B79 xor eax, eax
    DB 0E9h,0B4h,000h,000h,000h ; 00005B7B jmp 0x5c34
    DB 0C7h,045h,0BCh,001h,000h,000h,000h ; 00005B80 mov dword ptr [ebp - 0x44], 1
    DB 056h ; 00005B87 push esi
    DB 053h ; 00005B88 push ebx
    DB 0FFh,075h,0C0h ; 00005B89 push dword ptr [ebp - 0x40]
    DB 0FFh,075h,010h ; 00005B8C push dword ptr [ebp + 0x10]
    DB 06Ah,001h ; 00005B8F push 1
    DB 0FFh,075h,008h ; 00005B91 push dword ptr [ebp + 8]
    DB 0FFh,015h,0C8h,060h,000h,010h ; 00005B94 call dword ptr [0x100060c8]
    DB 085h,0C0h ; 00005B9A test eax, eax
    DB 00Fh,084h,083h,000h,000h,000h ; 00005B9C je 0x5c25
    DB 039h,07Dh,018h ; 00005BA2 cmp dword ptr [ebp + 0x18], edi
    DB 074h,020h ; 00005BA5 je 0x5bc7
    DB 057h ; 00005BA7 push edi
    DB 057h ; 00005BA8 push edi
    DB 0FFh,075h,01Ch ; 00005BA9 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 00005BAC push dword ptr [ebp + 0x18]
    DB 056h ; 00005BAF push esi
    DB 053h ; 00005BB0 push ebx
    DB 057h ; 00005BB1 push edi
    DB 0FFh,075h,00Ch ; 00005BB2 push dword ptr [ebp + 0xc]
    DB 0FFh,015h,070h,060h,000h,010h ; 00005BB5 call dword ptr [0x10006070]
    DB 085h,0C0h ; 00005BBB test eax, eax
    DB 074h,066h ; 00005BBD je 0x5c25
    DB 08Bh,045h,018h ; 00005BBF mov eax, dword ptr [ebp + 0x18]
    DB 089h,045h,0CCh ; 00005BC2 mov dword ptr [ebp - 0x34], eax
    DB 0EBh,05Eh ; 00005BC5 jmp 0x5c25
    DB 039h,07Dh,0C4h ; 00005BC7 cmp dword ptr [ebp - 0x3c], edi
    DB 075h,016h ; 00005BCA jne 0x5be2
    DB 057h ; 00005BCC push edi
    DB 057h ; 00005BCD push edi
    DB 057h ; 00005BCE push edi
    DB 057h ; 00005BCF push edi
    DB 056h ; 00005BD0 push esi
    DB 053h ; 00005BD1 push ebx
    DB 057h ; 00005BD2 push edi
    DB 0FFh,075h,00Ch ; 00005BD3 push dword ptr [ebp + 0xc]
    DB 0FFh,015h,070h,060h,000h,010h ; 00005BD6 call dword ptr [0x10006070]
    DB 08Bh,0F0h ; 00005BDC mov esi, eax
    DB 03Bh,0F7h ; 00005BDE cmp esi, edi
    DB 074h,043h ; 00005BE0 je 0x5c25
    DB 056h ; 00005BE2 push esi
    DB 06Ah,001h ; 00005BE3 push 1
    DB 0E8h,05Bh,0BDh,0FFh,0FFh ; 00005BE5 call 0x1945
    DB 059h ; 00005BEA pop ecx
    DB 059h ; 00005BEB pop ecx
    DB 089h,045h,0CCh ; 00005BEC mov dword ptr [ebp - 0x34], eax
    DB 03Bh,0C7h ; 00005BEF cmp eax, edi
    DB 074h,032h ; 00005BF1 je 0x5c25
    DB 057h ; 00005BF3 push edi
    DB 057h ; 00005BF4 push edi
    DB 056h ; 00005BF5 push esi
    DB 050h ; 00005BF6 push eax
    DB 056h ; 00005BF7 push esi
    DB 053h ; 00005BF8 push ebx
    DB 057h ; 00005BF9 push edi
    DB 0FFh,075h,00Ch ; 00005BFA push dword ptr [ebp + 0xc]
    DB 0FFh,015h,070h,060h,000h,010h ; 00005BFD call dword ptr [0x10006070]
    DB 03Bh,0C7h ; 00005C03 cmp eax, edi
    DB 075h,00Eh ; 00005C05 jne 0x5c15
    DB 0FFh,075h,0CCh ; 00005C07 push dword ptr [ebp - 0x34]
    DB 0E8h,0C5h,0BCh,0FFh,0FFh ; 00005C0A call 0x18d4
    DB 059h ; 00005C0F pop ecx
    DB 089h,07Dh,0CCh ; 00005C10 mov dword ptr [ebp - 0x34], edi
    DB 0EBh,010h ; 00005C13 jmp 0x5c25
    DB 083h,07Dh,0C0h,0FFh ; 00005C15 cmp dword ptr [ebp - 0x40], -1
    DB 074h,00Ah ; 00005C19 je 0x5c25
    DB 08Bh,04Dh,014h ; 00005C1B mov ecx, dword ptr [ebp + 0x14]
    DB 089h,001h ; 00005C1E mov dword ptr [ecx], eax
    DB 0EBh,003h ; 00005C20 jmp 0x5c25
    DB 08Bh,05Dh,0B8h ; 00005C22 mov ebx, dword ptr [ebp - 0x48]
    DB 039h,07Dh,0BCh ; 00005C25 cmp dword ptr [ebp - 0x44], edi
    DB 074h,007h ; 00005C28 je 0x5c31
    DB 053h ; 00005C2A push ebx
    DB 0E8h,0A4h,0BCh,0FFh,0FFh ; 00005C2B call 0x18d4
    DB 059h ; 00005C30 pop ecx
    DB 08Bh,045h,0CCh ; 00005C31 mov eax, dword ptr [ebp - 0x34]
    DB 08Dh,065h,0ACh ; 00005C34 lea esp, [ebp - 0x54]
    DB 08Bh,04Dh,0E4h ; 00005C37 mov ecx, dword ptr [ebp - 0x1c]
    DB 0E8h,0A6h,0EAh,0FFh,0FFh ; 00005C3A call 0x46e5
    DB 0E8h,073h,0C7h,0FFh,0FFh ; 00005C3F call 0x23b7
    DB 0C3h ; 00005C44 ret
    DB 055h ; 00005C45 push ebp
    DB 08Bh,0ECh ; 00005C46 mov ebp, esp
    DB 051h ; 00005C48 push ecx
    DB 08Bh,045h,00Ch ; 00005C49 mov eax, dword ptr [ebp + 0xc]
    DB 08Dh,048h,001h ; 00005C4C lea ecx, [eax + 1]
    DB 081h,0F9h,000h,001h,000h,000h ; 00005C4F cmp ecx, 0x100
    DB 08Bh,04Dh,008h ; 00005C55 mov ecx, dword ptr [ebp + 8]
    DB 077h,009h ; 00005C58 ja 0x5c63
    DB 08Bh,049h,048h ; 00005C5A mov ecx, dword ptr [ecx + 0x48]
    DB 00Fh,0B7h,004h,041h ; 00005C5D movzx eax, word ptr [ecx + eax*2]
    DB 0EBh,054h ; 00005C61 jmp 0x5cb7
    DB 056h ; 00005C63 push esi
    DB 08Bh,0D0h ; 00005C64 mov edx, eax
    DB 0C1h,0FAh,008h ; 00005C66 sar edx, 8
    DB 057h ; 00005C69 push edi
    DB 08Bh,079h,048h ; 00005C6A mov edi, dword ptr [ecx + 0x48]
    DB 00Fh,0B6h,0F2h ; 00005C6D movzx esi, dl
    DB 0F6h,044h,077h,001h,080h ; 00005C70 test byte ptr [edi + esi*2 + 1], 0x80
    DB 05Fh ; 00005C75 pop edi
    DB 05Eh ; 00005C76 pop esi
    DB 074h,00Fh ; 00005C77 je 0x5c88
    DB 06Ah,002h ; 00005C79 push 2
    DB 088h,045h,0FDh ; 00005C7B mov byte ptr [ebp - 3], al
    DB 088h,055h,0FCh ; 00005C7E mov byte ptr [ebp - 4], dl
    DB 0C6h,045h,0FEh,000h ; 00005C81 mov byte ptr [ebp - 2], 0
    DB 058h ; 00005C85 pop eax
    DB 0EBh,00Ah ; 00005C86 jmp 0x5c92
    DB 088h,045h,0FCh ; 00005C88 mov byte ptr [ebp - 4], al
    DB 033h,0C0h ; 00005C8B xor eax, eax
    DB 0C6h,045h,0FDh,000h ; 00005C8D mov byte ptr [ebp - 3], 0
    DB 040h ; 00005C91 inc eax
    DB 06Ah,001h ; 00005C92 push 1
    DB 0FFh,071h,014h ; 00005C94 push dword ptr [ecx + 0x14]
    DB 0FFh,071h,004h ; 00005C97 push dword ptr [ecx + 4]
    DB 08Dh,04Dh,00Eh ; 00005C9A lea ecx, [ebp + 0xe]
    DB 051h ; 00005C9D push ecx
    DB 050h ; 00005C9E push eax
    DB 08Dh,045h,0FCh ; 00005C9F lea eax, [ebp - 4]
    DB 050h ; 00005CA2 push eax
    DB 06Ah,001h ; 00005CA3 push 1
    DB 0E8h,0DEh,0F0h,0FFh,0FFh ; 00005CA5 call 0x4d88
    DB 083h,0C4h,01Ch ; 00005CAA add esp, 0x1c
    DB 085h,0C0h ; 00005CAD test eax, eax
    DB 075h,002h ; 00005CAF jne 0x5cb3
    DB 0C9h ; 00005CB1 leave
    DB 0C3h ; 00005CB2 ret
    DB 00Fh,0B7h,045h,00Eh ; 00005CB3 movzx eax, word ptr [ebp + 0xe]
    DB 023h,045h,010h ; 00005CB7 and eax, dword ptr [ebp + 0x10]
    DB 0C9h ; 00005CBA leave
    DB 0C3h ; 00005CBB ret
    DB 0CCh ; 00005CBC int3
    DB 0CCh ; 00005CBD int3
    DB 0CCh ; 00005CBE int3
    DB 0CCh ; 00005CBF int3
    DB 08Bh,044h,024h,008h ; 00005CC0 mov eax, dword ptr [esp + 8]
    DB 08Bh,04Ch,024h,010h ; 00005CC4 mov ecx, dword ptr [esp + 0x10]
    DB 00Bh,0C8h ; 00005CC8 or ecx, eax
    DB 08Bh,04Ch,024h,00Ch ; 00005CCA mov ecx, dword ptr [esp + 0xc]
    DB 075h,009h ; 00005CCE jne 0x5cd9
    DB 08Bh,044h,024h,004h ; 00005CD0 mov eax, dword ptr [esp + 4]
    DB 0F7h,0E1h ; 00005CD4 mul ecx
    DB 0C2h,010h,000h ; 00005CD6 ret 0x10
    DB 053h ; 00005CD9 push ebx
    DB 0F7h,0E1h ; 00005CDA mul ecx
    DB 08Bh,0D8h ; 00005CDC mov ebx, eax
    DB 08Bh,044h,024h,008h ; 00005CDE mov eax, dword ptr [esp + 8]
    DB 0F7h,064h,024h,014h ; 00005CE2 mul dword ptr [esp + 0x14]
    DB 003h,0D8h ; 00005CE6 add ebx, eax
    DB 08Bh,044h,024h,008h ; 00005CE8 mov eax, dword ptr [esp + 8]
    DB 0F7h,0E1h ; 00005CEC mul ecx
    DB 003h,0D3h ; 00005CEE add edx, ebx
    DB 05Bh ; 00005CF0 pop ebx
    DB 0C2h,010h,000h ; 00005CF1 ret 0x10
    DB 0CCh ; 00005CF4 int3
    DB 0CCh ; 00005CF5 int3
    DB 0CCh ; 00005CF6 int3
    DB 0CCh ; 00005CF7 int3
    DB 0CCh ; 00005CF8 int3
    DB 0CCh ; 00005CF9 int3
    DB 0CCh ; 00005CFA int3
    DB 0CCh ; 00005CFB int3
    DB 0CCh ; 00005CFC int3
    DB 0CCh ; 00005CFD int3
    DB 0CCh ; 00005CFE int3
    DB 0CCh ; 00005CFF int3
    DB 055h ; 00005D00 push ebp
    DB 08Bh,0ECh ; 00005D01 mov ebp, esp
    DB 057h ; 00005D03 push edi
    DB 056h ; 00005D04 push esi
    DB 053h ; 00005D05 push ebx
    DB 08Bh,04Dh,010h ; 00005D06 mov ecx, dword ptr [ebp + 0x10]
    DB 00Bh,0C9h ; 00005D09 or ecx, ecx
    DB 074h,04Dh ; 00005D0B je 0x5d5a
    DB 08Bh,075h,008h ; 00005D0D mov esi, dword ptr [ebp + 8]
    DB 08Bh,07Dh,00Ch ; 00005D10 mov edi, dword ptr [ebp + 0xc]
    DB 0B7h,041h ; 00005D13 mov bh, 0x41
    DB 0B3h,05Ah ; 00005D15 mov bl, 0x5a
    DB 0B6h,020h ; 00005D17 mov dh, 0x20
    DB 08Dh,049h,000h ; 00005D19 lea ecx, [ecx]
    DB 08Ah,026h ; 00005D1C mov ah, byte ptr [esi]
    DB 00Ah,0E4h ; 00005D1E or ah, ah
    DB 08Ah,007h ; 00005D20 mov al, byte ptr [edi]
    DB 074h,027h ; 00005D22 je 0x5d4b
    DB 00Ah,0C0h ; 00005D24 or al, al
    DB 074h,023h ; 00005D26 je 0x5d4b
    DB 083h,0C6h,001h ; 00005D28 add esi, 1
    DB 083h,0C7h,001h ; 00005D2B add edi, 1
    DB 038h,0FCh ; 00005D2E cmp ah, bh
    DB 072h,006h ; 00005D30 jb 0x5d38
    DB 038h,0DCh ; 00005D32 cmp ah, bl
    DB 077h,002h ; 00005D34 ja 0x5d38
    DB 002h,0E6h ; 00005D36 add ah, dh
    DB 038h,0F8h ; 00005D38 cmp al, bh
    DB 072h,006h ; 00005D3A jb 0x5d42
    DB 038h,0D8h ; 00005D3C cmp al, bl
    DB 077h,002h ; 00005D3E ja 0x5d42
    DB 002h,0C6h ; 00005D40 add al, dh
    DB 038h,0C4h ; 00005D42 cmp ah, al
    DB 075h,00Bh ; 00005D44 jne 0x5d51
    DB 083h,0E9h,001h ; 00005D46 sub ecx, 1
    DB 075h,0D1h ; 00005D49 jne 0x5d1c
    DB 033h,0C9h ; 00005D4B xor ecx, ecx
    DB 038h,0C4h ; 00005D4D cmp ah, al
    DB 074h,009h ; 00005D4F je 0x5d5a
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 00005D51 mov ecx, 0xffffffff
    DB 072h,002h ; 00005D56 jb 0x5d5a
    DB 0F7h,0D9h ; 00005D58 neg ecx
    DB 08Bh,0C1h ; 00005D5A mov eax, ecx
    DB 05Bh ; 00005D5C pop ebx
    DB 05Eh ; 00005D5D pop esi
    DB 05Fh ; 00005D5E pop edi
    DB 0C9h ; 00005D5F leave
    DB 0C3h ; 00005D60 ret
    DB 0CCh ; 00005D61 int3
    DB 0CCh ; 00005D62 int3
    DB 0CCh ; 00005D63 int3
    DB 0CCh ; 00005D64 int3
    DB 0CCh ; 00005D65 int3
    DB 0CCh ; 00005D66 int3
    DB 0CCh ; 00005D67 int3
    DB 0CCh ; 00005D68 int3
    DB 0CCh ; 00005D69 int3
    DB 0CCh ; 00005D6A int3
    DB 0CCh ; 00005D6B int3
    DB 0CCh ; 00005D6C int3
    DB 0CCh ; 00005D6D int3
    DB 0CCh ; 00005D6E int3
    DB 0CCh ; 00005D6F int3
    DB 056h ; 00005D70 push esi
    DB 08Bh,044h,024h,014h ; 00005D71 mov eax, dword ptr [esp + 0x14]
    DB 00Bh,0C0h ; 00005D75 or eax, eax
    DB 075h,028h ; 00005D77 jne 0x5da1
    DB 08Bh,04Ch,024h,010h ; 00005D79 mov ecx, dword ptr [esp + 0x10]
    DB 08Bh,044h,024h,00Ch ; 00005D7D mov eax, dword ptr [esp + 0xc]
    DB 033h,0D2h ; 00005D81 xor edx, edx
    DB 0F7h,0F1h ; 00005D83 div ecx
    DB 08Bh,0D8h ; 00005D85 mov ebx, eax
    DB 08Bh,044h,024h,008h ; 00005D87 mov eax, dword ptr [esp + 8]
    DB 0F7h,0F1h ; 00005D8B div ecx
    DB 08Bh,0F0h ; 00005D8D mov esi, eax
    DB 08Bh,0C3h ; 00005D8F mov eax, ebx
    DB 0F7h,064h,024h,010h ; 00005D91 mul dword ptr [esp + 0x10]
    DB 08Bh,0C8h ; 00005D95 mov ecx, eax
    DB 08Bh,0C6h ; 00005D97 mov eax, esi
    DB 0F7h,064h,024h,010h ; 00005D99 mul dword ptr [esp + 0x10]
    DB 003h,0D1h ; 00005D9D add edx, ecx
    DB 0EBh,047h ; 00005D9F jmp 0x5de8
    DB 08Bh,0C8h ; 00005DA1 mov ecx, eax
    DB 08Bh,05Ch,024h,010h ; 00005DA3 mov ebx, dword ptr [esp + 0x10]
    DB 08Bh,054h,024h,00Ch ; 00005DA7 mov edx, dword ptr [esp + 0xc]
    DB 08Bh,044h,024h,008h ; 00005DAB mov eax, dword ptr [esp + 8]
    DB 0D1h,0E9h ; 00005DAF shr ecx, 1
    DB 0D1h,0DBh ; 00005DB1 rcr ebx, 1
    DB 0D1h,0EAh ; 00005DB3 shr edx, 1
    DB 0D1h,0D8h ; 00005DB5 rcr eax, 1
    DB 00Bh,0C9h ; 00005DB7 or ecx, ecx
    DB 075h,0F4h ; 00005DB9 jne 0x5daf
    DB 0F7h,0F3h ; 00005DBB div ebx
    DB 08Bh,0F0h ; 00005DBD mov esi, eax
    DB 0F7h,064h,024h,014h ; 00005DBF mul dword ptr [esp + 0x14]
    DB 08Bh,0C8h ; 00005DC3 mov ecx, eax
    DB 08Bh,044h,024h,010h ; 00005DC5 mov eax, dword ptr [esp + 0x10]
    DB 0F7h,0E6h ; 00005DC9 mul esi
    DB 003h,0D1h ; 00005DCB add edx, ecx
    DB 072h,00Eh ; 00005DCD jb 0x5ddd
    DB 03Bh,054h,024h,00Ch ; 00005DCF cmp edx, dword ptr [esp + 0xc]
    DB 077h,008h ; 00005DD3 ja 0x5ddd
    DB 072h,00Fh ; 00005DD5 jb 0x5de6
    DB 03Bh,044h,024h,008h ; 00005DD7 cmp eax, dword ptr [esp + 8]
    DB 076h,009h ; 00005DDB jbe 0x5de6
    DB 04Eh ; 00005DDD dec esi
    DB 02Bh,044h,024h,010h ; 00005DDE sub eax, dword ptr [esp + 0x10]
    DB 01Bh,054h,024h,014h ; 00005DE2 sbb edx, dword ptr [esp + 0x14]
    DB 033h,0DBh ; 00005DE6 xor ebx, ebx
    DB 02Bh,044h,024h,008h ; 00005DE8 sub eax, dword ptr [esp + 8]
    DB 01Bh,054h,024h,00Ch ; 00005DEC sbb edx, dword ptr [esp + 0xc]
    DB 0F7h,0DAh ; 00005DF0 neg edx
    DB 0F7h,0D8h ; 00005DF2 neg eax
    DB 083h,0DAh,000h ; 00005DF4 sbb edx, 0
    DB 08Bh,0CAh ; 00005DF7 mov ecx, edx
    DB 08Bh,0D3h ; 00005DF9 mov edx, ebx
    DB 08Bh,0D9h ; 00005DFB mov ebx, ecx
    DB 08Bh,0C8h ; 00005DFD mov ecx, eax
    DB 08Bh,0C6h ; 00005DFF mov eax, esi
    DB 05Eh ; 00005E01 pop esi
    DB 0C2h,010h,000h ; 00005E02 ret 0x10
    DB 0CCh ; 00005E05 int3
    DB 0CCh ; 00005E06 int3
    DB 0CCh ; 00005E07 int3
    DB 0CCh ; 00005E08 int3
    DB 0CCh ; 00005E09 int3
    DB 0CCh ; 00005E0A int3
    DB 0CCh ; 00005E0B int3
    DB 0CCh ; 00005E0C int3
    DB 0CCh ; 00005E0D int3
    DB 0CCh ; 00005E0E int3
    DB 0CCh ; 00005E0F int3
    DB 08Dh,042h,0FFh ; 00005E10 lea eax, [edx - 1]
    DB 05Bh ; 00005E13 pop ebx
    DB 0C3h ; 00005E14 ret
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00005E15 lea esp, [esp]
    DB 08Dh,064h,024h,000h ; 00005E1C lea esp, [esp]
    DB 033h,0C0h ; 00005E20 xor eax, eax
    DB 08Ah,044h,024h,008h ; 00005E22 mov al, byte ptr [esp + 8]
    DB 053h ; 00005E26 push ebx
    DB 08Bh,0D8h ; 00005E27 mov ebx, eax
    DB 0C1h,0E0h,008h ; 00005E29 shl eax, 8
    DB 08Bh,054h,024h,008h ; 00005E2C mov edx, dword ptr [esp + 8]
    DB 0F7h,0C2h,003h,000h,000h,000h ; 00005E30 test edx, 3
    DB 074h,015h ; 00005E36 je 0x5e4d
    DB 08Ah,00Ah ; 00005E38 mov cl, byte ptr [edx]
    DB 083h,0C2h,001h ; 00005E3A add edx, 1
    DB 038h,0D9h ; 00005E3D cmp cl, bl
    DB 074h,0CFh ; 00005E3F je 0x5e10
    DB 084h,0C9h ; 00005E41 test cl, cl
    DB 074h,051h ; 00005E43 je 0x5e96
    DB 0F7h,0C2h,003h,000h,000h,000h ; 00005E45 test edx, 3
    DB 075h,0EBh ; 00005E4B jne 0x5e38
    DB 00Bh,0D8h ; 00005E4D or ebx, eax
    DB 057h ; 00005E4F push edi
    DB 08Bh,0C3h ; 00005E50 mov eax, ebx
    DB 0C1h,0E3h,010h ; 00005E52 shl ebx, 0x10
    DB 056h ; 00005E55 push esi
    DB 00Bh,0D8h ; 00005E56 or ebx, eax
    DB 08Bh,00Ah ; 00005E58 mov ecx, dword ptr [edx]
    DB 0BFh,0FFh,0FEh,0FEh,07Eh ; 00005E5A mov edi, 0x7efefeff
    DB 08Bh,0C1h ; 00005E5F mov eax, ecx
    DB 08Bh,0F7h ; 00005E61 mov esi, edi
    DB 033h,0CBh ; 00005E63 xor ecx, ebx
    DB 003h,0F0h ; 00005E65 add esi, eax
    DB 003h,0F9h ; 00005E67 add edi, ecx
    DB 083h,0F1h,0FFh ; 00005E69 xor ecx, 0xffffffff
    DB 083h,0F0h,0FFh ; 00005E6C xor eax, 0xffffffff
    DB 033h,0CFh ; 00005E6F xor ecx, edi
    DB 033h,0C6h ; 00005E71 xor eax, esi
    DB 083h,0C2h,004h ; 00005E73 add edx, 4
    DB 081h,0E1h,000h,001h,001h,081h ; 00005E76 and ecx, 0x81010100
    DB 075h,01Ch ; 00005E7C jne 0x5e9a
    DB 025h,000h,001h,001h,081h ; 00005E7E and eax, 0x81010100
    DB 074h,0D3h ; 00005E83 je 0x5e58
    DB 025h,000h,001h,001h,001h ; 00005E85 and eax, 0x1010100
    DB 075h,008h ; 00005E8A jne 0x5e94
    DB 081h,0E6h,000h,000h,000h,080h ; 00005E8C and esi, 0x80000000
    DB 075h,0C4h ; 00005E92 jne 0x5e58
    DB 05Eh ; 00005E94 pop esi
    DB 05Fh ; 00005E95 pop edi
    DB 05Bh ; 00005E96 pop ebx
    DB 033h,0C0h ; 00005E97 xor eax, eax
    DB 0C3h ; 00005E99 ret
    DB 08Bh,042h,0FCh ; 00005E9A mov eax, dword ptr [edx - 4]
    DB 038h,0D8h ; 00005E9D cmp al, bl
    DB 074h,036h ; 00005E9F je 0x5ed7
    DB 084h,0C0h ; 00005EA1 test al, al
    DB 074h,0EFh ; 00005EA3 je 0x5e94
    DB 038h,0DCh ; 00005EA5 cmp ah, bl
    DB 074h,027h ; 00005EA7 je 0x5ed0
    DB 084h,0E4h ; 00005EA9 test ah, ah
    DB 074h,0E7h ; 00005EAB je 0x5e94
    DB 0C1h,0E8h,010h ; 00005EAD shr eax, 0x10
    DB 038h,0D8h ; 00005EB0 cmp al, bl
    DB 074h,015h ; 00005EB2 je 0x5ec9
    DB 084h,0C0h ; 00005EB4 test al, al
    DB 074h,0DCh ; 00005EB6 je 0x5e94
    DB 038h,0DCh ; 00005EB8 cmp ah, bl
    DB 074h,006h ; 00005EBA je 0x5ec2
    DB 084h,0E4h ; 00005EBC test ah, ah
    DB 074h,0D4h ; 00005EBE je 0x5e94
    DB 0EBh,096h ; 00005EC0 jmp 0x5e58
    DB 05Eh ; 00005EC2 pop esi
    DB 05Fh ; 00005EC3 pop edi
    DB 08Dh,042h,0FFh ; 00005EC4 lea eax, [edx - 1]
    DB 05Bh ; 00005EC7 pop ebx
    DB 0C3h ; 00005EC8 ret
    DB 08Dh,042h,0FEh ; 00005EC9 lea eax, [edx - 2]
    DB 05Eh ; 00005ECC pop esi
    DB 05Fh ; 00005ECD pop edi
    DB 05Bh ; 00005ECE pop ebx
    DB 0C3h ; 00005ECF ret
    DB 08Dh,042h,0FDh ; 00005ED0 lea eax, [edx - 3]
    DB 05Eh ; 00005ED3 pop esi
    DB 05Fh ; 00005ED4 pop edi
    DB 05Bh ; 00005ED5 pop ebx
    DB 0C3h ; 00005ED6 ret
    DB 08Dh,042h,0FCh ; 00005ED7 lea eax, [edx - 4]
    DB 05Eh ; 00005EDA pop esi
    DB 05Fh ; 00005EDB pop edi
    DB 05Bh ; 00005EDC pop ebx
    DB 0C3h ; 00005EDD ret
    DB 0FFh,025h,0ACh,060h,000h,010h ; 00005EDE jmp dword ptr [0x100060ac]
    DB 000h,000h ; 00005EE4 add byte ptr [eax], al
    DB 000h,000h ; 00005EE6 add byte ptr [eax], al
    DB 000h,000h ; 00005EE8 add byte ptr [eax], al
    DB 000h,000h ; 00005EEA add byte ptr [eax], al
    DB 000h,000h ; 00005EEC add byte ptr [eax], al
    DB 000h,000h ; 00005EEE add byte ptr [eax], al
    DB 000h,000h ; 00005EF0 add byte ptr [eax], al
    DB 000h,000h ; 00005EF2 add byte ptr [eax], al
    DB 000h,000h ; 00005EF4 add byte ptr [eax], al
    DB 000h,000h ; 00005EF6 add byte ptr [eax], al
    DB 000h,000h ; 00005EF8 add byte ptr [eax], al
    DB 000h,000h ; 00005EFA add byte ptr [eax], al
    DB 000h,000h ; 00005EFC add byte ptr [eax], al
    DB 000h,000h ; 00005EFE add byte ptr [eax], al
    DB 000h,000h ; 00005F00 add byte ptr [eax], al
    DB 000h,000h ; 00005F02 add byte ptr [eax], al
    DB 000h,000h ; 00005F04 add byte ptr [eax], al
    DB 000h,000h ; 00005F06 add byte ptr [eax], al
    DB 000h,000h ; 00005F08 add byte ptr [eax], al
    DB 000h,000h ; 00005F0A add byte ptr [eax], al
    DB 000h,000h ; 00005F0C add byte ptr [eax], al
    DB 000h,000h ; 00005F0E add byte ptr [eax], al
    DB 000h,000h ; 00005F10 add byte ptr [eax], al
    DB 000h,000h ; 00005F12 add byte ptr [eax], al
    DB 000h,000h ; 00005F14 add byte ptr [eax], al
    DB 000h,000h ; 00005F16 add byte ptr [eax], al
    DB 000h,000h ; 00005F18 add byte ptr [eax], al
    DB 000h,000h ; 00005F1A add byte ptr [eax], al
    DB 000h,000h ; 00005F1C add byte ptr [eax], al
    DB 000h,000h ; 00005F1E add byte ptr [eax], al
    DB 000h,000h ; 00005F20 add byte ptr [eax], al
    DB 000h,000h ; 00005F22 add byte ptr [eax], al
    DB 000h,000h ; 00005F24 add byte ptr [eax], al
    DB 000h,000h ; 00005F26 add byte ptr [eax], al
    DB 000h,000h ; 00005F28 add byte ptr [eax], al
    DB 000h,000h ; 00005F2A add byte ptr [eax], al
    DB 000h,000h ; 00005F2C add byte ptr [eax], al
    DB 000h,000h ; 00005F2E add byte ptr [eax], al
    DB 000h,000h ; 00005F30 add byte ptr [eax], al
    DB 000h,000h ; 00005F32 add byte ptr [eax], al
    DB 000h,000h ; 00005F34 add byte ptr [eax], al
    DB 000h,000h ; 00005F36 add byte ptr [eax], al
    DB 000h,000h ; 00005F38 add byte ptr [eax], al
    DB 000h,000h ; 00005F3A add byte ptr [eax], al
    DB 000h,000h ; 00005F3C add byte ptr [eax], al
    DB 000h,000h ; 00005F3E add byte ptr [eax], al
    DB 000h,000h ; 00005F40 add byte ptr [eax], al
    DB 000h,000h ; 00005F42 add byte ptr [eax], al
    DB 000h,000h ; 00005F44 add byte ptr [eax], al
    DB 000h,000h ; 00005F46 add byte ptr [eax], al
    DB 000h,000h ; 00005F48 add byte ptr [eax], al
    DB 000h,000h ; 00005F4A add byte ptr [eax], al
    DB 000h,000h ; 00005F4C add byte ptr [eax], al
    DB 000h,000h ; 00005F4E add byte ptr [eax], al
    DB 000h,000h ; 00005F50 add byte ptr [eax], al
    DB 000h,000h ; 00005F52 add byte ptr [eax], al
    DB 000h,000h ; 00005F54 add byte ptr [eax], al
    DB 000h,000h ; 00005F56 add byte ptr [eax], al
    DB 000h,000h ; 00005F58 add byte ptr [eax], al
    DB 000h,000h ; 00005F5A add byte ptr [eax], al
    DB 000h,000h ; 00005F5C add byte ptr [eax], al
    DB 000h,000h ; 00005F5E add byte ptr [eax], al
    DB 000h,000h ; 00005F60 add byte ptr [eax], al
    DB 000h,000h ; 00005F62 add byte ptr [eax], al
    DB 000h,000h ; 00005F64 add byte ptr [eax], al
    DB 000h,000h ; 00005F66 add byte ptr [eax], al
    DB 000h,000h ; 00005F68 add byte ptr [eax], al
    DB 000h,000h ; 00005F6A add byte ptr [eax], al
    DB 000h,000h ; 00005F6C add byte ptr [eax], al
    DB 000h,000h ; 00005F6E add byte ptr [eax], al
    DB 000h,000h ; 00005F70 add byte ptr [eax], al
    DB 000h,000h ; 00005F72 add byte ptr [eax], al
    DB 000h,000h ; 00005F74 add byte ptr [eax], al
    DB 000h,000h ; 00005F76 add byte ptr [eax], al
    DB 000h,000h ; 00005F78 add byte ptr [eax], al
    DB 000h,000h ; 00005F7A add byte ptr [eax], al
    DB 000h,000h ; 00005F7C add byte ptr [eax], al
    DB 000h,000h ; 00005F7E add byte ptr [eax], al
    DB 000h,000h ; 00005F80 add byte ptr [eax], al
    DB 000h,000h ; 00005F82 add byte ptr [eax], al
    DB 000h,000h ; 00005F84 add byte ptr [eax], al
    DB 000h,000h ; 00005F86 add byte ptr [eax], al
    DB 000h,000h ; 00005F88 add byte ptr [eax], al
    DB 000h,000h ; 00005F8A add byte ptr [eax], al
    DB 000h,000h ; 00005F8C add byte ptr [eax], al
    DB 000h,000h ; 00005F8E add byte ptr [eax], al
    DB 000h,000h ; 00005F90 add byte ptr [eax], al
    DB 000h,000h ; 00005F92 add byte ptr [eax], al
    DB 000h,000h ; 00005F94 add byte ptr [eax], al
    DB 000h,000h ; 00005F96 add byte ptr [eax], al
    DB 000h,000h ; 00005F98 add byte ptr [eax], al
    DB 000h,000h ; 00005F9A add byte ptr [eax], al
    DB 000h,000h ; 00005F9C add byte ptr [eax], al
    DB 000h,000h ; 00005F9E add byte ptr [eax], al
    DB 000h,000h ; 00005FA0 add byte ptr [eax], al
    DB 000h,000h ; 00005FA2 add byte ptr [eax], al
    DB 000h,000h ; 00005FA4 add byte ptr [eax], al
    DB 000h,000h ; 00005FA6 add byte ptr [eax], al
    DB 000h,000h ; 00005FA8 add byte ptr [eax], al
    DB 000h,000h ; 00005FAA add byte ptr [eax], al
    DB 000h,000h ; 00005FAC add byte ptr [eax], al
    DB 000h,000h ; 00005FAE add byte ptr [eax], al
    DB 000h,000h ; 00005FB0 add byte ptr [eax], al
    DB 000h,000h ; 00005FB2 add byte ptr [eax], al
    DB 000h,000h ; 00005FB4 add byte ptr [eax], al
    DB 000h,000h ; 00005FB6 add byte ptr [eax], al
    DB 000h,000h ; 00005FB8 add byte ptr [eax], al
    DB 000h,000h ; 00005FBA add byte ptr [eax], al
    DB 000h,000h ; 00005FBC add byte ptr [eax], al
    DB 000h,000h ; 00005FBE add byte ptr [eax], al
    DB 000h,000h ; 00005FC0 add byte ptr [eax], al
    DB 000h,000h ; 00005FC2 add byte ptr [eax], al
    DB 000h,000h ; 00005FC4 add byte ptr [eax], al
    DB 000h,000h ; 00005FC6 add byte ptr [eax], al
    DB 000h,000h ; 00005FC8 add byte ptr [eax], al
    DB 000h,000h ; 00005FCA add byte ptr [eax], al
    DB 000h,000h ; 00005FCC add byte ptr [eax], al
    DB 000h,000h ; 00005FCE add byte ptr [eax], al
    DB 000h,000h ; 00005FD0 add byte ptr [eax], al
    DB 000h,000h ; 00005FD2 add byte ptr [eax], al
    DB 000h,000h ; 00005FD4 add byte ptr [eax], al
    DB 000h,000h ; 00005FD6 add byte ptr [eax], al
    DB 000h,000h ; 00005FD8 add byte ptr [eax], al
    DB 000h,000h ; 00005FDA add byte ptr [eax], al
    DB 000h,000h ; 00005FDC add byte ptr [eax], al
    DB 000h,000h ; 00005FDE add byte ptr [eax], al
    DB 000h,000h ; 00005FE0 add byte ptr [eax], al
    DB 000h,000h ; 00005FE2 add byte ptr [eax], al
    DB 000h,000h ; 00005FE4 add byte ptr [eax], al
    DB 000h,000h ; 00005FE6 add byte ptr [eax], al
    DB 000h,000h ; 00005FE8 add byte ptr [eax], al
    DB 000h,000h ; 00005FEA add byte ptr [eax], al
    DB 000h,000h ; 00005FEC add byte ptr [eax], al
    DB 000h,000h ; 00005FEE add byte ptr [eax], al
    DB 000h,000h ; 00005FF0 add byte ptr [eax], al
    DB 000h,000h ; 00005FF2 add byte ptr [eax], al
    DB 000h,000h ; 00005FF4 add byte ptr [eax], al
    DB 000h,000h ; 00005FF6 add byte ptr [eax], al
    DB 000h,000h ; 00005FF8 add byte ptr [eax], al
    DB 000h,000h ; 00005FFA add byte ptr [eax], al
    DB 000h,000h ; 00005FFC add byte ptr [eax], al
    DB 000h,000h ; 00005FFE add byte ptr [eax], al
END

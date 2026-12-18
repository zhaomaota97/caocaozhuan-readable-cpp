; Recovered x86 instruction source for AutoDLL.dll.
; Generated from the shipped binary; assembled bytes are verified exactly.
.386
.MODEL FLAT, STDCALL
OPTION CASEMAP:NONE
.CODE
recovered_text LABEL BYTE
    DB 068h,0D0h,007h,000h,000h ; 00001000 push 0x7d0
    DB 068h,050h,099h,000h,010h ; 00001005 push 0x10009950
    DB 06Ah,000h ; 0000100A push 0
    DB 0FFh,015h,004h,070h,000h,010h ; 0000100C call dword ptr [0x10007004]
    DB 085h,0C0h ; 00001012 test eax, eax
    DB 00Fh,084h,00Dh,001h,000h,000h ; 00001014 je 0x1127
    DB 0B8h,050h,099h,000h,010h ; 0000101A mov eax, 0x10009950
    DB 08Dh,050h,001h ; 0000101F lea edx, [eax + 1]
    DB 08Ah,008h ; 00001022 mov cl, byte ptr [eax]
    DB 040h ; 00001024 inc eax
    DB 084h,0C9h ; 00001025 test cl, cl
    DB 075h,0F9h ; 00001027 jne 0x1022
    DB 02Bh,0C2h ; 00001029 sub eax, edx
    DB 08Dh,080h,050h,099h,000h,010h ; 0000102B lea eax, [eax + 0x10009950]
    DB 03Dh,050h,099h,000h,010h ; 00001031 cmp eax, 0x10009950
    DB 072h,00Dh ; 00001036 jb 0x1045
    DB 080h,038h,05Ch ; 00001038 cmp byte ptr [eax], 0x5c
    DB 074h,011h ; 0000103B je 0x104e
    DB 048h ; 0000103D dec eax
    DB 03Dh,050h,099h,000h,010h ; 0000103E cmp eax, 0x10009950
    DB 073h,0F3h ; 00001043 jae 0x1038
    DB 080h,038h,05Ch ; 00001045 cmp byte ptr [eax], 0x5c
    DB 00Fh,085h,0D9h,000h,000h,000h ; 00001048 jne 0x1127
    DB 056h ; 0000104E push esi
    DB 057h ; 0000104F push edi
    DB 0BFh,050h,099h,000h,010h ; 00001050 mov edi, 0x10009950
    DB 0C6h,000h,000h ; 00001055 mov byte ptr [eax], 0
    DB 04Fh ; 00001058 dec edi
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00001059 lea esp, [esp]
    DB 08Ah,047h,001h ; 00001060 mov al, byte ptr [edi + 1]
    DB 047h ; 00001063 inc edi
    DB 084h,0C0h ; 00001064 test al, al
    DB 075h,0F8h ; 00001066 jne 0x1060
    DB 0A1h,09Ch,071h,000h,010h ; 00001068 mov eax, dword ptr [0x1000719c]
    DB 08Bh,00Dh,0A0h,071h,000h,010h ; 0000106D mov ecx, dword ptr [0x100071a0]
    DB 08Bh,015h,0A4h,071h,000h,010h ; 00001073 mov edx, dword ptr [0x100071a4]
    DB 08Bh,035h,000h,070h,000h,010h ; 00001079 mov esi, dword ptr [0x10007000]
    DB 089h,007h ; 0000107F mov dword ptr [edi], eax
    DB 0A0h,0A8h,071h,000h,010h ; 00001081 mov al, byte ptr [0x100071a8]
    DB 068h,050h,099h,000h,010h ; 00001086 push 0x10009950
    DB 06Ah,001h ; 0000108B push 1
    DB 089h,04Fh,004h ; 0000108D mov dword ptr [edi + 4], ecx
    DB 068h,08Ch,071h,000h,010h ; 00001090 push 0x1000718c
    DB 089h,057h,008h ; 00001095 mov dword ptr [edi + 8], edx
    DB 068h,084h,071h,000h,010h ; 00001098 push 0x10007184
    DB 088h,047h,00Ch ; 0000109D mov byte ptr [edi + 0xc], al
    DB 0FFh,0D6h ; 000010A0 call esi
    DB 068h,050h,099h,000h,010h ; 000010A2 push 0x10009950
    DB 06Ah,020h ; 000010A7 push 0x20
    DB 085h,0C0h ; 000010A9 test eax, eax
    DB 068h,07Ch,071h,000h,010h ; 000010AB push 0x1000717c
    DB 00Fh,095h,0C1h ; 000010B0 setne cl
    DB 068h,074h,071h,000h,010h ; 000010B3 push 0x10007174
    DB 088h,00Dh,039h,090h,000h,010h ; 000010B8 mov byte ptr [0x10009039], cl
    DB 0FFh,0D6h ; 000010BE call esi
    DB 068h,050h,099h,000h,010h ; 000010C0 push 0x10009950
    DB 06Ah,00Ah ; 000010C5 push 0xa
    DB 068h,068h,071h,000h,010h ; 000010C7 push 0x10007168
    DB 068h,074h,071h,000h,010h ; 000010CC push 0x10007174
    DB 0A3h,030h,090h,000h,010h ; 000010D1 mov dword ptr [0x10009030], eax
    DB 0FFh,0D6h ; 000010D6 call esi
    DB 068h,050h,099h,000h,010h ; 000010D8 push 0x10009950
    DB 06Ah,001h ; 000010DD push 1
    DB 068h,058h,071h,000h,010h ; 000010DF push 0x10007158
    DB 068h,084h,071h,000h,010h ; 000010E4 push 0x10007184
    DB 0A3h,034h,090h,000h,010h ; 000010E9 mov dword ptr [0x10009034], eax
    DB 0FFh,0D6h ; 000010EE call esi
    DB 068h,050h,099h,000h,010h ; 000010F0 push 0x10009950
    DB 06Ah,009h ; 000010F5 push 9
    DB 085h,0C0h ; 000010F7 test eax, eax
    DB 068h,048h,071h,000h,010h ; 000010F9 push 0x10007148
    DB 00Fh,095h,0C2h ; 000010FE setne dl
    DB 068h,03Ch,071h,000h,010h ; 00001101 push 0x1000713c
    DB 088h,015h,038h,090h,000h,010h ; 00001106 mov byte ptr [0x10009038], dl
    DB 0FFh,0D6h ; 0000110C call esi
    DB 05Fh ; 0000110E pop edi
    DB 048h ; 0000110F dec eax
    DB 05Eh ; 00001110 pop esi
    DB 0A3h,03Ch,090h,000h,010h ; 00001111 mov dword ptr [0x1000903c], eax
    DB 078h,005h ; 00001116 js 0x111d
    DB 083h,0F8h,009h ; 00001118 cmp eax, 9
    DB 07Eh,00Ah ; 0000111B jle 0x1127
    DB 0C7h,005h,03Ch,090h,000h,010h,009h,000h,000h,000h ; 0000111D mov dword ptr [0x1000903c], 9
    DB 0C3h ; 00001127 ret
    DB 0CCh ; 00001128 int3
    DB 0CCh ; 00001129 int3
    DB 0CCh ; 0000112A int3
    DB 0CCh ; 0000112B int3
    DB 0CCh ; 0000112C int3
    DB 0CCh ; 0000112D int3
    DB 0CCh ; 0000112E int3
    DB 0CCh ; 0000112F int3
    DB 08Bh,044h,024h,004h ; 00001130 mov eax, dword ptr [esp + 4]
    DB 085h,0C0h ; 00001134 test eax, eax
    DB 08Bh,04Ch,024h,00Ch ; 00001136 mov ecx, dword ptr [esp + 0xc]
    DB 08Bh,054h,024h,008h ; 0000113A mov edx, dword ptr [esp + 8]
    DB 07Ch,023h ; 0000113E jl 0x1163
    DB 03Bh,015h,030h,090h,000h,010h ; 00001140 cmp edx, dword ptr [0x10009030]
    DB 075h,01Bh ; 00001146 jne 0x1163
    DB 085h,0C9h ; 00001148 test ecx, ecx
    DB 078h,017h ; 0000114A js 0x1163
    DB 0A0h,048h,099h,000h,010h ; 0000114C mov al, byte ptr [0x10009948]
    DB 084h,0C0h ; 00001151 test al, al
    DB 00Fh,094h,0C0h ; 00001153 sete al
    DB 0A2h,048h,099h,000h,010h ; 00001156 mov byte ptr [0x10009948], al
    DB 0B8h,001h,000h,000h,000h ; 0000115B mov eax, 1
    DB 0C2h,00Ch,000h ; 00001160 ret 0xc
    DB 051h ; 00001163 push ecx
    DB 08Bh,00Dh,044h,099h,000h,010h ; 00001164 mov ecx, dword ptr [0x10009944]
    DB 052h ; 0000116A push edx
    DB 050h ; 0000116B push eax
    DB 051h ; 0000116C push ecx
    DB 0FFh,015h,008h,071h,000h,010h ; 0000116D call dword ptr [0x10007108]
    DB 0C2h,00Ch,000h ; 00001173 ret 0xc
    DB 0CCh ; 00001176 int3
    DB 0CCh ; 00001177 int3
    DB 0CCh ; 00001178 int3
    DB 0CCh ; 00001179 int3
    DB 0CCh ; 0000117A int3
    DB 0CCh ; 0000117B int3
    DB 0CCh ; 0000117C int3
    DB 0CCh ; 0000117D int3
    DB 0CCh ; 0000117E int3
    DB 0CCh ; 0000117F int3
    DB 0A0h,049h,099h,000h,010h ; 00001180 mov al, byte ptr [0x10009949]
    DB 084h,0C0h ; 00001185 test al, al
    DB 075h,060h ; 00001187 jne 0x11e9
    DB 053h ; 00001189 push ebx
    DB 08Bh,01Dh,00Ch,070h,000h,010h ; 0000118A mov ebx, dword ptr [0x1000700c]
    DB 055h ; 00001190 push ebp
    DB 08Bh,02Dh,000h,071h,000h,010h ; 00001191 mov ebp, dword ptr [0x10007100]
    DB 056h ; 00001197 push esi
    DB 057h ; 00001198 push edi
    DB 08Bh,03Dh,004h,071h,000h,010h ; 00001199 mov edi, dword ptr [0x10007104]
    DB 090h ; 0000119F nop
    DB 0A1h,034h,090h,000h,010h ; 000011A0 mov eax, dword ptr [0x10009034]
    DB 050h ; 000011A5 push eax
    DB 0FFh,0D3h ; 000011A6 call ebx
    DB 0A0h,048h,099h,000h,010h ; 000011A8 mov al, byte ptr [0x10009948]
    DB 084h,0C0h ; 000011AD test al, al
    DB 074h,02Bh ; 000011AF je 0x11dc
    DB 06Ah,000h ; 000011B1 push 0
    DB 068h,0ACh,071h,000h,010h ; 000011B3 push 0x100071ac
    DB 0FFh,0D5h ; 000011B8 call ebp
    DB 08Bh,0F0h ; 000011BA mov esi, eax
    DB 085h,0F6h ; 000011BC test esi, esi
    DB 074h,01Ch ; 000011BE je 0x11dc
    DB 06Ah,001h ; 000011C0 push 1
    DB 06Ah,001h ; 000011C2 push 1
    DB 068h,001h,002h,000h,000h ; 000011C4 push 0x201
    DB 056h ; 000011C9 push esi
    DB 0FFh,0D7h ; 000011CA call edi
    DB 06Ah,00Ah ; 000011CC push 0xa
    DB 0FFh,0D3h ; 000011CE call ebx
    DB 06Ah,001h ; 000011D0 push 1
    DB 06Ah,001h ; 000011D2 push 1
    DB 068h,002h,002h,000h,000h ; 000011D4 push 0x202
    DB 056h ; 000011D9 push esi
    DB 0FFh,0D7h ; 000011DA call edi
    DB 0A0h,049h,099h,000h,010h ; 000011DC mov al, byte ptr [0x10009949]
    DB 084h,0C0h ; 000011E1 test al, al
    DB 074h,0BBh ; 000011E3 je 0x11a0
    DB 05Fh ; 000011E5 pop edi
    DB 05Eh ; 000011E6 pop esi
    DB 05Dh ; 000011E7 pop ebp
    DB 05Bh ; 000011E8 pop ebx
    DB 06Ah,000h ; 000011E9 push 0
    DB 0FFh,015h,008h,070h,000h,010h ; 000011EB call dword ptr [0x10007008]
    DB 0CCh ; 000011F1 int3
    DB 0CCh ; 000011F2 int3
    DB 0CCh ; 000011F3 int3
    DB 0CCh ; 000011F4 int3
    DB 0CCh ; 000011F5 int3
    DB 0CCh ; 000011F6 int3
    DB 0CCh ; 000011F7 int3
    DB 0CCh ; 000011F8 int3
    DB 0CCh ; 000011F9 int3
    DB 0CCh ; 000011FA int3
    DB 0CCh ; 000011FB int3
    DB 0CCh ; 000011FC int3
    DB 0CCh ; 000011FD int3
    DB 0CCh ; 000011FE int3
    DB 0CCh ; 000011FF int3
    DB 0A0h,039h,090h,000h,010h ; 00001200 mov al, byte ptr [0x10009039]
    DB 084h,0C0h ; 00001205 test al, al
    DB 074h,043h ; 00001207 je 0x124c
    DB 0FFh,015h,018h,070h,000h,010h ; 00001209 call dword ptr [0x10007018]
    DB 050h ; 0000120F push eax
    DB 0A1h,040h,099h,000h,010h ; 00001210 mov eax, dword ptr [0x10009940]
    DB 050h ; 00001215 push eax
    DB 068h,030h,011h,000h,010h ; 00001216 push 0x10001130
    DB 06Ah,002h ; 0000121B push 2
    DB 0FFh,015h,0FCh,070h,000h,010h ; 0000121D call dword ptr [0x100070fc]
    DB 085h,0C0h ; 00001223 test eax, eax
    DB 0A3h,044h,099h,000h,010h ; 00001225 mov dword ptr [0x10009944], eax
    DB 074h,020h ; 0000122A je 0x124c
    DB 06Ah,000h ; 0000122C push 0
    DB 06Ah,000h ; 0000122E push 0
    DB 06Ah,000h ; 00001230 push 0
    DB 068h,080h,011h,000h,010h ; 00001232 push 0x10001180
    DB 06Ah,000h ; 00001237 push 0
    DB 06Ah,000h ; 00001239 push 0
    DB 0FFh,015h,014h,070h,000h,010h ; 0000123B call dword ptr [0x10007014]
    DB 085h,0C0h ; 00001241 test eax, eax
    DB 074h,007h ; 00001243 je 0x124c
    DB 050h ; 00001245 push eax
    DB 0FFh,015h,010h,070h,000h,010h ; 00001246 call dword ptr [0x10007010]
    DB 0C3h ; 0000124C ret
    DB 0CCh ; 0000124D int3
    DB 0CCh ; 0000124E int3
    DB 0CCh ; 0000124F int3
    DB 08Bh,044h,024h,008h ; 00001250 mov eax, dword ptr [esp + 8]
    DB 083h,0E8h,000h ; 00001254 sub eax, 0
    DB 074h,01Eh ; 00001257 je 0x1277
    DB 048h ; 00001259 dec eax
    DB 075h,03Bh ; 0000125A jne 0x1297
    DB 0E8h,09Fh,0FDh,0FFh,0FFh ; 0000125C call 0x1000
    DB 08Bh,044h,024h,004h ; 00001261 mov eax, dword ptr [esp + 4]
    DB 0A3h,040h,099h,000h,010h ; 00001265 mov dword ptr [0x10009940], eax
    DB 0E8h,091h,0FFh,0FFh,0FFh ; 0000126A call 0x1200
    DB 0B8h,001h,000h,000h,000h ; 0000126F mov eax, 1
    DB 0C2h,00Ch,000h ; 00001274 ret 0xc
    DB 0A0h,039h,090h,000h,010h ; 00001277 mov al, byte ptr [0x10009039]
    DB 084h,0C0h ; 0000127C test al, al
    DB 074h,017h ; 0000127E je 0x1297
    DB 0A1h,044h,099h,000h,010h ; 00001280 mov eax, dword ptr [0x10009944]
    DB 085h,0C0h ; 00001285 test eax, eax
    DB 0C6h,005h,049h,099h,000h,010h,001h ; 00001287 mov byte ptr [0x10009949], 1
    DB 074h,007h ; 0000128E je 0x1297
    DB 050h ; 00001290 push eax
    DB 0FFh,015h,00Ch,071h,000h,010h ; 00001291 call dword ptr [0x1000710c]
    DB 0B8h,001h,000h,000h,000h ; 00001297 mov eax, 1
    DB 0C2h,00Ch,000h ; 0000129C ret 0xc
    DB 0CCh ; 0000129F int3
    DB 0C3h ; 000012A0 ret
    DB 0CCh ; 000012A1 int3
    DB 0CCh ; 000012A2 int3
    DB 0CCh ; 000012A3 int3
    DB 0CCh ; 000012A4 int3
    DB 0CCh ; 000012A5 int3
    DB 0CCh ; 000012A6 int3
    DB 0CCh ; 000012A7 int3
    DB 0CCh ; 000012A8 int3
    DB 0CCh ; 000012A9 int3
    DB 0CCh ; 000012AA int3
    DB 0CCh ; 000012AB int3
    DB 0CCh ; 000012AC int3
    DB 0CCh ; 000012AD int3
    DB 0CCh ; 000012AE int3
    DB 0CCh ; 000012AF int3
    DB 075h,007h ; 000012B0 jne 0x12b9
    DB 0B8h,0D3h,0E1h,044h,000h ; 000012B2 mov eax, 0x44e1d3
    DB 0FFh,0E0h ; 000012B7 jmp eax
    DB 052h ; 000012B9 push edx
    DB 051h ; 000012BA push ecx
    DB 053h ; 000012BB push ebx
    DB 050h ; 000012BC push eax
    DB 00Fh,0B6h,005h,038h,090h,000h,010h ; 000012BD movzx eax, byte ptr [0x10009038]
    DB 085h,0C0h ; 000012C4 test eax, eax
    DB 074h,078h ; 000012C6 je 0x1340
    DB 0B9h,0F4h,0B1h,041h,000h ; 000012C8 mov ecx, 0x41b1f4
    DB 08Bh,015h,04Ch,090h,000h,010h ; 000012CD mov edx, dword ptr [0x1000904c]
    DB 089h,011h ; 000012D3 mov dword ptr [ecx], edx
    DB 0A0h,050h,090h,000h,010h ; 000012D5 mov al, byte ptr [0x10009050]
    DB 088h,041h,004h ; 000012DA mov byte ptr [ecx + 4], al
    DB 08Ah,00Dh,052h,090h,000h,010h ; 000012DD mov cl, byte ptr [0x10009052]
    DB 088h,00Dh,0FEh,0B1h,041h,000h ; 000012E3 mov byte ptr [0x41b1fe], cl
    DB 0BAh,0E7h,0B4h,041h,000h ; 000012E9 mov edx, 0x41b4e7
    DB 0A1h,05Ch,090h,000h,010h ; 000012EE mov eax, dword ptr [0x1000905c]
    DB 089h,002h ; 000012F3 mov dword ptr [edx], eax
    DB 08Ah,00Dh,060h,090h,000h,010h ; 000012F5 mov cl, byte ptr [0x10009060]
    DB 088h,04Ah,004h ; 000012FB mov byte ptr [edx + 4], cl
    DB 08Bh,015h,03Ch,090h,000h,010h ; 000012FE mov edx, dword ptr [0x1000903c]
    DB 052h ; 00001304 push edx
    DB 0FFh,015h,040h,090h,000h,010h ; 00001305 call dword ptr [0x10009040]
    DB 0B8h,0F4h,0B1h,041h,000h ; 0000130B mov eax, 0x41b1f4
    DB 08Bh,00Dh,044h,090h,000h,010h ; 00001310 mov ecx, dword ptr [0x10009044]
    DB 089h,008h ; 00001316 mov dword ptr [eax], ecx
    DB 08Ah,015h,048h,090h,000h,010h ; 00001318 mov dl, byte ptr [0x10009048]
    DB 088h,050h,004h ; 0000131E mov byte ptr [eax + 4], dl
    DB 0A0h,051h,090h,000h,010h ; 00001321 mov al, byte ptr [0x10009051]
    DB 0A2h,0FEh,0B1h,041h,000h ; 00001326 mov byte ptr [0x41b1fe], al
    DB 0B9h,0E7h,0B4h,041h,000h ; 0000132B mov ecx, 0x41b4e7
    DB 08Bh,015h,054h,090h,000h,010h ; 00001330 mov edx, dword ptr [0x10009054]
    DB 089h,011h ; 00001336 mov dword ptr [ecx], edx
    DB 0A0h,058h,090h,000h,010h ; 00001338 mov al, byte ptr [0x10009058]
    DB 088h,041h,004h ; 0000133D mov byte ptr [ecx + 4], al
    DB 058h ; 00001340 pop eax
    DB 05Bh ; 00001341 pop ebx
    DB 059h ; 00001342 pop ecx
    DB 05Ah ; 00001343 pop edx
    DB 0B8h,0EEh,0E6h,044h,000h ; 00001344 mov eax, 0x44e6ee
    DB 0FFh,0E0h ; 00001349 jmp eax
    DB 055h ; 0000134B push ebp
    DB 08Bh,0ECh ; 0000134C mov ebp, esp
    DB 08Bh,045h,00Ch ; 0000134E mov eax, dword ptr [ebp + 0xc]
    DB 083h,0F8h,001h ; 00001351 cmp eax, 1
    DB 056h ; 00001354 push esi
    DB 00Fh,085h,0E0h,000h,000h,000h ; 00001355 jne 0x143b
    DB 0B8h,094h,000h,000h,000h ; 0000135B mov eax, 0x94
    DB 0E8h,01Bh,010h,000h,000h ; 00001360 call 0x2380
    DB 08Bh,0F4h ; 00001365 mov esi, esp
    DB 056h ; 00001367 push esi
    DB 0C7h,006h,094h,000h,000h,000h ; 00001368 mov dword ptr [esi], 0x94
    DB 0FFh,015h,028h,070h,000h,010h ; 0000136E call dword ptr [0x10007028]
    DB 085h,0C0h ; 00001374 test eax, eax
    DB 00Fh,084h,034h,001h,000h,000h ; 00001376 je 0x14b0
    DB 08Bh,04Eh,010h ; 0000137C mov ecx, dword ptr [esi + 0x10]
    DB 089h,00Dh,038h,0A1h,000h,010h ; 0000137F mov dword ptr [0x1000a138], ecx
    DB 08Bh,046h,004h ; 00001385 mov eax, dword ptr [esi + 4]
    DB 0A3h,044h,0A1h,000h,010h ; 00001388 mov dword ptr [0x1000a144], eax
    DB 08Bh,056h,008h ; 0000138D mov edx, dword ptr [esi + 8]
    DB 089h,015h,048h,0A1h,000h,010h ; 00001390 mov dword ptr [0x1000a148], edx
    DB 08Bh,076h,00Ch ; 00001396 mov esi, dword ptr [esi + 0xc]
    DB 081h,0E6h,0FFh,07Fh,000h,000h ; 00001399 and esi, 0x7fff
    DB 083h,0F9h,002h ; 0000139F cmp ecx, 2
    DB 089h,035h,03Ch,0A1h,000h,010h ; 000013A2 mov dword ptr [0x1000a13c], esi
    DB 074h,00Ch ; 000013A8 je 0x13b6
    DB 081h,0CEh,000h,080h,000h,000h ; 000013AA or esi, 0x8000
    DB 089h,035h,03Ch,0A1h,000h,010h ; 000013B0 mov dword ptr [0x1000a13c], esi
    DB 0C1h,0E0h,008h ; 000013B6 shl eax, 8
    DB 003h,0C2h ; 000013B9 add eax, edx
    DB 06Ah,001h ; 000013BB push 1
    DB 0A3h,040h,0A1h,000h,010h ; 000013BD mov dword ptr [0x1000a140], eax
    DB 0E8h,0E1h,00Eh,000h,000h ; 000013C2 call 0x22a8
    DB 085h,0C0h ; 000013C7 test eax, eax
    DB 059h ; 000013C9 pop ecx
    DB 00Fh,084h,0E0h,000h,000h,000h ; 000013CA je 0x14b0
    DB 0E8h,0D5h,005h,000h,000h ; 000013D0 call 0x19aa
    DB 085h,0C0h ; 000013D5 test eax, eax
    DB 075h,00Ah ; 000013D7 jne 0x13e3
    DB 0E8h,01Bh,00Fh,000h,000h ; 000013D9 call 0x22f9
    DB 0E9h,0CDh,000h,000h,000h ; 000013DE jmp 0x14b0
    DB 0E8h,01Eh,00Eh,000h,000h ; 000013E3 call 0x2206
    DB 0FFh,015h,024h,070h,000h,010h ; 000013E8 call dword ptr [0x10007024]
    DB 0A3h,054h,0A9h,000h,010h ; 000013EE mov dword ptr [0x1000a954], eax
    DB 0E8h,0ECh,00Ch,000h,000h ; 000013F3 call 0x20e4
    DB 0A3h,024h,0A1h,000h,010h ; 000013F8 mov dword ptr [0x1000a124], eax
    DB 0E8h,0C3h,007h,000h,000h ; 000013FD call 0x1bc5
    DB 085h,0C0h ; 00001402 test eax, eax
    DB 07Ch,02Eh ; 00001404 jl 0x1434
    DB 0E8h,037h,00Ch,000h,000h ; 00001406 call 0x2042
    DB 085h,0C0h ; 0000140B test eax, eax
    DB 07Ch,020h ; 0000140D jl 0x142f
    DB 0E8h,0FBh,009h,000h,000h ; 0000140F call 0x1e0f
    DB 085h,0C0h ; 00001414 test eax, eax
    DB 07Ch,017h ; 00001416 jl 0x142f
    DB 06Ah,000h ; 00001418 push 0
    DB 0E8h,01Eh,002h,000h,000h ; 0000141A call 0x163d
    DB 085h,0C0h ; 0000141F test eax, eax
    DB 059h ; 00001421 pop ecx
    DB 075h,00Bh ; 00001422 jne 0x142f
    DB 0FFh,005h,020h,0A1h,000h,010h ; 00001424 inc dword ptr [0x1000a120]
    DB 0E9h,092h,000h,000h,000h ; 0000142A jmp 0x14c1
    DB 0E8h,08Fh,009h,000h,000h ; 0000142F call 0x1dc3
    DB 0E8h,05Ah,003h,000h,000h ; 00001434 call 0x1793
    DB 0EBh,09Eh ; 00001439 jmp 0x13d9
    DB 085h,0C0h ; 0000143B test eax, eax
    DB 075h,02Ch ; 0000143D jne 0x146b
    DB 039h,005h,020h,0A1h,000h,010h ; 0000143F cmp dword ptr [0x1000a120], eax
    DB 07Eh,069h ; 00001445 jle 0x14b0
    DB 0FFh,00Dh,020h,0A1h,000h,010h ; 00001447 dec dword ptr [0x1000a120]
    DB 039h,005h,074h,0A1h,000h,010h ; 0000144D cmp dword ptr [0x1000a174], eax
    DB 075h,005h ; 00001453 jne 0x145a
    DB 0E8h,021h,003h,000h,000h ; 00001455 call 0x177b
    DB 0E8h,064h,009h,000h,000h ; 0000145A call 0x1dc3
    DB 0E8h,02Fh,003h,000h,000h ; 0000145F call 0x1793
    DB 0E8h,090h,00Eh,000h,000h ; 00001464 call 0x22f9
    DB 0EBh,056h ; 00001469 jmp 0x14c1
    DB 083h,0F8h,002h ; 0000146B cmp eax, 2
    DB 075h,044h ; 0000146E jne 0x14b4
    DB 068h,08Ch,000h,000h,000h ; 00001470 push 0x8c
    DB 06Ah,001h ; 00001475 push 1
    DB 0E8h,08Eh,006h,000h,000h ; 00001477 call 0x1b0a
    DB 08Bh,0F0h ; 0000147C mov esi, eax
    DB 085h,0F6h ; 0000147E test esi, esi
    DB 059h ; 00001480 pop ecx
    DB 059h ; 00001481 pop ecx
    DB 074h,02Ch ; 00001482 je 0x14b0
    DB 056h ; 00001484 push esi
    DB 0FFh,035h,068h,090h,000h,010h ; 00001485 push dword ptr [0x10009068]
    DB 0FFh,015h,084h,0A1h,000h,010h ; 0000148B call dword ptr [0x1000a184]
    DB 085h,0C0h ; 00001491 test eax, eax
    DB 056h ; 00001493 push esi
    DB 074h,014h ; 00001494 je 0x14aa
    DB 0E8h,015h,003h,000h,000h ; 00001496 call 0x17b0
    DB 059h ; 0000149B pop ecx
    DB 0FFh,015h,018h,070h,000h,010h ; 0000149C call dword ptr [0x10007018]
    DB 083h,04Eh,004h,0FFh ; 000014A2 or dword ptr [esi + 4], 0xffffffff
    DB 089h,006h ; 000014A6 mov dword ptr [esi], eax
    DB 0EBh,017h ; 000014A8 jmp 0x14c1
    DB 0E8h,0EAh,005h,000h,000h ; 000014AA call 0x1a99
    DB 059h ; 000014AF pop ecx
    DB 033h,0C0h ; 000014B0 xor eax, eax
    DB 0EBh,010h ; 000014B2 jmp 0x14c4
    DB 083h,0F8h,003h ; 000014B4 cmp eax, 3
    DB 075h,008h ; 000014B7 jne 0x14c1
    DB 06Ah,000h ; 000014B9 push 0
    DB 0E8h,0BBh,004h,000h,000h ; 000014BB call 0x197b
    DB 059h ; 000014C0 pop ecx
    DB 033h,0C0h ; 000014C1 xor eax, eax
    DB 040h ; 000014C3 inc eax
    DB 08Dh,065h,0FCh ; 000014C4 lea esp, [ebp - 4]
    DB 05Eh ; 000014C7 pop esi
    DB 05Dh ; 000014C8 pop ebp
    DB 0C2h,00Ch,000h ; 000014C9 ret 0xc
    DB 06Ah,00Ch ; 000014CC push 0xc
    DB 068h,0C0h,071h,000h,010h ; 000014CE push 0x100071c0
    DB 0E8h,064h,010h,000h,000h ; 000014D3 call 0x253c
    DB 033h,0C0h ; 000014D8 xor eax, eax
    DB 040h ; 000014DA inc eax
    DB 089h,045h,0E4h ; 000014DB mov dword ptr [ebp - 0x1c], eax
    DB 08Bh,075h,00Ch ; 000014DE mov esi, dword ptr [ebp + 0xc]
    DB 033h,0FFh ; 000014E1 xor edi, edi
    DB 03Bh,0F7h ; 000014E3 cmp esi, edi
    DB 075h,00Ch ; 000014E5 jne 0x14f3
    DB 039h,03Dh,020h,0A1h,000h,010h ; 000014E7 cmp dword ptr [0x1000a120], edi
    DB 00Fh,084h,0B3h,000h,000h,000h ; 000014ED je 0x15a6
    DB 089h,07Dh,0FCh ; 000014F3 mov dword ptr [ebp - 4], edi
    DB 03Bh,0F0h ; 000014F6 cmp esi, eax
    DB 074h,005h ; 000014F8 je 0x14ff
    DB 083h,0FEh,002h ; 000014FA cmp esi, 2
    DB 075h,031h ; 000014FD jne 0x1530
    DB 0A1h,058h,0A9h,000h,010h ; 000014FF mov eax, dword ptr [0x1000a958]
    DB 03Bh,0C7h ; 00001504 cmp eax, edi
    DB 074h,00Ch ; 00001506 je 0x1514
    DB 0FFh,075h,010h ; 00001508 push dword ptr [ebp + 0x10]
    DB 056h ; 0000150B push esi
    DB 0FFh,075h,008h ; 0000150C push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 0000150F call eax
    DB 089h,045h,0E4h ; 00001511 mov dword ptr [ebp - 0x1c], eax
    DB 039h,07Dh,0E4h ; 00001514 cmp dword ptr [ebp - 0x1c], edi
    DB 00Fh,084h,085h,000h,000h,000h ; 00001517 je 0x15a2
    DB 0FFh,075h,010h ; 0000151D push dword ptr [ebp + 0x10]
    DB 056h ; 00001520 push esi
    DB 0FFh,075h,008h ; 00001521 push dword ptr [ebp + 8]
    DB 0E8h,022h,0FEh,0FFh,0FFh ; 00001524 call 0x134b
    DB 089h,045h,0E4h ; 00001529 mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C7h ; 0000152C cmp eax, edi
    DB 074h,072h ; 0000152E je 0x15a2
    DB 08Bh,05Dh,010h ; 00001530 mov ebx, dword ptr [ebp + 0x10]
    DB 053h ; 00001533 push ebx
    DB 056h ; 00001534 push esi
    DB 0FFh,075h,008h ; 00001535 push dword ptr [ebp + 8]
    DB 0E8h,013h,0FDh,0FFh,0FFh ; 00001538 call 0x1250
    DB 089h,045h,0E4h ; 0000153D mov dword ptr [ebp - 0x1c], eax
    DB 083h,0FEh,001h ; 00001540 cmp esi, 1
    DB 075h,00Eh ; 00001543 jne 0x1553
    DB 03Bh,0C7h ; 00001545 cmp eax, edi
    DB 075h,00Ah ; 00001547 jne 0x1553
    DB 053h ; 00001549 push ebx
    DB 057h ; 0000154A push edi
    DB 0FFh,075h,008h ; 0000154B push dword ptr [ebp + 8]
    DB 0E8h,0F8h,0FDh,0FFh,0FFh ; 0000154E call 0x134b
    DB 03Bh,0F7h ; 00001553 cmp esi, edi
    DB 074h,005h ; 00001555 je 0x155c
    DB 083h,0FEh,003h ; 00001557 cmp esi, 3
    DB 075h,029h ; 0000155A jne 0x1585
    DB 053h ; 0000155C push ebx
    DB 056h ; 0000155D push esi
    DB 0FFh,075h,008h ; 0000155E push dword ptr [ebp + 8]
    DB 0E8h,0E5h,0FDh,0FFh,0FFh ; 00001561 call 0x134b
    DB 085h,0C0h ; 00001566 test eax, eax
    DB 075h,003h ; 00001568 jne 0x156d
    DB 089h,07Dh,0E4h ; 0000156A mov dword ptr [ebp - 0x1c], edi
    DB 039h,07Dh,0E4h ; 0000156D cmp dword ptr [ebp - 0x1c], edi
    DB 074h,013h ; 00001570 je 0x1585
    DB 0A1h,058h,0A9h,000h,010h ; 00001572 mov eax, dword ptr [0x1000a958]
    DB 03Bh,0C7h ; 00001577 cmp eax, edi
    DB 074h,00Ah ; 00001579 je 0x1585
    DB 053h ; 0000157B push ebx
    DB 056h ; 0000157C push esi
    DB 0FFh,075h,008h ; 0000157D push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 00001580 call eax
    DB 089h,045h,0E4h ; 00001582 mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00001585 or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,045h,0E4h ; 00001589 mov eax, dword ptr [ebp - 0x1c]
    DB 0EBh,01Ah ; 0000158C jmp 0x15a8
    DB 08Bh,045h,0ECh ; 0000158E mov eax, dword ptr [ebp - 0x14]
    DB 08Bh,008h ; 00001591 mov ecx, dword ptr [eax]
    DB 08Bh,009h ; 00001593 mov ecx, dword ptr [ecx]
    DB 050h ; 00001595 push eax
    DB 051h ; 00001596 push ecx
    DB 0E8h,085h,00Fh,000h,000h ; 00001597 call 0x2521
    DB 059h ; 0000159C pop ecx
    DB 059h ; 0000159D pop ecx
    DB 0C3h ; 0000159E ret
    DB 08Bh,065h,0E8h ; 0000159F mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 000015A2 or dword ptr [ebp - 4], 0xffffffff
    DB 033h,0C0h ; 000015A6 xor eax, eax
    DB 0E8h,0CAh,00Fh,000h,000h ; 000015A8 call 0x2577
    DB 0C2h,00Ch,000h ; 000015AD ret 0xc
    DB 0A1h,02Ch,0A1h,000h,010h ; 000015B0 mov eax, dword ptr [0x1000a12c]
    DB 083h,0F8h,001h ; 000015B5 cmp eax, 1
    DB 074h,00Dh ; 000015B8 je 0x15c7
    DB 085h,0C0h ; 000015BA test eax, eax
    DB 075h,00Eh ; 000015BC jne 0x15cc
    DB 083h,03Dh,030h,0A1h,000h,010h,001h ; 000015BE cmp dword ptr [0x1000a130], 1
    DB 075h,005h ; 000015C5 jne 0x15cc
    DB 0E8h,03Ch,012h,000h,000h ; 000015C7 call 0x2808
    DB 0FFh,074h,024h,004h ; 000015CC push dword ptr [esp + 4]
    DB 0E8h,0BCh,010h,000h,000h ; 000015D0 call 0x2691
    DB 068h,0FFh,000h,000h,000h ; 000015D5 push 0xff
    DB 0FFh,015h,064h,090h,000h,010h ; 000015DA call dword ptr [0x10009064]
    DB 059h ; 000015E0 pop ecx
    DB 059h ; 000015E1 pop ecx
    DB 0C3h ; 000015E2 ret
    DB 068h,0DCh,071h,000h,010h ; 000015E3 push 0x100071dc
    DB 0FFh,015h,034h,070h,000h,010h ; 000015E8 call dword ptr [0x10007034]
    DB 085h,0C0h ; 000015EE test eax, eax
    DB 074h,016h ; 000015F0 je 0x1608
    DB 068h,0CCh,071h,000h,010h ; 000015F2 push 0x100071cc
    DB 050h ; 000015F7 push eax
    DB 0FFh,015h,030h,070h,000h,010h ; 000015F8 call dword ptr [0x10007030]
    DB 085h,0C0h ; 000015FE test eax, eax
    DB 074h,006h ; 00001600 je 0x1608
    DB 0FFh,074h,024h,004h ; 00001602 push dword ptr [esp + 4]
    DB 0FFh,0D0h ; 00001606 call eax
    DB 0FFh,074h,024h,004h ; 00001608 push dword ptr [esp + 4]
    DB 0FFh,015h,02Ch,070h,000h,010h ; 0000160C call dword ptr [0x1000702c]
    DB 0CCh ; 00001612 int3
    DB 06Ah,008h ; 00001613 push 8
    DB 0E8h,07Ah,013h,000h,000h ; 00001615 call 0x2994
    DB 059h ; 0000161A pop ecx
    DB 0C3h ; 0000161B ret
    DB 06Ah,008h ; 0000161C push 8
    DB 0E8h,0BCh,012h,000h,000h ; 0000161E call 0x28df
    DB 059h ; 00001623 pop ecx
    DB 0C3h ; 00001624 ret
    DB 056h ; 00001625 push esi
    DB 08Bh,0F0h ; 00001626 mov esi, eax
    DB 0EBh,00Bh ; 00001628 jmp 0x1635
    DB 08Bh,006h ; 0000162A mov eax, dword ptr [esi]
    DB 085h,0C0h ; 0000162C test eax, eax
    DB 074h,002h ; 0000162E je 0x1632
    DB 0FFh,0D0h ; 00001630 call eax
    DB 083h,0C6h,004h ; 00001632 add esi, 4
    DB 03Bh,074h,024h,008h ; 00001635 cmp esi, dword ptr [esp + 8]
    DB 072h,0EFh ; 00001639 jb 0x162a
    DB 05Eh ; 0000163B pop esi
    DB 0C3h ; 0000163C ret
    DB 0A1h,050h,0A9h,000h,010h ; 0000163D mov eax, dword ptr [0x1000a950]
    DB 085h,0C0h ; 00001642 test eax, eax
    DB 074h,007h ; 00001644 je 0x164d
    DB 0FFh,074h,024h,004h ; 00001646 push dword ptr [esp + 4]
    DB 0FFh,0D0h ; 0000164A call eax
    DB 059h ; 0000164C pop ecx
    DB 056h ; 0000164D push esi
    DB 057h ; 0000164E push edi
    DB 0B9h,00Ch,090h,000h,010h ; 0000164F mov ecx, 0x1000900c
    DB 0BFh,018h,090h,000h,010h ; 00001654 mov edi, 0x10009018
    DB 033h,0C0h ; 00001659 xor eax, eax
    DB 03Bh,0CFh ; 0000165B cmp ecx, edi
    DB 08Bh,0F1h ; 0000165D mov esi, ecx
    DB 073h,017h ; 0000165F jae 0x1678
    DB 085h,0C0h ; 00001661 test eax, eax
    DB 075h,03Fh ; 00001663 jne 0x16a4
    DB 08Bh,00Eh ; 00001665 mov ecx, dword ptr [esi]
    DB 085h,0C9h ; 00001667 test ecx, ecx
    DB 074h,002h ; 00001669 je 0x166d
    DB 0FFh,0D1h ; 0000166B call ecx
    DB 083h,0C6h,004h ; 0000166D add esi, 4
    DB 03Bh,0F7h ; 00001670 cmp esi, edi
    DB 072h,0EDh ; 00001672 jb 0x1661
    DB 085h,0C0h ; 00001674 test eax, eax
    DB 075h,02Ch ; 00001676 jne 0x16a4
    DB 068h,04Ah,022h,000h,010h ; 00001678 push 0x1000224a
    DB 0E8h,023h,014h,000h,000h ; 0000167D call 0x2aa5
    DB 0BEh,000h,090h,000h,010h ; 00001682 mov esi, 0x10009000
    DB 08Bh,0C6h ; 00001687 mov eax, esi
    DB 0BFh,008h,090h,000h,010h ; 00001689 mov edi, 0x10009008
    DB 03Bh,0C7h ; 0000168E cmp eax, edi
    DB 059h ; 00001690 pop ecx
    DB 073h,00Fh ; 00001691 jae 0x16a2
    DB 08Bh,006h ; 00001693 mov eax, dword ptr [esi]
    DB 085h,0C0h ; 00001695 test eax, eax
    DB 074h,002h ; 00001697 je 0x169b
    DB 0FFh,0D0h ; 00001699 call eax
    DB 083h,0C6h,004h ; 0000169B add esi, 4
    DB 03Bh,0F7h ; 0000169E cmp esi, edi
    DB 072h,0F1h ; 000016A0 jb 0x1693
    DB 033h,0C0h ; 000016A2 xor eax, eax
    DB 05Fh ; 000016A4 pop edi
    DB 05Eh ; 000016A5 pop esi
    DB 0C3h ; 000016A6 ret
    DB 06Ah,008h ; 000016A7 push 8
    DB 068h,0E8h,071h,000h,010h ; 000016A9 push 0x100071e8
    DB 0E8h,089h,00Eh,000h,000h ; 000016AE call 0x253c
    DB 06Ah,008h ; 000016B3 push 8
    DB 0E8h,0DAh,012h,000h,000h ; 000016B5 call 0x2994
    DB 059h ; 000016BA pop ecx
    DB 033h,0FFh ; 000016BB xor edi, edi
    DB 089h,07Dh,0FCh ; 000016BD mov dword ptr [ebp - 4], edi
    DB 033h,0F6h ; 000016C0 xor esi, esi
    DB 046h ; 000016C2 inc esi
    DB 039h,035h,078h,0A1h,000h,010h ; 000016C3 cmp dword ptr [0x1000a178], esi
    DB 075h,010h ; 000016C9 jne 0x16db
    DB 0FFh,075h,008h ; 000016CB push dword ptr [ebp + 8]
    DB 0FFh,015h,03Ch,070h,000h,010h ; 000016CE call dword ptr [0x1000703c]
    DB 050h ; 000016D4 push eax
    DB 0FFh,015h,038h,070h,000h,010h ; 000016D5 call dword ptr [0x10007038]
    DB 089h,035h,074h,0A1h,000h,010h ; 000016DB mov dword ptr [0x1000a174], esi
    DB 08Ah,045h,010h ; 000016E1 mov al, byte ptr [ebp + 0x10]
    DB 0A2h,070h,0A1h,000h,010h ; 000016E4 mov byte ptr [0x1000a170], al
    DB 039h,07Dh,00Ch ; 000016E9 cmp dword ptr [ebp + 0xc], edi
    DB 075h,037h ; 000016EC jne 0x1725
    DB 039h,03Dh,048h,0A9h,000h,010h ; 000016EE cmp dword ptr [0x1000a948], edi
    DB 074h,01Fh ; 000016F4 je 0x1715
    DB 0A1h,044h,0A9h,000h,010h ; 000016F6 mov eax, dword ptr [0x1000a944]
    DB 083h,0E8h,004h ; 000016FB sub eax, 4
    DB 0A3h,044h,0A9h,000h,010h ; 000016FE mov dword ptr [0x1000a944], eax
    DB 03Bh,005h,048h,0A9h,000h,010h ; 00001703 cmp eax, dword ptr [0x1000a948]
    DB 072h,00Ah ; 00001709 jb 0x1715
    DB 08Bh,000h ; 0000170B mov eax, dword ptr [eax]
    DB 03Bh,0C7h ; 0000170D cmp eax, edi
    DB 074h,0E5h ; 0000170F je 0x16f6
    DB 0FFh,0D0h ; 00001711 call eax
    DB 0EBh,0E1h ; 00001713 jmp 0x16f6
    DB 068h,020h,090h,000h,010h ; 00001715 push 0x10009020
    DB 0B8h,01Ch,090h,000h,010h ; 0000171A mov eax, 0x1000901c
    DB 0E8h,001h,0FFh,0FFh,0FFh ; 0000171F call 0x1625
    DB 059h ; 00001724 pop ecx
    DB 068h,028h,090h,000h,010h ; 00001725 push 0x10009028
    DB 0B8h,024h,090h,000h,010h ; 0000172A mov eax, 0x10009024
    DB 0E8h,0F1h,0FEh,0FFh,0FFh ; 0000172F call 0x1625
    DB 059h ; 00001734 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00001735 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,018h,000h,000h,000h ; 00001739 call 0x1756
    DB 039h,07Dh,010h ; 0000173E cmp dword ptr [ebp + 0x10], edi
    DB 075h,021h ; 00001741 jne 0x1764
    DB 089h,035h,078h,0A1h,000h,010h ; 00001743 mov dword ptr [0x1000a178], esi
    DB 0FFh,075h,008h ; 00001749 push dword ptr [ebp + 8]
    DB 0E8h,092h,0FEh,0FFh,0FFh ; 0000174C call 0x15e3
    DB 033h,0FFh ; 00001751 xor edi, edi
    DB 033h,0F6h ; 00001753 xor esi, esi
    DB 046h ; 00001755 inc esi
    DB 039h,07Dh,010h ; 00001756 cmp dword ptr [ebp + 0x10], edi
    DB 074h,008h ; 00001759 je 0x1763
    DB 06Ah,008h ; 0000175B push 8
    DB 0E8h,07Dh,011h,000h,000h ; 0000175D call 0x28df
    DB 059h ; 00001762 pop ecx
    DB 0C3h ; 00001763 ret
    DB 0E8h,00Eh,00Eh,000h,000h ; 00001764 call 0x2577
    DB 0C3h ; 00001769 ret
    DB 06Ah,000h ; 0000176A push 0
    DB 06Ah,001h ; 0000176C push 1
    DB 0FFh,074h,024h,00Ch ; 0000176E push dword ptr [esp + 0xc]
    DB 0E8h,030h,0FFh,0FFh,0FFh ; 00001772 call 0x16a7
    DB 083h,0C4h,00Ch ; 00001777 add esp, 0xc
    DB 0C3h ; 0000177A ret
    DB 06Ah,001h ; 0000177B push 1
    DB 06Ah,000h ; 0000177D push 0
    DB 06Ah,000h ; 0000177F push 0
    DB 0E8h,021h,0FFh,0FFh,0FFh ; 00001781 call 0x16a7
    DB 083h,0C4h,00Ch ; 00001786 add esp, 0xc
    DB 0C3h ; 00001789 ret
    DB 0FFh,015h,040h,070h,000h,010h ; 0000178A call dword ptr [0x10007040]
    DB 0C2h,004h,000h ; 00001790 ret 4
    DB 0A1h,068h,090h,000h,010h ; 00001793 mov eax, dword ptr [0x10009068]
    DB 083h,0F8h,0FFh ; 00001798 cmp eax, -1
    DB 074h,00Eh ; 0000179B je 0x17ab
    DB 050h ; 0000179D push eax
    DB 0FFh,015h,088h,0A1h,000h,010h ; 0000179E call dword ptr [0x1000a188]
    DB 083h,00Dh,068h,090h,000h,010h,0FFh ; 000017A4 or dword ptr [0x10009068], 0xffffffff
    DB 0E9h,0DAh,010h,000h,000h ; 000017AB jmp 0x288a
    DB 08Bh,044h,024h,004h ; 000017B0 mov eax, dword ptr [esp + 4]
    DB 0C7h,040h,054h,0A0h,090h,000h,010h ; 000017B4 mov dword ptr [eax + 0x54], 0x100090a0
    DB 0C7h,040h,014h,001h,000h,000h,000h ; 000017BB mov dword ptr [eax + 0x14], 1
    DB 0C3h ; 000017C2 ret
    DB 053h ; 000017C3 push ebx
    DB 056h ; 000017C4 push esi
    DB 0FFh,015h,048h,070h,000h,010h ; 000017C5 call dword ptr [0x10007048]
    DB 0FFh,035h,068h,090h,000h,010h ; 000017CB push dword ptr [0x10009068]
    DB 08Bh,0D8h ; 000017D1 mov ebx, eax
    DB 0FFh,015h,080h,0A1h,000h,010h ; 000017D3 call dword ptr [0x1000a180]
    DB 08Bh,0F0h ; 000017D9 mov esi, eax
    DB 085h,0F6h ; 000017DB test esi, esi
    DB 075h,049h ; 000017DD jne 0x1828
    DB 068h,08Ch,000h,000h,000h ; 000017DF push 0x8c
    DB 06Ah,001h ; 000017E4 push 1
    DB 0E8h,01Fh,003h,000h,000h ; 000017E6 call 0x1b0a
    DB 08Bh,0F0h ; 000017EB mov esi, eax
    DB 085h,0F6h ; 000017ED test esi, esi
    DB 059h ; 000017EF pop ecx
    DB 059h ; 000017F0 pop ecx
    DB 074h,02Dh ; 000017F1 je 0x1820
    DB 056h ; 000017F3 push esi
    DB 0FFh,035h,068h,090h,000h,010h ; 000017F4 push dword ptr [0x10009068]
    DB 0FFh,015h,084h,0A1h,000h,010h ; 000017FA call dword ptr [0x1000a184]
    DB 085h,0C0h ; 00001800 test eax, eax
    DB 074h,01Ch ; 00001802 je 0x1820
    DB 0C7h,046h,054h,0A0h,090h,000h,010h ; 00001804 mov dword ptr [esi + 0x54], 0x100090a0
    DB 0C7h,046h,014h,001h,000h,000h,000h ; 0000180B mov dword ptr [esi + 0x14], 1
    DB 0FFh,015h,018h,070h,000h,010h ; 00001812 call dword ptr [0x10007018]
    DB 083h,04Eh,004h,0FFh ; 00001818 or dword ptr [esi + 4], 0xffffffff
    DB 089h,006h ; 0000181C mov dword ptr [esi], eax
    DB 0EBh,008h ; 0000181E jmp 0x1828
    DB 06Ah,010h ; 00001820 push 0x10
    DB 0E8h,089h,0FDh,0FFh,0FFh ; 00001822 call 0x15b0
    DB 059h ; 00001827 pop ecx
    DB 053h ; 00001828 push ebx
    DB 0FFh,015h,044h,070h,000h,010h ; 00001829 call dword ptr [0x10007044]
    DB 08Bh,0C6h ; 0000182F mov eax, esi
    DB 05Eh ; 00001831 pop esi
    DB 05Bh ; 00001832 pop ebx
    DB 0C3h ; 00001833 ret
    DB 06Ah,010h ; 00001834 push 0x10
    DB 068h,0F8h,071h,000h,010h ; 00001836 push 0x100071f8
    DB 0E8h,0FCh,00Ch,000h,000h ; 0000183B call 0x253c
    DB 08Bh,075h,008h ; 00001840 mov esi, dword ptr [ebp + 8]
    DB 033h,0FFh ; 00001843 xor edi, edi
    DB 03Bh,0F7h ; 00001845 cmp esi, edi
    DB 00Fh,084h,00Ch,001h,000h,000h ; 00001847 je 0x1959
    DB 08Bh,046h,024h ; 0000184D mov eax, dword ptr [esi + 0x24]
    DB 03Bh,0C7h ; 00001850 cmp eax, edi
    DB 074h,007h ; 00001852 je 0x185b
    DB 050h ; 00001854 push eax
    DB 0E8h,03Fh,002h,000h,000h ; 00001855 call 0x1a99
    DB 059h ; 0000185A pop ecx
    DB 08Bh,046h,02Ch ; 0000185B mov eax, dword ptr [esi + 0x2c]
    DB 03Bh,0C7h ; 0000185E cmp eax, edi
    DB 074h,007h ; 00001860 je 0x1869
    DB 050h ; 00001862 push eax
    DB 0E8h,031h,002h,000h,000h ; 00001863 call 0x1a99
    DB 059h ; 00001868 pop ecx
    DB 08Bh,046h,034h ; 00001869 mov eax, dword ptr [esi + 0x34]
    DB 03Bh,0C7h ; 0000186C cmp eax, edi
    DB 074h,007h ; 0000186E je 0x1877
    DB 050h ; 00001870 push eax
    DB 0E8h,023h,002h,000h,000h ; 00001871 call 0x1a99
    DB 059h ; 00001876 pop ecx
    DB 08Bh,046h,03Ch ; 00001877 mov eax, dword ptr [esi + 0x3c]
    DB 03Bh,0C7h ; 0000187A cmp eax, edi
    DB 074h,007h ; 0000187C je 0x1885
    DB 050h ; 0000187E push eax
    DB 0E8h,015h,002h,000h,000h ; 0000187F call 0x1a99
    DB 059h ; 00001884 pop ecx
    DB 08Bh,046h,044h ; 00001885 mov eax, dword ptr [esi + 0x44]
    DB 03Bh,0C7h ; 00001888 cmp eax, edi
    DB 074h,007h ; 0000188A je 0x1893
    DB 050h ; 0000188C push eax
    DB 0E8h,007h,002h,000h,000h ; 0000188D call 0x1a99
    DB 059h ; 00001892 pop ecx
    DB 08Bh,046h,048h ; 00001893 mov eax, dword ptr [esi + 0x48]
    DB 03Bh,0C7h ; 00001896 cmp eax, edi
    DB 074h,007h ; 00001898 je 0x18a1
    DB 050h ; 0000189A push eax
    DB 0E8h,0F9h,001h,000h,000h ; 0000189B call 0x1a99
    DB 059h ; 000018A0 pop ecx
    DB 08Bh,046h,054h ; 000018A1 mov eax, dword ptr [esi + 0x54]
    DB 03Dh,0A0h,090h,000h,010h ; 000018A4 cmp eax, 0x100090a0
    DB 074h,007h ; 000018A9 je 0x18b2
    DB 050h ; 000018AB push eax
    DB 0E8h,0E8h,001h,000h,000h ; 000018AC call 0x1a99
    DB 059h ; 000018B1 pop ecx
    DB 06Ah,00Dh ; 000018B2 push 0xd
    DB 0E8h,0DBh,010h,000h,000h ; 000018B4 call 0x2994
    DB 059h ; 000018B9 pop ecx
    DB 089h,07Dh,0FCh ; 000018BA mov dword ptr [ebp - 4], edi
    DB 08Bh,046h,060h ; 000018BD mov eax, dword ptr [esi + 0x60]
    DB 089h,045h,0E4h ; 000018C0 mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C7h ; 000018C3 cmp eax, edi
    DB 074h,013h ; 000018C5 je 0x18da
    DB 0FFh,008h ; 000018C7 dec dword ptr [eax]
    DB 075h,00Fh ; 000018C9 jne 0x18da
    DB 03Bh,005h,0E8h,0A5h,000h,010h ; 000018CB cmp eax, dword ptr [0x1000a5e8]
    DB 074h,007h ; 000018D1 je 0x18da
    DB 050h ; 000018D3 push eax
    DB 0E8h,0C0h,001h,000h,000h ; 000018D4 call 0x1a99
    DB 059h ; 000018D9 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 000018DA or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,083h,000h,000h,000h ; 000018DE call 0x1966
    DB 06Ah,00Ch ; 000018E3 push 0xc
    DB 0E8h,0AAh,010h,000h,000h ; 000018E5 call 0x2994
    DB 059h ; 000018EA pop ecx
    DB 0C7h,045h,0FCh,001h,000h,000h,000h ; 000018EB mov dword ptr [ebp - 4], 1
    DB 08Bh,046h,064h ; 000018F2 mov eax, dword ptr [esi + 0x64]
    DB 089h,045h,0E0h ; 000018F5 mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C7h ; 000018F8 cmp eax, edi
    DB 074h,04Dh ; 000018FA je 0x1949
    DB 0FFh,008h ; 000018FC dec dword ptr [eax]
    DB 039h,078h,02Ch ; 000018FE cmp dword ptr [eax + 0x2c], edi
    DB 074h,005h ; 00001901 je 0x1908
    DB 08Bh,048h,02Ch ; 00001903 mov ecx, dword ptr [eax + 0x2c]
    DB 0FFh,009h ; 00001906 dec dword ptr [ecx]
    DB 039h,078h,034h ; 00001908 cmp dword ptr [eax + 0x34], edi
    DB 074h,005h ; 0000190B je 0x1912
    DB 08Bh,048h,034h ; 0000190D mov ecx, dword ptr [eax + 0x34]
    DB 0FFh,009h ; 00001910 dec dword ptr [ecx]
    DB 039h,078h,030h ; 00001912 cmp dword ptr [eax + 0x30], edi
    DB 074h,005h ; 00001915 je 0x191c
    DB 08Bh,048h,030h ; 00001917 mov ecx, dword ptr [eax + 0x30]
    DB 0FFh,009h ; 0000191A dec dword ptr [ecx]
    DB 039h,078h,040h ; 0000191C cmp dword ptr [eax + 0x40], edi
    DB 074h,005h ; 0000191F je 0x1926
    DB 08Bh,048h,040h ; 00001921 mov ecx, dword ptr [eax + 0x40]
    DB 0FFh,009h ; 00001924 dec dword ptr [ecx]
    DB 08Bh,048h,04Ch ; 00001926 mov ecx, dword ptr [eax + 0x4c]
    DB 0FFh,089h,0B4h,000h,000h,000h ; 00001929 dec dword ptr [ecx + 0xb4]
    DB 03Bh,005h,03Ch,093h,000h,010h ; 0000192F cmp eax, dword ptr [0x1000933c]
    DB 074h,012h ; 00001935 je 0x1949
    DB 03Dh,0E8h,092h,000h,010h ; 00001937 cmp eax, 0x100092e8
    DB 074h,00Bh ; 0000193C je 0x1949
    DB 039h,038h ; 0000193E cmp dword ptr [eax], edi
    DB 075h,007h ; 00001940 jne 0x1949
    DB 050h ; 00001942 push eax
    DB 0E8h,06Fh,011h,000h,000h ; 00001943 call 0x2ab7
    DB 059h ; 00001948 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00001949 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,020h,000h,000h,000h ; 0000194D call 0x1972
    DB 056h ; 00001952 push esi
    DB 0E8h,041h,001h,000h,000h ; 00001953 call 0x1a99
    DB 059h ; 00001958 pop ecx
    DB 0E8h,019h,00Ch,000h,000h ; 00001959 call 0x2577
    DB 0C2h,004h,000h ; 0000195E ret 4
    DB 033h,0FFh ; 00001961 xor edi, edi
    DB 08Bh,075h,008h ; 00001963 mov esi, dword ptr [ebp + 8]
    DB 06Ah,00Dh ; 00001966 push 0xd
    DB 0E8h,072h,00Fh,000h,000h ; 00001968 call 0x28df
    DB 059h ; 0000196D pop ecx
    DB 0C3h ; 0000196E ret
    DB 08Bh,075h,008h ; 0000196F mov esi, dword ptr [ebp + 8]
    DB 06Ah,00Ch ; 00001972 push 0xc
    DB 0E8h,066h,00Fh,000h,000h ; 00001974 call 0x28df
    DB 059h ; 00001979 pop ecx
    DB 0C3h ; 0000197A ret
    DB 08Bh,00Dh,068h,090h,000h,010h ; 0000197B mov ecx, dword ptr [0x10009068]
    DB 083h,0F9h,0FFh ; 00001981 cmp ecx, -1
    DB 074h,023h ; 00001984 je 0x19a9
    DB 08Bh,044h,024h,004h ; 00001986 mov eax, dword ptr [esp + 4]
    DB 085h,0C0h ; 0000198A test eax, eax
    DB 075h,007h ; 0000198C jne 0x1995
    DB 051h ; 0000198E push ecx
    DB 0FFh,015h,080h,0A1h,000h,010h ; 0000198F call dword ptr [0x1000a180]
    DB 050h ; 00001995 push eax
    DB 0E8h,099h,0FEh,0FFh,0FFh ; 00001996 call 0x1834
    DB 06Ah,000h ; 0000199B push 0
    DB 0FFh,035h,068h,090h,000h,010h ; 0000199D push dword ptr [0x10009068]
    DB 0FFh,015h,084h,0A1h,000h,010h ; 000019A3 call dword ptr [0x1000a184]
    DB 0C3h ; 000019A9 ret
    DB 0E8h,092h,00Eh,000h,000h ; 000019AA call 0x2841
    DB 085h,0C0h ; 000019AF test eax, eax
    DB 075h,008h ; 000019B1 jne 0x19bb
    DB 0E8h,0DBh,0FDh,0FFh,0FFh ; 000019B3 call 0x1793
    DB 033h,0C0h ; 000019B8 xor eax, eax
    DB 0C3h ; 000019BA ret
    DB 056h ; 000019BB push esi
    DB 057h ; 000019BC push edi
    DB 068h,03Ch,072h,000h,010h ; 000019BD push 0x1000723c
    DB 0FFh,015h,034h,070h,000h,010h ; 000019C2 call dword ptr [0x10007034]
    DB 08Bh,0F8h ; 000019C8 mov edi, eax
    DB 085h,0FFh ; 000019CA test edi, edi
    DB 074h,06Bh ; 000019CC je 0x1a39
    DB 08Bh,035h,030h,070h,000h,010h ; 000019CE mov esi, dword ptr [0x10007030]
    DB 068h,030h,072h,000h,010h ; 000019D4 push 0x10007230
    DB 057h ; 000019D9 push edi
    DB 0FFh,0D6h ; 000019DA call esi
    DB 068h,024h,072h,000h,010h ; 000019DC push 0x10007224
    DB 057h ; 000019E1 push edi
    DB 0A3h,07Ch,0A1h,000h,010h ; 000019E2 mov dword ptr [0x1000a17c], eax
    DB 0FFh,0D6h ; 000019E7 call esi
    DB 068h,018h,072h,000h,010h ; 000019E9 push 0x10007218
    DB 057h ; 000019EE push edi
    DB 0A3h,080h,0A1h,000h,010h ; 000019EF mov dword ptr [0x1000a180], eax
    DB 0FFh,0D6h ; 000019F4 call esi
    DB 068h,010h,072h,000h,010h ; 000019F6 push 0x10007210
    DB 057h ; 000019FB push edi
    DB 0A3h,084h,0A1h,000h,010h ; 000019FC mov dword ptr [0x1000a184], eax
    DB 0FFh,0D6h ; 00001A01 call esi
    DB 083h,03Dh,080h,0A1h,000h,010h,000h ; 00001A03 cmp dword ptr [0x1000a180], 0
    DB 0A3h,088h,0A1h,000h,010h ; 00001A0A mov dword ptr [0x1000a188], eax
    DB 075h,028h ; 00001A0F jne 0x1a39
    DB 0A1h,054h,070h,000h,010h ; 00001A11 mov eax, dword ptr [0x10007054]
    DB 0A3h,080h,0A1h,000h,010h ; 00001A16 mov dword ptr [0x1000a180], eax
    DB 0A1h,050h,070h,000h,010h ; 00001A1B mov eax, dword ptr [0x10007050]
    DB 0A3h,084h,0A1h,000h,010h ; 00001A20 mov dword ptr [0x1000a184], eax
    DB 0A1h,04Ch,070h,000h,010h ; 00001A25 mov eax, dword ptr [0x1000704c]
    DB 0C7h,005h,07Ch,0A1h,000h,010h,08Ah,017h,000h,010h ; 00001A2A mov dword ptr [0x1000a17c], 0x1000178a
    DB 0A3h,088h,0A1h,000h,010h ; 00001A34 mov dword ptr [0x1000a188], eax
    DB 068h,034h,018h,000h,010h ; 00001A39 push 0x10001834
    DB 0FFh,015h,07Ch,0A1h,000h,010h ; 00001A3E call dword ptr [0x1000a17c]
    DB 083h,0F8h,0FFh ; 00001A44 cmp eax, -1
    DB 0A3h,068h,090h,000h,010h ; 00001A47 mov dword ptr [0x10009068], eax
    DB 074h,041h ; 00001A4C je 0x1a8f
    DB 033h,0FFh ; 00001A4E xor edi, edi
    DB 068h,08Ch,000h,000h,000h ; 00001A50 push 0x8c
    DB 047h ; 00001A55 inc edi
    DB 057h ; 00001A56 push edi
    DB 0E8h,0AEh,000h,000h,000h ; 00001A57 call 0x1b0a
    DB 08Bh,0F0h ; 00001A5C mov esi, eax
    DB 085h,0F6h ; 00001A5E test esi, esi
    DB 059h ; 00001A60 pop ecx
    DB 059h ; 00001A61 pop ecx
    DB 074h,02Bh ; 00001A62 je 0x1a8f
    DB 056h ; 00001A64 push esi
    DB 0FFh,035h,068h,090h,000h,010h ; 00001A65 push dword ptr [0x10009068]
    DB 0FFh,015h,084h,0A1h,000h,010h ; 00001A6B call dword ptr [0x1000a184]
    DB 085h,0C0h ; 00001A71 test eax, eax
    DB 074h,01Ah ; 00001A73 je 0x1a8f
    DB 0C7h,046h,054h,0A0h,090h,000h,010h ; 00001A75 mov dword ptr [esi + 0x54], 0x100090a0
    DB 089h,07Eh,014h ; 00001A7C mov dword ptr [esi + 0x14], edi
    DB 0FFh,015h,018h,070h,000h,010h ; 00001A7F call dword ptr [0x10007018]
    DB 083h,04Eh,004h,0FFh ; 00001A85 or dword ptr [esi + 4], 0xffffffff
    DB 089h,006h ; 00001A89 mov dword ptr [esi], eax
    DB 08Bh,0C7h ; 00001A8B mov eax, edi
    DB 0EBh,007h ; 00001A8D jmp 0x1a96
    DB 0E8h,0FFh,0FCh,0FFh,0FFh ; 00001A8F call 0x1793
    DB 033h,0C0h ; 00001A94 xor eax, eax
    DB 05Fh ; 00001A96 pop edi
    DB 05Eh ; 00001A97 pop esi
    DB 0C3h ; 00001A98 ret
    DB 06Ah,00Ch ; 00001A99 push 0xc
    DB 068h,050h,072h,000h,010h ; 00001A9B push 0x10007250
    DB 0E8h,097h,00Ah,000h,000h ; 00001AA0 call 0x253c
    DB 08Bh,075h,008h ; 00001AA5 mov esi, dword ptr [ebp + 8]
    DB 085h,0F6h ; 00001AA8 test esi, esi
    DB 074h,058h ; 00001AAA je 0x1b04
    DB 083h,03Dh,024h,0A8h,000h,010h,003h ; 00001AAC cmp dword ptr [0x1000a824], 3
    DB 075h,040h ; 00001AB3 jne 0x1af5
    DB 06Ah,004h ; 00001AB5 push 4
    DB 0E8h,0D8h,00Eh,000h,000h ; 00001AB7 call 0x2994
    DB 059h ; 00001ABC pop ecx
    DB 083h,065h,0FCh,000h ; 00001ABD and dword ptr [ebp - 4], 0
    DB 056h ; 00001AC1 push esi
    DB 0E8h,0E6h,016h,000h,000h ; 00001AC2 call 0x31ad
    DB 059h ; 00001AC7 pop ecx
    DB 089h,045h,0E4h ; 00001AC8 mov dword ptr [ebp - 0x1c], eax
    DB 085h,0C0h ; 00001ACB test eax, eax
    DB 074h,009h ; 00001ACD je 0x1ad8
    DB 056h ; 00001ACF push esi
    DB 050h ; 00001AD0 push eax
    DB 0E8h,002h,017h,000h,000h ; 00001AD1 call 0x31d8
    DB 059h ; 00001AD6 pop ecx
    DB 059h ; 00001AD7 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00001AD8 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,00Bh,000h,000h,000h ; 00001ADC call 0x1aec
    DB 083h,07Dh,0E4h,000h ; 00001AE1 cmp dword ptr [ebp - 0x1c], 0
    DB 075h,01Dh ; 00001AE5 jne 0x1b04
    DB 0FFh,075h,008h ; 00001AE7 push dword ptr [ebp + 8]
    DB 0EBh,00Ah ; 00001AEA jmp 0x1af6
    DB 06Ah,004h ; 00001AEC push 4
    DB 0E8h,0ECh,00Dh,000h,000h ; 00001AEE call 0x28df
    DB 059h ; 00001AF3 pop ecx
    DB 0C3h ; 00001AF4 ret
    DB 056h ; 00001AF5 push esi
    DB 06Ah,000h ; 00001AF6 push 0
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00001AF8 push dword ptr [0x1000a820]
    DB 0FFh,015h,058h,070h,000h,010h ; 00001AFE call dword ptr [0x10007058]
    DB 0E8h,06Eh,00Ah,000h,000h ; 00001B04 call 0x2577
    DB 0C3h ; 00001B09 ret
    DB 06Ah,010h ; 00001B0A push 0x10
    DB 068h,060h,072h,000h,010h ; 00001B0C push 0x10007260
    DB 0E8h,026h,00Ah,000h,000h ; 00001B11 call 0x253c
    DB 08Bh,075h,008h ; 00001B16 mov esi, dword ptr [ebp + 8]
    DB 00Fh,0AFh,075h,00Ch ; 00001B19 imul esi, dword ptr [ebp + 0xc]
    DB 089h,075h,0E0h ; 00001B1D mov dword ptr [ebp - 0x20], esi
    DB 085h,0F6h ; 00001B20 test esi, esi
    DB 075h,001h ; 00001B22 jne 0x1b25
    DB 046h ; 00001B24 inc esi
    DB 033h,0FFh ; 00001B25 xor edi, edi
    DB 089h,07Dh,0E4h ; 00001B27 mov dword ptr [ebp - 0x1c], edi
    DB 083h,0FEh,0E0h ; 00001B2A cmp esi, -0x20
    DB 077h,065h ; 00001B2D ja 0x1b94
    DB 083h,03Dh,024h,0A8h,000h,010h,003h ; 00001B2F cmp dword ptr [0x1000a824], 3
    DB 075h,047h ; 00001B36 jne 0x1b7f
    DB 083h,0C6h,00Fh ; 00001B38 add esi, 0xf
    DB 083h,0E6h,0F0h ; 00001B3B and esi, 0xfffffff0
    DB 089h,075h,00Ch ; 00001B3E mov dword ptr [ebp + 0xc], esi
    DB 08Bh,05Dh,0E0h ; 00001B41 mov ebx, dword ptr [ebp - 0x20]
    DB 03Bh,01Dh,0D4h,0A5h,000h,010h ; 00001B44 cmp ebx, dword ptr [0x1000a5d4]
    DB 077h,033h ; 00001B4A ja 0x1b7f
    DB 06Ah,004h ; 00001B4C push 4
    DB 0E8h,041h,00Eh,000h,000h ; 00001B4E call 0x2994
    DB 059h ; 00001B53 pop ecx
    DB 021h,07Dh,0FCh ; 00001B54 and dword ptr [ebp - 4], edi
    DB 053h ; 00001B57 push ebx
    DB 0E8h,02Fh,01Eh,000h,000h ; 00001B58 call 0x398c
    DB 059h ; 00001B5D pop ecx
    DB 089h,045h,0E4h ; 00001B5E mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00001B61 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,04Ah,000h,000h,000h ; 00001B65 call 0x1bb4
    DB 08Bh,07Dh,0E4h ; 00001B6A mov edi, dword ptr [ebp - 0x1c]
    DB 085h,0FFh ; 00001B6D test edi, edi
    DB 074h,012h ; 00001B6F je 0x1b83
    DB 0FFh,075h,0E0h ; 00001B71 push dword ptr [ebp - 0x20]
    DB 06Ah,000h ; 00001B74 push 0
    DB 057h ; 00001B76 push edi
    DB 0E8h,034h,021h,000h,000h ; 00001B77 call 0x3cb0
    DB 083h,0C4h,00Ch ; 00001B7C add esp, 0xc
    DB 085h,0FFh ; 00001B7F test edi, edi
    DB 075h,03Ah ; 00001B81 jne 0x1bbd
    DB 056h ; 00001B83 push esi
    DB 06Ah,008h ; 00001B84 push 8
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00001B86 push dword ptr [0x1000a820]
    DB 0FFh,015h,05Ch,070h,000h,010h ; 00001B8C call dword ptr [0x1000705c]
    DB 08Bh,0F8h ; 00001B92 mov edi, eax
    DB 085h,0FFh ; 00001B94 test edi, edi
    DB 075h,025h ; 00001B96 jne 0x1bbd
    DB 039h,03Dh,004h,0A4h,000h,010h ; 00001B98 cmp dword ptr [0x1000a404], edi
    DB 074h,01Dh ; 00001B9E je 0x1bbd
    DB 056h ; 00001BA0 push esi
    DB 0E8h,0E2h,020h,000h,000h ; 00001BA1 call 0x3c88
    DB 059h ; 00001BA6 pop ecx
    DB 085h,0C0h ; 00001BA7 test eax, eax
    DB 00Fh,085h,076h,0FFh,0FFh,0FFh ; 00001BA9 jne 0x1b25
    DB 0EBh,00Eh ; 00001BAF jmp 0x1bbf
    DB 08Bh,075h,00Ch ; 00001BB1 mov esi, dword ptr [ebp + 0xc]
    DB 06Ah,004h ; 00001BB4 push 4
    DB 0E8h,024h,00Dh,000h,000h ; 00001BB6 call 0x28df
    DB 059h ; 00001BBB pop ecx
    DB 0C3h ; 00001BBC ret
    DB 08Bh,0C7h ; 00001BBD mov eax, edi
    DB 0E8h,0B3h,009h,000h,000h ; 00001BBF call 0x2577
    DB 0C3h ; 00001BC4 ret
    DB 083h,0ECh,048h ; 00001BC5 sub esp, 0x48
    DB 053h ; 00001BC8 push ebx
    DB 0BBh,080h,004h,000h,000h ; 00001BC9 mov ebx, 0x480
    DB 053h ; 00001BCE push ebx
    DB 0E8h,07Eh,022h,000h,000h ; 00001BCF call 0x3e52
    DB 085h,0C0h ; 00001BD4 test eax, eax
    DB 059h ; 00001BD6 pop ecx
    DB 075h,008h ; 00001BD7 jne 0x1be1
    DB 083h,0C8h,0FFh ; 00001BD9 or eax, 0xffffffff
    DB 0E9h,0DDh,001h,000h,000h ; 00001BDC jmp 0x1dbe
    DB 0A3h,040h,0A8h,000h,010h ; 00001BE1 mov dword ptr [0x1000a840], eax
    DB 0C7h,005h,028h,0A8h,000h,010h,020h,000h,000h,000h ; 00001BE6 mov dword ptr [0x1000a828], 0x20
    DB 08Dh,088h,080h,004h,000h,000h ; 00001BF0 lea ecx, [eax + 0x480]
    DB 0EBh,01Eh ; 00001BF6 jmp 0x1c16
    DB 083h,008h,0FFh ; 00001BF8 or dword ptr [eax], 0xffffffff
    DB 083h,060h,008h,000h ; 00001BFB and dword ptr [eax + 8], 0
    DB 0C6h,040h,004h,000h ; 00001BFF mov byte ptr [eax + 4], 0
    DB 0C6h,040h,005h,00Ah ; 00001C03 mov byte ptr [eax + 5], 0xa
    DB 08Bh,00Dh,040h,0A8h,000h,010h ; 00001C07 mov ecx, dword ptr [0x1000a840]
    DB 083h,0C0h,024h ; 00001C0D add eax, 0x24
    DB 081h,0C1h,080h,004h,000h,000h ; 00001C10 add ecx, 0x480
    DB 03Bh,0C1h ; 00001C16 cmp eax, ecx
    DB 072h,0DEh ; 00001C18 jb 0x1bf8
    DB 055h ; 00001C1A push ebp
    DB 056h ; 00001C1B push esi
    DB 057h ; 00001C1C push edi
    DB 08Dh,044h,024h,014h ; 00001C1D lea eax, [esp + 0x14]
    DB 050h ; 00001C21 push eax
    DB 0FFh,015h,06Ch,070h,000h,010h ; 00001C22 call dword ptr [0x1000706c]
    DB 066h,083h,07Ch,024h,046h,000h ; 00001C28 cmp word ptr [esp + 0x46], 0
    DB 00Fh,084h,0E9h,000h,000h,000h ; 00001C2E je 0x1d1d
    DB 08Bh,044h,024h,048h ; 00001C34 mov eax, dword ptr [esp + 0x48]
    DB 085h,0C0h ; 00001C38 test eax, eax
    DB 00Fh,084h,0DDh,000h,000h,000h ; 00001C3A je 0x1d1d
    DB 08Bh,038h ; 00001C40 mov edi, dword ptr [eax]
    DB 08Dh,068h,004h ; 00001C42 lea ebp, [eax + 4]
    DB 08Dh,004h,02Fh ; 00001C45 lea eax, [edi + ebp]
    DB 089h,044h,024h,010h ; 00001C48 mov dword ptr [esp + 0x10], eax
    DB 0B8h,000h,008h,000h,000h ; 00001C4C mov eax, 0x800
    DB 03Bh,0F8h ; 00001C51 cmp edi, eax
    DB 07Ch,002h ; 00001C53 jl 0x1c57
    DB 08Bh,0F8h ; 00001C55 mov edi, eax
    DB 039h,03Dh,028h,0A8h,000h,010h ; 00001C57 cmp dword ptr [0x1000a828], edi
    DB 07Dh,04Eh ; 00001C5D jge 0x1cad
    DB 0BEh,044h,0A8h,000h,010h ; 00001C5F mov esi, 0x1000a844
    DB 053h ; 00001C64 push ebx
    DB 0E8h,0E8h,021h,000h,000h ; 00001C65 call 0x3e52
    DB 085h,0C0h ; 00001C6A test eax, eax
    DB 059h ; 00001C6C pop ecx
    DB 074h,038h ; 00001C6D je 0x1ca7
    DB 083h,005h,028h,0A8h,000h,010h,020h ; 00001C6F add dword ptr [0x1000a828], 0x20
    DB 089h,006h ; 00001C76 mov dword ptr [esi], eax
    DB 08Dh,088h,080h,004h,000h,000h ; 00001C78 lea ecx, [eax + 0x480]
    DB 0EBh,016h ; 00001C7E jmp 0x1c96
    DB 083h,008h,0FFh ; 00001C80 or dword ptr [eax], 0xffffffff
    DB 083h,060h,008h,000h ; 00001C83 and dword ptr [eax + 8], 0
    DB 0C6h,040h,004h,000h ; 00001C87 mov byte ptr [eax + 4], 0
    DB 0C6h,040h,005h,00Ah ; 00001C8B mov byte ptr [eax + 5], 0xa
    DB 08Bh,00Eh ; 00001C8F mov ecx, dword ptr [esi]
    DB 083h,0C0h,024h ; 00001C91 add eax, 0x24
    DB 003h,0CBh ; 00001C94 add ecx, ebx
    DB 03Bh,0C1h ; 00001C96 cmp eax, ecx
    DB 072h,0E6h ; 00001C98 jb 0x1c80
    DB 083h,0C6h,004h ; 00001C9A add esi, 4
    DB 039h,03Dh,028h,0A8h,000h,010h ; 00001C9D cmp dword ptr [0x1000a828], edi
    DB 07Ch,0BFh ; 00001CA3 jl 0x1c64
    DB 0EBh,006h ; 00001CA5 jmp 0x1cad
    DB 08Bh,03Dh,028h,0A8h,000h,010h ; 00001CA7 mov edi, dword ptr [0x1000a828]
    DB 033h,0DBh ; 00001CAD xor ebx, ebx
    DB 085h,0FFh ; 00001CAF test edi, edi
    DB 07Eh,06Ah ; 00001CB1 jle 0x1d1d
    DB 08Bh,044h,024h,010h ; 00001CB3 mov eax, dword ptr [esp + 0x10]
    DB 08Bh,000h ; 00001CB7 mov eax, dword ptr [eax]
    DB 083h,0F8h,0FFh ; 00001CB9 cmp eax, -1
    DB 074h,054h ; 00001CBC je 0x1d12
    DB 08Ah,04Dh,000h ; 00001CBE mov cl, byte ptr [ebp]
    DB 0F6h,0C1h,001h ; 00001CC1 test cl, 1
    DB 074h,04Ch ; 00001CC4 je 0x1d12
    DB 0F6h,0C1h,008h ; 00001CC6 test cl, 8
    DB 075h,00Bh ; 00001CC9 jne 0x1cd6
    DB 050h ; 00001CCB push eax
    DB 0FFh,015h,068h,070h,000h,010h ; 00001CCC call dword ptr [0x10007068]
    DB 085h,0C0h ; 00001CD2 test eax, eax
    DB 074h,03Ch ; 00001CD4 je 0x1d12
    DB 08Bh,0CBh ; 00001CD6 mov ecx, ebx
    DB 08Bh,0C3h ; 00001CD8 mov eax, ebx
    DB 083h,0E0h,01Fh ; 00001CDA and eax, 0x1f
    DB 08Dh,004h,0C0h ; 00001CDD lea eax, [eax + eax*8]
    DB 0C1h,0F9h,005h ; 00001CE0 sar ecx, 5
    DB 08Bh,00Ch,08Dh,040h,0A8h,000h,010h ; 00001CE3 mov ecx, dword ptr [ecx*4 + 0x1000a840]
    DB 08Dh,034h,081h ; 00001CEA lea esi, [ecx + eax*4]
    DB 08Bh,044h,024h,010h ; 00001CED mov eax, dword ptr [esp + 0x10]
    DB 08Bh,000h ; 00001CF1 mov eax, dword ptr [eax]
    DB 089h,006h ; 00001CF3 mov dword ptr [esi], eax
    DB 08Ah,045h,000h ; 00001CF5 mov al, byte ptr [ebp]
    DB 088h,046h,004h ; 00001CF8 mov byte ptr [esi + 4], al
    DB 08Dh,046h,00Ch ; 00001CFB lea eax, [esi + 0xc]
    DB 068h,0A0h,00Fh,000h,000h ; 00001CFE push 0xfa0
    DB 050h ; 00001D03 push eax
    DB 0E8h,017h,020h,000h,000h ; 00001D04 call 0x3d20
    DB 085h,0C0h ; 00001D09 test eax, eax
    DB 059h ; 00001D0B pop ecx
    DB 059h ; 00001D0C pop ecx
    DB 074h,02Eh ; 00001D0D je 0x1d3d
    DB 0FFh,046h,008h ; 00001D0F inc dword ptr [esi + 8]
    DB 083h,044h,024h,010h,004h ; 00001D12 add dword ptr [esp + 0x10], 4
    DB 043h ; 00001D17 inc ebx
    DB 045h ; 00001D18 inc ebp
    DB 03Bh,0DFh ; 00001D19 cmp ebx, edi
    DB 07Ch,096h ; 00001D1B jl 0x1cb3
    DB 033h,0DBh ; 00001D1D xor ebx, ebx
    DB 08Bh,00Dh,040h,0A8h,000h,010h ; 00001D1F mov ecx, dword ptr [0x1000a840]
    DB 08Dh,004h,0DBh ; 00001D25 lea eax, [ebx + ebx*8]
    DB 08Dh,034h,081h ; 00001D28 lea esi, [ecx + eax*4]
    DB 083h,03Eh,0FFh ; 00001D2B cmp dword ptr [esi], -1
    DB 075h,06Fh ; 00001D2E jne 0x1d9f
    DB 085h,0DBh ; 00001D30 test ebx, ebx
    DB 0C6h,046h,004h,081h ; 00001D32 mov byte ptr [esi + 4], 0x81
    DB 075h,00Ah ; 00001D36 jne 0x1d42
    DB 06Ah,0F6h ; 00001D38 push -0xa
    DB 058h ; 00001D3A pop eax
    DB 0EBh,00Fh ; 00001D3B jmp 0x1d4c
    DB 083h,0C8h,0FFh ; 00001D3D or eax, 0xffffffff
    DB 0EBh,079h ; 00001D40 jmp 0x1dbb
    DB 08Bh,0C3h ; 00001D42 mov eax, ebx
    DB 048h ; 00001D44 dec eax
    DB 0F7h,0D8h ; 00001D45 neg eax
    DB 01Bh,0C0h ; 00001D47 sbb eax, eax
    DB 083h,0C0h,0F5h ; 00001D49 add eax, -0xb
    DB 050h ; 00001D4C push eax
    DB 0FFh,015h,064h,070h,000h,010h ; 00001D4D call dword ptr [0x10007064]
    DB 08Bh,0F8h ; 00001D53 mov edi, eax
    DB 083h,0FFh,0FFh ; 00001D55 cmp edi, -1
    DB 074h,03Fh ; 00001D58 je 0x1d99
    DB 057h ; 00001D5A push edi
    DB 0FFh,015h,068h,070h,000h,010h ; 00001D5B call dword ptr [0x10007068]
    DB 085h,0C0h ; 00001D61 test eax, eax
    DB 074h,034h ; 00001D63 je 0x1d99
    DB 025h,0FFh,000h,000h,000h ; 00001D65 and eax, 0xff
    DB 083h,0F8h,002h ; 00001D6A cmp eax, 2
    DB 089h,03Eh ; 00001D6D mov dword ptr [esi], edi
    DB 075h,006h ; 00001D6F jne 0x1d77
    DB 080h,04Eh,004h,040h ; 00001D71 or byte ptr [esi + 4], 0x40
    DB 0EBh,009h ; 00001D75 jmp 0x1d80
    DB 083h,0F8h,003h ; 00001D77 cmp eax, 3
    DB 075h,004h ; 00001D7A jne 0x1d80
    DB 080h,04Eh,004h,008h ; 00001D7C or byte ptr [esi + 4], 8
    DB 08Dh,046h,00Ch ; 00001D80 lea eax, [esi + 0xc]
    DB 068h,0A0h,00Fh,000h,000h ; 00001D83 push 0xfa0
    DB 050h ; 00001D88 push eax
    DB 0E8h,092h,01Fh,000h,000h ; 00001D89 call 0x3d20
    DB 085h,0C0h ; 00001D8E test eax, eax
    DB 059h ; 00001D90 pop ecx
    DB 059h ; 00001D91 pop ecx
    DB 074h,0A9h ; 00001D92 je 0x1d3d
    DB 0FFh,046h,008h ; 00001D94 inc dword ptr [esi + 8]
    DB 0EBh,00Ah ; 00001D97 jmp 0x1da3
    DB 080h,04Eh,004h,040h ; 00001D99 or byte ptr [esi + 4], 0x40
    DB 0EBh,004h ; 00001D9D jmp 0x1da3
    DB 080h,04Eh,004h,080h ; 00001D9F or byte ptr [esi + 4], 0x80
    DB 043h ; 00001DA3 inc ebx
    DB 083h,0FBh,003h ; 00001DA4 cmp ebx, 3
    DB 00Fh,08Ch,072h,0FFh,0FFh,0FFh ; 00001DA7 jl 0x1d1f
    DB 0FFh,035h,028h,0A8h,000h,010h ; 00001DAD push dword ptr [0x1000a828]
    DB 0FFh,015h,060h,070h,000h,010h ; 00001DB3 call dword ptr [0x10007060]
    DB 033h,0C0h ; 00001DB9 xor eax, eax
    DB 05Fh ; 00001DBB pop edi
    DB 05Eh ; 00001DBC pop esi
    DB 05Dh ; 00001DBD pop ebp
    DB 05Bh ; 00001DBE pop ebx
    DB 083h,0C4h,048h ; 00001DBF add esp, 0x48
    DB 0C3h ; 00001DC2 ret
    DB 056h ; 00001DC3 push esi
    DB 057h ; 00001DC4 push edi
    DB 0BEh,040h,0A8h,000h,010h ; 00001DC5 mov esi, 0x1000a840
    DB 08Bh,03Eh ; 00001DCA mov edi, dword ptr [esi]
    DB 085h,0FFh ; 00001DCC test edi, edi
    DB 074h,031h ; 00001DCE je 0x1e01
    DB 08Dh,087h,080h,004h,000h,000h ; 00001DD0 lea eax, [edi + 0x480]
    DB 0EBh,01Ah ; 00001DD6 jmp 0x1df2
    DB 083h,07Fh,008h,000h ; 00001DD8 cmp dword ptr [edi + 8], 0
    DB 074h,00Ah ; 00001DDC je 0x1de8
    DB 08Dh,047h,00Ch ; 00001DDE lea eax, [edi + 0xc]
    DB 050h ; 00001DE1 push eax
    DB 0FFh,015h,070h,070h,000h,010h ; 00001DE2 call dword ptr [0x10007070]
    DB 08Bh,006h ; 00001DE8 mov eax, dword ptr [esi]
    DB 083h,0C7h,024h ; 00001DEA add edi, 0x24
    DB 005h,080h,004h,000h,000h ; 00001DED add eax, 0x480
    DB 03Bh,0F8h ; 00001DF2 cmp edi, eax
    DB 072h,0E2h ; 00001DF4 jb 0x1dd8
    DB 0FFh,036h ; 00001DF6 push dword ptr [esi]
    DB 0E8h,09Ch,0FCh,0FFh,0FFh ; 00001DF8 call 0x1a99
    DB 083h,026h,000h ; 00001DFD and dword ptr [esi], 0
    DB 059h ; 00001E00 pop ecx
    DB 083h,0C6h,004h ; 00001E01 add esi, 4
    DB 081h,0FEh,040h,0A9h,000h,010h ; 00001E04 cmp esi, 0x1000a940
    DB 07Ch,0BEh ; 00001E0A jl 0x1dca
    DB 05Fh ; 00001E0C pop edi
    DB 05Eh ; 00001E0D pop esi
    DB 0C3h ; 00001E0E ret
    DB 053h ; 00001E0F push ebx
    DB 033h,0DBh ; 00001E10 xor ebx, ebx
    DB 039h,01Dh,04Ch,0A9h,000h,010h ; 00001E12 cmp dword ptr [0x1000a94c], ebx
    DB 056h ; 00001E18 push esi
    DB 057h ; 00001E19 push edi
    DB 075h,005h ; 00001E1A jne 0x1e21
    DB 0E8h,026h,013h,000h,000h ; 00001E1C call 0x3147
    DB 08Bh,035h,024h,0A1h,000h,010h ; 00001E21 mov esi, dword ptr [0x1000a124]
    DB 033h,0FFh ; 00001E27 xor edi, edi
    DB 03Bh,0F3h ; 00001E29 cmp esi, ebx
    DB 075h,012h ; 00001E2B jne 0x1e3f
    DB 0EBh,030h ; 00001E2D jmp 0x1e5f
    DB 03Ch,03Dh ; 00001E2F cmp al, 0x3d
    DB 074h,001h ; 00001E31 je 0x1e34
    DB 047h ; 00001E33 inc edi
    DB 056h ; 00001E34 push esi
    DB 0E8h,036h,021h,000h,000h ; 00001E35 call 0x3f70
    DB 059h ; 00001E3A pop ecx
    DB 08Dh,074h,006h,001h ; 00001E3B lea esi, [esi + eax + 1]
    DB 08Ah,006h ; 00001E3F mov al, byte ptr [esi]
    DB 03Ah,0C3h ; 00001E41 cmp al, bl
    DB 075h,0EAh ; 00001E43 jne 0x1e2f
    DB 08Dh,004h,0BDh,004h,000h,000h,000h ; 00001E45 lea eax, [edi*4 + 4]
    DB 050h ; 00001E4C push eax
    DB 0E8h,000h,020h,000h,000h ; 00001E4D call 0x3e52
    DB 08Bh,0F8h ; 00001E52 mov edi, eax
    DB 03Bh,0FBh ; 00001E54 cmp edi, ebx
    DB 059h ; 00001E56 pop ecx
    DB 089h,03Dh,058h,0A1h,000h,010h ; 00001E57 mov dword ptr [0x1000a158], edi
    DB 075h,005h ; 00001E5D jne 0x1e64
    DB 083h,0C8h,0FFh ; 00001E5F or eax, 0xffffffff
    DB 0EBh,058h ; 00001E62 jmp 0x1ebc
    DB 08Bh,035h,024h,0A1h,000h,010h ; 00001E64 mov esi, dword ptr [0x1000a124]
    DB 055h ; 00001E6A push ebp
    DB 0EBh,02Ah ; 00001E6B jmp 0x1e97
    DB 056h ; 00001E6D push esi
    DB 0E8h,0FDh,020h,000h,000h ; 00001E6E call 0x3f70
    DB 08Bh,0E8h ; 00001E73 mov ebp, eax
    DB 045h ; 00001E75 inc ebp
    DB 080h,03Eh,03Dh ; 00001E76 cmp byte ptr [esi], 0x3d
    DB 059h ; 00001E79 pop ecx
    DB 074h,019h ; 00001E7A je 0x1e95
    DB 055h ; 00001E7C push ebp
    DB 0E8h,0D0h,01Fh,000h,000h ; 00001E7D call 0x3e52
    DB 03Bh,0C3h ; 00001E82 cmp eax, ebx
    DB 059h ; 00001E84 pop ecx
    DB 089h,007h ; 00001E85 mov dword ptr [edi], eax
    DB 074h,037h ; 00001E87 je 0x1ec0
    DB 056h ; 00001E89 push esi
    DB 050h ; 00001E8A push eax
    DB 0E8h,0E0h,01Fh,000h,000h ; 00001E8B call 0x3e70
    DB 059h ; 00001E90 pop ecx
    DB 059h ; 00001E91 pop ecx
    DB 083h,0C7h,004h ; 00001E92 add edi, 4
    DB 003h,0F5h ; 00001E95 add esi, ebp
    DB 038h,01Eh ; 00001E97 cmp byte ptr [esi], bl
    DB 075h,0D2h ; 00001E99 jne 0x1e6d
    DB 0FFh,035h,024h,0A1h,000h,010h ; 00001E9B push dword ptr [0x1000a124]
    DB 0E8h,0F3h,0FBh,0FFh,0FFh ; 00001EA1 call 0x1a99
    DB 089h,01Dh,024h,0A1h,000h,010h ; 00001EA6 mov dword ptr [0x1000a124], ebx
    DB 089h,01Fh ; 00001EAC mov dword ptr [edi], ebx
    DB 0C7h,005h,040h,0A9h,000h,010h,001h,000h,000h,000h ; 00001EAE mov dword ptr [0x1000a940], 1
    DB 033h,0C0h ; 00001EB8 xor eax, eax
    DB 059h ; 00001EBA pop ecx
    DB 05Dh ; 00001EBB pop ebp
    DB 05Fh ; 00001EBC pop edi
    DB 05Eh ; 00001EBD pop esi
    DB 05Bh ; 00001EBE pop ebx
    DB 0C3h ; 00001EBF ret
    DB 0FFh,035h,058h,0A1h,000h,010h ; 00001EC0 push dword ptr [0x1000a158]
    DB 0E8h,0CEh,0FBh,0FFh,0FFh ; 00001EC6 call 0x1a99
    DB 089h,01Dh,058h,0A1h,000h,010h ; 00001ECB mov dword ptr [0x1000a158], ebx
    DB 083h,0C8h,0FFh ; 00001ED1 or eax, 0xffffffff
    DB 0EBh,0E4h ; 00001ED4 jmp 0x1eba
    DB 055h ; 00001ED6 push ebp
    DB 08Bh,0ECh ; 00001ED7 mov ebp, esp
    DB 051h ; 00001ED9 push ecx
    DB 053h ; 00001EDA push ebx
    DB 08Bh,05Dh,00Ch ; 00001EDB mov ebx, dword ptr [ebp + 0xc]
    DB 033h,0D2h ; 00001EDE xor edx, edx
    DB 039h,055h,008h ; 00001EE0 cmp dword ptr [ebp + 8], edx
    DB 057h ; 00001EE3 push edi
    DB 089h,016h ; 00001EE4 mov dword ptr [esi], edx
    DB 08Bh,0F9h ; 00001EE6 mov edi, ecx
    DB 0C7h,003h,001h,000h,000h,000h ; 00001EE8 mov dword ptr [ebx], 1
    DB 074h,009h ; 00001EEE je 0x1ef9
    DB 08Bh,04Dh,008h ; 00001EF0 mov ecx, dword ptr [ebp + 8]
    DB 083h,045h,008h,004h ; 00001EF3 add dword ptr [ebp + 8], 4
    DB 089h,039h ; 00001EF7 mov dword ptr [ecx], edi
    DB 080h,038h,022h ; 00001EF9 cmp byte ptr [eax], 0x22
    DB 075h,00Eh ; 00001EFC jne 0x1f0c
    DB 033h,0C9h ; 00001EFE xor ecx, ecx
    DB 085h,0D2h ; 00001F00 test edx, edx
    DB 00Fh,094h,0C1h ; 00001F02 sete cl
    DB 040h ; 00001F05 inc eax
    DB 08Bh,0D1h ; 00001F06 mov edx, ecx
    DB 0B1h,022h ; 00001F08 mov cl, 0x22
    DB 0EBh,02Dh ; 00001F0A jmp 0x1f39
    DB 0FFh,006h ; 00001F0C inc dword ptr [esi]
    DB 085h,0FFh ; 00001F0E test edi, edi
    DB 074h,005h ; 00001F10 je 0x1f17
    DB 08Ah,008h ; 00001F12 mov cl, byte ptr [eax]
    DB 088h,00Fh ; 00001F14 mov byte ptr [edi], cl
    DB 047h ; 00001F16 inc edi
    DB 08Ah,008h ; 00001F17 mov cl, byte ptr [eax]
    DB 00Fh,0B6h,0D9h ; 00001F19 movzx ebx, cl
    DB 040h ; 00001F1C inc eax
    DB 0F6h,083h,001h,0A6h,000h,010h,004h ; 00001F1D test byte ptr [ebx + 0x1000a601], 4
    DB 074h,00Ch ; 00001F24 je 0x1f32
    DB 0FFh,006h ; 00001F26 inc dword ptr [esi]
    DB 085h,0FFh ; 00001F28 test edi, edi
    DB 074h,005h ; 00001F2A je 0x1f31
    DB 08Ah,018h ; 00001F2C mov bl, byte ptr [eax]
    DB 088h,01Fh ; 00001F2E mov byte ptr [edi], bl
    DB 047h ; 00001F30 inc edi
    DB 040h ; 00001F31 inc eax
    DB 084h,0C9h ; 00001F32 test cl, cl
    DB 08Bh,05Dh,00Ch ; 00001F34 mov ebx, dword ptr [ebp + 0xc]
    DB 074h,032h ; 00001F37 je 0x1f6b
    DB 085h,0D2h ; 00001F39 test edx, edx
    DB 075h,0BCh ; 00001F3B jne 0x1ef9
    DB 080h,0F9h,020h ; 00001F3D cmp cl, 0x20
    DB 074h,005h ; 00001F40 je 0x1f47
    DB 080h,0F9h,009h ; 00001F42 cmp cl, 9
    DB 075h,0B2h ; 00001F45 jne 0x1ef9
    DB 085h,0FFh ; 00001F47 test edi, edi
    DB 074h,004h ; 00001F49 je 0x1f4f
    DB 0C6h,047h,0FFh,000h ; 00001F4B mov byte ptr [edi - 1], 0
    DB 083h,065h,0FCh,000h ; 00001F4F and dword ptr [ebp - 4], 0
    DB 080h,038h,000h ; 00001F53 cmp byte ptr [eax], 0
    DB 00Fh,084h,0D6h,000h,000h,000h ; 00001F56 je 0x2032
    DB 08Ah,008h ; 00001F5C mov cl, byte ptr [eax]
    DB 080h,0F9h,020h ; 00001F5E cmp cl, 0x20
    DB 074h,005h ; 00001F61 je 0x1f68
    DB 080h,0F9h,009h ; 00001F63 cmp cl, 9
    DB 075h,006h ; 00001F66 jne 0x1f6e
    DB 040h ; 00001F68 inc eax
    DB 0EBh,0F1h ; 00001F69 jmp 0x1f5c
    DB 048h ; 00001F6B dec eax
    DB 0EBh,0E1h ; 00001F6C jmp 0x1f4f
    DB 080h,038h,000h ; 00001F6E cmp byte ptr [eax], 0
    DB 00Fh,084h,0BBh,000h,000h,000h ; 00001F71 je 0x2032
    DB 083h,07Dh,008h,000h ; 00001F77 cmp dword ptr [ebp + 8], 0
    DB 074h,009h ; 00001F7B je 0x1f86
    DB 08Bh,04Dh,008h ; 00001F7D mov ecx, dword ptr [ebp + 8]
    DB 083h,045h,008h,004h ; 00001F80 add dword ptr [ebp + 8], 4
    DB 089h,039h ; 00001F84 mov dword ptr [ecx], edi
    DB 0FFh,003h ; 00001F86 inc dword ptr [ebx]
    DB 033h,0DBh ; 00001F88 xor ebx, ebx
    DB 043h ; 00001F8A inc ebx
    DB 033h,0D2h ; 00001F8B xor edx, edx
    DB 0EBh,002h ; 00001F8D jmp 0x1f91
    DB 040h ; 00001F8F inc eax
    DB 042h ; 00001F90 inc edx
    DB 080h,038h,05Ch ; 00001F91 cmp byte ptr [eax], 0x5c
    DB 074h,0F9h ; 00001F94 je 0x1f8f
    DB 080h,038h,022h ; 00001F96 cmp byte ptr [eax], 0x22
    DB 075h,026h ; 00001F99 jne 0x1fc1
    DB 0F6h,0C2h,001h ; 00001F9B test dl, 1
    DB 075h,01Fh ; 00001F9E jne 0x1fbf
    DB 083h,07Dh,0FCh,000h ; 00001FA0 cmp dword ptr [ebp - 4], 0
    DB 074h,00Ch ; 00001FA4 je 0x1fb2
    DB 08Dh,048h,001h ; 00001FA6 lea ecx, [eax + 1]
    DB 080h,039h,022h ; 00001FA9 cmp byte ptr [ecx], 0x22
    DB 075h,004h ; 00001FAC jne 0x1fb2
    DB 08Bh,0C1h ; 00001FAE mov eax, ecx
    DB 0EBh,002h ; 00001FB0 jmp 0x1fb4
    DB 033h,0DBh ; 00001FB2 xor ebx, ebx
    DB 033h,0C9h ; 00001FB4 xor ecx, ecx
    DB 039h,04Dh,0FCh ; 00001FB6 cmp dword ptr [ebp - 4], ecx
    DB 00Fh,094h,0C1h ; 00001FB9 sete cl
    DB 089h,04Dh,0FCh ; 00001FBC mov dword ptr [ebp - 4], ecx
    DB 0D1h,0EAh ; 00001FBF shr edx, 1
    DB 085h,0D2h ; 00001FC1 test edx, edx
    DB 074h,00Dh ; 00001FC3 je 0x1fd2
    DB 085h,0FFh ; 00001FC5 test edi, edi
    DB 074h,004h ; 00001FC7 je 0x1fcd
    DB 0C6h,007h,05Ch ; 00001FC9 mov byte ptr [edi], 0x5c
    DB 047h ; 00001FCC inc edi
    DB 0FFh,006h ; 00001FCD inc dword ptr [esi]
    DB 04Ah ; 00001FCF dec edx
    DB 075h,0F3h ; 00001FD0 jne 0x1fc5
    DB 08Ah,008h ; 00001FD2 mov cl, byte ptr [eax]
    DB 084h,0C9h ; 00001FD4 test cl, cl
    DB 074h,048h ; 00001FD6 je 0x2020
    DB 083h,07Dh,0FCh,000h ; 00001FD8 cmp dword ptr [ebp - 4], 0
    DB 075h,00Ah ; 00001FDC jne 0x1fe8
    DB 080h,0F9h,020h ; 00001FDE cmp cl, 0x20
    DB 074h,03Dh ; 00001FE1 je 0x2020
    DB 080h,0F9h,009h ; 00001FE3 cmp cl, 9
    DB 074h,038h ; 00001FE6 je 0x2020
    DB 085h,0DBh ; 00001FE8 test ebx, ebx
    DB 074h,02Eh ; 00001FEA je 0x201a
    DB 085h,0FFh ; 00001FEC test edi, edi
    DB 074h,019h ; 00001FEE je 0x2009
    DB 00Fh,0B6h,0D1h ; 00001FF0 movzx edx, cl
    DB 0F6h,082h,001h,0A6h,000h,010h,004h ; 00001FF3 test byte ptr [edx + 0x1000a601], 4
    DB 074h,006h ; 00001FFA je 0x2002
    DB 088h,00Fh ; 00001FFC mov byte ptr [edi], cl
    DB 047h ; 00001FFE inc edi
    DB 040h ; 00001FFF inc eax
    DB 0FFh,006h ; 00002000 inc dword ptr [esi]
    DB 08Ah,008h ; 00002002 mov cl, byte ptr [eax]
    DB 088h,00Fh ; 00002004 mov byte ptr [edi], cl
    DB 047h ; 00002006 inc edi
    DB 0EBh,00Fh ; 00002007 jmp 0x2018
    DB 00Fh,0B6h,0C9h ; 00002009 movzx ecx, cl
    DB 0F6h,081h,001h,0A6h,000h,010h,004h ; 0000200C test byte ptr [ecx + 0x1000a601], 4
    DB 074h,003h ; 00002013 je 0x2018
    DB 040h ; 00002015 inc eax
    DB 0FFh,006h ; 00002016 inc dword ptr [esi]
    DB 0FFh,006h ; 00002018 inc dword ptr [esi]
    DB 040h ; 0000201A inc eax
    DB 0E9h,068h,0FFh,0FFh,0FFh ; 0000201B jmp 0x1f88
    DB 085h,0FFh ; 00002020 test edi, edi
    DB 074h,004h ; 00002022 je 0x2028
    DB 0C6h,007h,000h ; 00002024 mov byte ptr [edi], 0
    DB 047h ; 00002027 inc edi
    DB 0FFh,006h ; 00002028 inc dword ptr [esi]
    DB 08Bh,05Dh,00Ch ; 0000202A mov ebx, dword ptr [ebp + 0xc]
    DB 0E9h,021h,0FFh,0FFh,0FFh ; 0000202D jmp 0x1f53
    DB 08Bh,045h,008h ; 00002032 mov eax, dword ptr [ebp + 8]
    DB 085h,0C0h ; 00002035 test eax, eax
    DB 074h,003h ; 00002037 je 0x203c
    DB 083h,020h,000h ; 00002039 and dword ptr [eax], 0
    DB 0FFh,003h ; 0000203C inc dword ptr [ebx]
    DB 05Fh ; 0000203E pop edi
    DB 05Bh ; 0000203F pop ebx
    DB 0C9h ; 00002040 leave
    DB 0C3h ; 00002041 ret
    DB 055h ; 00002042 push ebp
    DB 08Bh,0ECh ; 00002043 mov ebp, esp
    DB 051h ; 00002045 push ecx
    DB 051h ; 00002046 push ecx
    DB 053h ; 00002047 push ebx
    DB 056h ; 00002048 push esi
    DB 057h ; 00002049 push edi
    DB 033h,0FFh ; 0000204A xor edi, edi
    DB 039h,03Dh,04Ch,0A9h,000h,010h ; 0000204C cmp dword ptr [0x1000a94c], edi
    DB 075h,005h ; 00002052 jne 0x2059
    DB 0E8h,0EEh,010h,000h,000h ; 00002054 call 0x3147
    DB 068h,004h,001h,000h,000h ; 00002059 push 0x104
    DB 0BEh,090h,0A1h,000h,010h ; 0000205E mov esi, 0x1000a190
    DB 056h ; 00002063 push esi
    DB 057h ; 00002064 push edi
    DB 0C6h,005h,094h,0A2h,000h,010h,000h ; 00002065 mov byte ptr [0x1000a294], 0
    DB 0FFh,015h,004h,070h,000h,010h ; 0000206C call dword ptr [0x10007004]
    DB 0A1h,054h,0A9h,000h,010h ; 00002072 mov eax, dword ptr [0x1000a954]
    DB 03Bh,0C7h ; 00002077 cmp eax, edi
    DB 089h,035h,068h,0A1h,000h,010h ; 00002079 mov dword ptr [0x1000a168], esi
    DB 074h,007h ; 0000207F je 0x2088
    DB 080h,038h,000h ; 00002081 cmp byte ptr [eax], 0
    DB 08Bh,0D8h ; 00002084 mov ebx, eax
    DB 075h,002h ; 00002086 jne 0x208a
    DB 08Bh,0DEh ; 00002088 mov ebx, esi
    DB 08Dh,045h,0FCh ; 0000208A lea eax, [ebp - 4]
    DB 050h ; 0000208D push eax
    DB 057h ; 0000208E push edi
    DB 08Dh,075h,0F8h ; 0000208F lea esi, [ebp - 8]
    DB 033h,0C9h ; 00002092 xor ecx, ecx
    DB 08Bh,0C3h ; 00002094 mov eax, ebx
    DB 0E8h,03Bh,0FEh,0FFh,0FFh ; 00002096 call 0x1ed6
    DB 08Bh,075h,0FCh ; 0000209B mov esi, dword ptr [ebp - 4]
    DB 08Bh,045h,0F8h ; 0000209E mov eax, dword ptr [ebp - 8]
    DB 0C1h,0E6h,002h ; 000020A1 shl esi, 2
    DB 003h,0C6h ; 000020A4 add eax, esi
    DB 050h ; 000020A6 push eax
    DB 0E8h,0A6h,01Dh,000h,000h ; 000020A7 call 0x3e52
    DB 08Bh,0F8h ; 000020AC mov edi, eax
    DB 083h,0C4h,00Ch ; 000020AE add esp, 0xc
    DB 085h,0FFh ; 000020B1 test edi, edi
    DB 075h,005h ; 000020B3 jne 0x20ba
    DB 083h,0C8h,0FFh ; 000020B5 or eax, 0xffffffff
    DB 0EBh,025h ; 000020B8 jmp 0x20df
    DB 08Dh,045h,0FCh ; 000020BA lea eax, [ebp - 4]
    DB 050h ; 000020BD push eax
    DB 08Dh,00Ch,03Eh ; 000020BE lea ecx, [esi + edi]
    DB 057h ; 000020C1 push edi
    DB 08Dh,075h,0F8h ; 000020C2 lea esi, [ebp - 8]
    DB 08Bh,0C3h ; 000020C5 mov eax, ebx
    DB 0E8h,00Ah,0FEh,0FFh,0FFh ; 000020C7 call 0x1ed6
    DB 08Bh,045h,0FCh ; 000020CC mov eax, dword ptr [ebp - 4]
    DB 048h ; 000020CF dec eax
    DB 059h ; 000020D0 pop ecx
    DB 0A3h,04Ch,0A1h,000h,010h ; 000020D1 mov dword ptr [0x1000a14c], eax
    DB 059h ; 000020D6 pop ecx
    DB 089h,03Dh,050h,0A1h,000h,010h ; 000020D7 mov dword ptr [0x1000a150], edi
    DB 033h,0C0h ; 000020DD xor eax, eax
    DB 05Fh ; 000020DF pop edi
    DB 05Eh ; 000020E0 pop esi
    DB 05Bh ; 000020E1 pop ebx
    DB 0C9h ; 000020E2 leave
    DB 0C3h ; 000020E3 ret
    DB 051h ; 000020E4 push ecx
    DB 051h ; 000020E5 push ecx
    DB 0A1h,098h,0A2h,000h,010h ; 000020E6 mov eax, dword ptr [0x1000a298]
    DB 053h ; 000020EB push ebx
    DB 055h ; 000020EC push ebp
    DB 056h ; 000020ED push esi
    DB 057h ; 000020EE push edi
    DB 08Bh,03Dh,084h,070h,000h,010h ; 000020EF mov edi, dword ptr [0x10007084]
    DB 033h,0DBh ; 000020F5 xor ebx, ebx
    DB 033h,0F6h ; 000020F7 xor esi, esi
    DB 03Bh,0C3h ; 000020F9 cmp eax, ebx
    DB 06Ah,002h ; 000020FB push 2
    DB 05Dh ; 000020FD pop ebp
    DB 075h,02Dh ; 000020FE jne 0x212d
    DB 0FFh,0D7h ; 00002100 call edi
    DB 08Bh,0F0h ; 00002102 mov esi, eax
    DB 03Bh,0F3h ; 00002104 cmp esi, ebx
    DB 074h,00Ch ; 00002106 je 0x2114
    DB 0C7h,005h,098h,0A2h,000h,010h,001h,000h,000h,000h ; 00002108 mov dword ptr [0x1000a298], 1
    DB 0EBh,01Eh ; 00002112 jmp 0x2132
    DB 0FFh,015h,048h,070h,000h,010h ; 00002114 call dword ptr [0x10007048]
    DB 083h,0F8h,078h ; 0000211A cmp eax, 0x78
    DB 075h,009h ; 0000211D jne 0x2128
    DB 08Bh,0C5h ; 0000211F mov eax, ebp
    DB 0A3h,098h,0A2h,000h,010h ; 00002121 mov dword ptr [0x1000a298], eax
    DB 0EBh,005h ; 00002126 jmp 0x212d
    DB 0A1h,098h,0A2h,000h,010h ; 00002128 mov eax, dword ptr [0x1000a298]
    DB 083h,0F8h,001h ; 0000212D cmp eax, 1
    DB 075h,07Dh ; 00002130 jne 0x21af
    DB 03Bh,0F3h ; 00002132 cmp esi, ebx
    DB 075h,008h ; 00002134 jne 0x213e
    DB 0FFh,0D7h ; 00002136 call edi
    DB 08Bh,0F0h ; 00002138 mov esi, eax
    DB 03Bh,0F3h ; 0000213A cmp esi, ebx
    DB 074h,079h ; 0000213C je 0x21b7
    DB 066h,039h,01Eh ; 0000213E cmp word ptr [esi], bx
    DB 08Bh,0C6h ; 00002141 mov eax, esi
    DB 074h,00Eh ; 00002143 je 0x2153
    DB 003h,0C5h ; 00002145 add eax, ebp
    DB 066h,039h,018h ; 00002147 cmp word ptr [eax], bx
    DB 075h,0F9h ; 0000214A jne 0x2145
    DB 003h,0C5h ; 0000214C add eax, ebp
    DB 066h,039h,018h ; 0000214E cmp word ptr [eax], bx
    DB 075h,0F2h ; 00002151 jne 0x2145
    DB 08Bh,03Dh,080h,070h,000h,010h ; 00002153 mov edi, dword ptr [0x10007080]
    DB 053h ; 00002159 push ebx
    DB 053h ; 0000215A push ebx
    DB 053h ; 0000215B push ebx
    DB 02Bh,0C6h ; 0000215C sub eax, esi
    DB 053h ; 0000215E push ebx
    DB 0D1h,0F8h ; 0000215F sar eax, 1
    DB 040h ; 00002161 inc eax
    DB 050h ; 00002162 push eax
    DB 056h ; 00002163 push esi
    DB 053h ; 00002164 push ebx
    DB 053h ; 00002165 push ebx
    DB 089h,044h,024h,034h ; 00002166 mov dword ptr [esp + 0x34], eax
    DB 0FFh,0D7h ; 0000216A call edi
    DB 08Bh,0E8h ; 0000216C mov ebp, eax
    DB 03Bh,0EBh ; 0000216E cmp ebp, ebx
    DB 074h,032h ; 00002170 je 0x21a4
    DB 055h ; 00002172 push ebp
    DB 0E8h,0DAh,01Ch,000h,000h ; 00002173 call 0x3e52
    DB 03Bh,0C3h ; 00002178 cmp eax, ebx
    DB 059h ; 0000217A pop ecx
    DB 089h,044h,024h,010h ; 0000217B mov dword ptr [esp + 0x10], eax
    DB 074h,023h ; 0000217F je 0x21a4
    DB 053h ; 00002181 push ebx
    DB 053h ; 00002182 push ebx
    DB 055h ; 00002183 push ebp
    DB 050h ; 00002184 push eax
    DB 0FFh,074h,024h,024h ; 00002185 push dword ptr [esp + 0x24]
    DB 056h ; 00002189 push esi
    DB 053h ; 0000218A push ebx
    DB 053h ; 0000218B push ebx
    DB 0FFh,0D7h ; 0000218C call edi
    DB 085h,0C0h ; 0000218E test eax, eax
    DB 075h,00Eh ; 00002190 jne 0x21a0
    DB 0FFh,074h,024h,010h ; 00002192 push dword ptr [esp + 0x10]
    DB 0E8h,0FEh,0F8h,0FFh,0FFh ; 00002196 call 0x1a99
    DB 059h ; 0000219B pop ecx
    DB 089h,05Ch,024h,010h ; 0000219C mov dword ptr [esp + 0x10], ebx
    DB 08Bh,05Ch,024h,010h ; 000021A0 mov ebx, dword ptr [esp + 0x10]
    DB 056h ; 000021A4 push esi
    DB 0FFh,015h,07Ch,070h,000h,010h ; 000021A5 call dword ptr [0x1000707c]
    DB 08Bh,0C3h ; 000021AB mov eax, ebx
    DB 0EBh,050h ; 000021AD jmp 0x21ff
    DB 03Bh,0C5h ; 000021AF cmp eax, ebp
    DB 074h,008h ; 000021B1 je 0x21bb
    DB 03Bh,0C3h ; 000021B3 cmp eax, ebx
    DB 074h,004h ; 000021B5 je 0x21bb
    DB 033h,0C0h ; 000021B7 xor eax, eax
    DB 0EBh,044h ; 000021B9 jmp 0x21ff
    DB 0FFh,015h,078h,070h,000h,010h ; 000021BB call dword ptr [0x10007078]
    DB 08Bh,0F0h ; 000021C1 mov esi, eax
    DB 03Bh,0F3h ; 000021C3 cmp esi, ebx
    DB 074h,0F0h ; 000021C5 je 0x21b7
    DB 038h,01Eh ; 000021C7 cmp byte ptr [esi], bl
    DB 074h,00Ah ; 000021C9 je 0x21d5
    DB 040h ; 000021CB inc eax
    DB 038h,018h ; 000021CC cmp byte ptr [eax], bl
    DB 075h,0FBh ; 000021CE jne 0x21cb
    DB 040h ; 000021D0 inc eax
    DB 038h,018h ; 000021D1 cmp byte ptr [eax], bl
    DB 075h,0F6h ; 000021D3 jne 0x21cb
    DB 02Bh,0C6h ; 000021D5 sub eax, esi
    DB 040h ; 000021D7 inc eax
    DB 08Bh,0E8h ; 000021D8 mov ebp, eax
    DB 055h ; 000021DA push ebp
    DB 0E8h,072h,01Ch,000h,000h ; 000021DB call 0x3e52
    DB 08Bh,0F8h ; 000021E0 mov edi, eax
    DB 03Bh,0FBh ; 000021E2 cmp edi, ebx
    DB 059h ; 000021E4 pop ecx
    DB 075h,004h ; 000021E5 jne 0x21eb
    DB 033h,0FFh ; 000021E7 xor edi, edi
    DB 0EBh,00Bh ; 000021E9 jmp 0x21f6
    DB 055h ; 000021EB push ebp
    DB 056h ; 000021EC push esi
    DB 057h ; 000021ED push edi
    DB 0E8h,00Dh,01Eh,000h,000h ; 000021EE call 0x4000
    DB 083h,0C4h,00Ch ; 000021F3 add esp, 0xc
    DB 056h ; 000021F6 push esi
    DB 0FFh,015h,074h,070h,000h,010h ; 000021F7 call dword ptr [0x10007074]
    DB 08Bh,0C7h ; 000021FD mov eax, edi
    DB 05Fh ; 000021FF pop edi
    DB 05Eh ; 00002200 pop esi
    DB 05Dh ; 00002201 pop ebp
    DB 05Bh ; 00002202 pop ebx
    DB 059h ; 00002203 pop ecx
    DB 059h ; 00002204 pop ecx
    DB 0C3h ; 00002205 ret
    DB 06Ah,00Ch ; 00002206 push 0xc
    DB 068h,070h,072h,000h,010h ; 00002208 push 0x10007270
    DB 0E8h,02Ah,003h,000h,000h ; 0000220D call 0x253c
    DB 0C7h,045h,0E4h,03Ch,082h,000h,010h ; 00002212 mov dword ptr [ebp - 0x1c], 0x1000823c
    DB 081h,07Dh,0E4h,03Ch,082h,000h,010h ; 00002219 cmp dword ptr [ebp - 0x1c], 0x1000823c
    DB 073h,022h ; 00002220 jae 0x2244
    DB 083h,065h,0FCh,000h ; 00002222 and dword ptr [ebp - 4], 0
    DB 08Bh,045h,0E4h ; 00002226 mov eax, dword ptr [ebp - 0x1c]
    DB 08Bh,000h ; 00002229 mov eax, dword ptr [eax]
    DB 085h,0C0h ; 0000222B test eax, eax
    DB 074h,00Bh ; 0000222D je 0x223a
    DB 0FFh,0D0h ; 0000222F call eax
    DB 0EBh,007h ; 00002231 jmp 0x223a
    DB 033h,0C0h ; 00002233 xor eax, eax
    DB 040h ; 00002235 inc eax
    DB 0C3h ; 00002236 ret
    DB 08Bh,065h,0E8h ; 00002237 mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 0000223A or dword ptr [ebp - 4], 0xffffffff
    DB 083h,045h,0E4h,004h ; 0000223E add dword ptr [ebp - 0x1c], 4
    DB 0EBh,0D5h ; 00002242 jmp 0x2219
    DB 0E8h,02Eh,003h,000h,000h ; 00002244 call 0x2577
    DB 0C3h ; 00002249 ret
    DB 06Ah,00Ch ; 0000224A push 0xc
    DB 068h,080h,072h,000h,010h ; 0000224C push 0x10007280
    DB 0E8h,0E6h,002h,000h,000h ; 00002251 call 0x253c
    DB 0C7h,045h,0E4h,044h,082h,000h,010h ; 00002256 mov dword ptr [ebp - 0x1c], 0x10008244
    DB 081h,07Dh,0E4h,044h,082h,000h,010h ; 0000225D cmp dword ptr [ebp - 0x1c], 0x10008244
    DB 073h,022h ; 00002264 jae 0x2288
    DB 083h,065h,0FCh,000h ; 00002266 and dword ptr [ebp - 4], 0
    DB 08Bh,045h,0E4h ; 0000226A mov eax, dword ptr [ebp - 0x1c]
    DB 08Bh,000h ; 0000226D mov eax, dword ptr [eax]
    DB 085h,0C0h ; 0000226F test eax, eax
    DB 074h,00Bh ; 00002271 je 0x227e
    DB 0FFh,0D0h ; 00002273 call eax
    DB 0EBh,007h ; 00002275 jmp 0x227e
    DB 033h,0C0h ; 00002277 xor eax, eax
    DB 040h ; 00002279 inc eax
    DB 0C3h ; 0000227A ret
    DB 08Bh,065h,0E8h ; 0000227B mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 0000227E or dword ptr [ebp - 4], 0xffffffff
    DB 083h,045h,0E4h,004h ; 00002282 add dword ptr [ebp - 0x1c], 4
    DB 0EBh,0D5h ; 00002286 jmp 0x225d
    DB 0E8h,0EAh,002h,000h,000h ; 00002288 call 0x2577
    DB 0C3h ; 0000228D ret
    DB 083h,03Dh,038h,0A1h,000h,010h,002h ; 0000228E cmp dword ptr [0x1000a138], 2
    DB 075h,00Dh ; 00002295 jne 0x22a4
    DB 083h,03Dh,044h,0A1h,000h,010h,005h ; 00002297 cmp dword ptr [0x1000a144], 5
    DB 072h,004h ; 0000229E jb 0x22a4
    DB 033h,0C0h ; 000022A0 xor eax, eax
    DB 040h ; 000022A2 inc eax
    DB 0C3h ; 000022A3 ret
    DB 06Ah,003h ; 000022A4 push 3
    DB 058h ; 000022A6 pop eax
    DB 0C3h ; 000022A7 ret
    DB 033h,0C0h ; 000022A8 xor eax, eax
    DB 039h,044h,024h,004h ; 000022AA cmp dword ptr [esp + 4], eax
    DB 06Ah,000h ; 000022AE push 0
    DB 00Fh,094h,0C0h ; 000022B0 sete al
    DB 068h,000h,010h,000h,000h ; 000022B3 push 0x1000
    DB 050h ; 000022B8 push eax
    DB 0FFh,015h,08Ch,070h,000h,010h ; 000022B9 call dword ptr [0x1000708c]
    DB 085h,0C0h ; 000022BF test eax, eax
    DB 0A3h,020h,0A8h,000h,010h ; 000022C1 mov dword ptr [0x1000a820], eax
    DB 074h,02Ah ; 000022C6 je 0x22f2
    DB 0E8h,0C1h,0FFh,0FFh,0FFh ; 000022C8 call 0x228e
    DB 083h,0F8h,003h ; 000022CD cmp eax, 3
    DB 0A3h,024h,0A8h,000h,010h ; 000022D0 mov dword ptr [0x1000a824], eax
    DB 075h,01Eh ; 000022D5 jne 0x22f5
    DB 068h,0F8h,003h,000h,000h ; 000022D7 push 0x3f8
    DB 0E8h,084h,00Eh,000h,000h ; 000022DC call 0x3165
    DB 085h,0C0h ; 000022E1 test eax, eax
    DB 059h ; 000022E3 pop ecx
    DB 075h,00Fh ; 000022E4 jne 0x22f5
    DB 0FFh,035h,020h,0A8h,000h,010h ; 000022E6 push dword ptr [0x1000a820]
    DB 0FFh,015h,088h,070h,000h,010h ; 000022EC call dword ptr [0x10007088]
    DB 033h,0C0h ; 000022F2 xor eax, eax
    DB 0C3h ; 000022F4 ret
    DB 033h,0C0h ; 000022F5 xor eax, eax
    DB 040h ; 000022F7 inc eax
    DB 0C3h ; 000022F8 ret
    DB 083h,03Dh,024h,0A8h,000h,010h,003h ; 000022F9 cmp dword ptr [0x1000a824], 3
    DB 075h,069h ; 00002300 jne 0x236b
    DB 053h ; 00002302 push ebx
    DB 033h,0DBh ; 00002303 xor ebx, ebx
    DB 039h,01Dh,0CCh,0A5h,000h,010h ; 00002305 cmp dword ptr [0x1000a5cc], ebx
    DB 055h ; 0000230B push ebp
    DB 08Bh,02Dh,058h,070h,000h,010h ; 0000230C mov ebp, dword ptr [0x10007058]
    DB 07Eh,045h ; 00002312 jle 0x2359
    DB 056h ; 00002314 push esi
    DB 08Bh,035h,0D0h,0A5h,000h,010h ; 00002315 mov esi, dword ptr [0x1000a5d0]
    DB 057h ; 0000231B push edi
    DB 08Bh,03Dh,090h,070h,000h,010h ; 0000231C mov edi, dword ptr [0x10007090]
    DB 083h,0C6h,00Ch ; 00002322 add esi, 0xc
    DB 068h,000h,040h,000h,000h ; 00002325 push 0x4000
    DB 068h,000h,000h,010h,000h ; 0000232A push 0x100000
    DB 0FFh,036h ; 0000232F push dword ptr [esi]
    DB 0FFh,0D7h ; 00002331 call edi
    DB 068h,000h,080h,000h,000h ; 00002333 push 0x8000
    DB 06Ah,000h ; 00002338 push 0
    DB 0FFh,036h ; 0000233A push dword ptr [esi]
    DB 0FFh,0D7h ; 0000233C call edi
    DB 0FFh,076h,004h ; 0000233E push dword ptr [esi + 4]
    DB 06Ah,000h ; 00002341 push 0
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00002343 push dword ptr [0x1000a820]
    DB 0FFh,0D5h ; 00002349 call ebp
    DB 083h,0C6h,014h ; 0000234B add esi, 0x14
    DB 043h ; 0000234E inc ebx
    DB 03Bh,01Dh,0CCh,0A5h,000h,010h ; 0000234F cmp ebx, dword ptr [0x1000a5cc]
    DB 07Ch,0CEh ; 00002355 jl 0x2325
    DB 05Fh ; 00002357 pop edi
    DB 05Eh ; 00002358 pop esi
    DB 0FFh,035h,0D0h,0A5h,000h,010h ; 00002359 push dword ptr [0x1000a5d0]
    DB 06Ah,000h ; 0000235F push 0
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00002361 push dword ptr [0x1000a820]
    DB 0FFh,0D5h ; 00002367 call ebp
    DB 05Dh ; 00002369 pop ebp
    DB 05Bh ; 0000236A pop ebx
    DB 0FFh,035h,020h,0A8h,000h,010h ; 0000236B push dword ptr [0x1000a820]
    DB 0FFh,015h,088h,070h,000h,010h ; 00002371 call dword ptr [0x10007088]
    DB 0C3h ; 00002377 ret
    DB 0CCh ; 00002378 int3
    DB 0CCh ; 00002379 int3
    DB 0CCh ; 0000237A int3
    DB 0CCh ; 0000237B int3
    DB 0CCh ; 0000237C int3
    DB 0CCh ; 0000237D int3
    DB 0CCh ; 0000237E int3
    DB 0CCh ; 0000237F int3
    DB 03Dh,000h,010h,000h,000h ; 00002380 cmp eax, 0x1000
    DB 073h,00Eh ; 00002385 jae 0x2395
    DB 0F7h,0D8h ; 00002387 neg eax
    DB 003h,0C4h ; 00002389 add eax, esp
    DB 083h,0C0h,004h ; 0000238B add eax, 4
    DB 085h,000h ; 0000238E test dword ptr [eax], eax
    DB 094h ; 00002390 xchg esp, eax
    DB 08Bh,000h ; 00002391 mov eax, dword ptr [eax]
    DB 050h ; 00002393 push eax
    DB 0C3h ; 00002394 ret
    DB 051h ; 00002395 push ecx
    DB 08Dh,04Ch,024h,008h ; 00002396 lea ecx, [esp + 8]
    DB 081h,0E9h,000h,010h,000h,000h ; 0000239A sub ecx, 0x1000
    DB 02Dh,000h,010h,000h,000h ; 000023A0 sub eax, 0x1000
    DB 085h,001h ; 000023A5 test dword ptr [ecx], eax
    DB 03Dh,000h,010h,000h,000h ; 000023A7 cmp eax, 0x1000
    DB 073h,0ECh ; 000023AC jae 0x239a
    DB 02Bh,0C8h ; 000023AE sub ecx, eax
    DB 08Bh,0C4h ; 000023B0 mov eax, esp
    DB 085h,001h ; 000023B2 test dword ptr [ecx], eax
    DB 08Bh,0E1h ; 000023B4 mov esp, ecx
    DB 08Bh,008h ; 000023B6 mov ecx, dword ptr [eax]
    DB 08Bh,040h,004h ; 000023B8 mov eax, dword ptr [eax + 4]
    DB 050h ; 000023BB push eax
    DB 0C3h ; 000023BC ret
    DB 055h ; 000023BD push ebp
    DB 08Bh,0ECh ; 000023BE mov ebp, esp
    DB 051h ; 000023C0 push ecx
    DB 053h ; 000023C1 push ebx
    DB 056h ; 000023C2 push esi
    DB 057h ; 000023C3 push edi
    DB 0E8h,0FAh,0F3h,0FFh,0FFh ; 000023C4 call 0x17c3
    DB 08Bh,07Dh,008h ; 000023C9 mov edi, dword ptr [ebp + 8]
    DB 08Bh,0F0h ; 000023CC mov esi, eax
    DB 08Bh,056h,054h ; 000023CE mov edx, dword ptr [esi + 0x54]
    DB 0A1h,024h,091h,000h,010h ; 000023D1 mov eax, dword ptr [0x10009124]
    DB 08Bh,0CAh ; 000023D6 mov ecx, edx
    DB 039h,039h ; 000023D8 cmp dword ptr [ecx], edi
    DB 074h,00Dh ; 000023DA je 0x23e9
    DB 08Dh,01Ch,040h ; 000023DC lea ebx, [eax + eax*2]
    DB 083h,0C1h,00Ch ; 000023DF add ecx, 0xc
    DB 08Dh,01Ch,09Ah ; 000023E2 lea ebx, [edx + ebx*4]
    DB 03Bh,0CBh ; 000023E5 cmp ecx, ebx
    DB 072h,0EFh ; 000023E7 jb 0x23d8
    DB 08Dh,004h,040h ; 000023E9 lea eax, [eax + eax*2]
    DB 08Dh,004h,082h ; 000023EC lea eax, [edx + eax*4]
    DB 03Bh,0C8h ; 000023EF cmp ecx, eax
    DB 073h,004h ; 000023F1 jae 0x23f7
    DB 039h,039h ; 000023F3 cmp dword ptr [ecx], edi
    DB 074h,002h ; 000023F5 je 0x23f9
    DB 033h,0C9h ; 000023F7 xor ecx, ecx
    DB 085h,0C9h ; 000023F9 test ecx, ecx
    DB 00Fh,084h,012h,001h,000h,000h ; 000023FB je 0x2513
    DB 08Bh,059h,008h ; 00002401 mov ebx, dword ptr [ecx + 8]
    DB 085h,0DBh ; 00002404 test ebx, ebx
    DB 089h,05Dh,008h ; 00002406 mov dword ptr [ebp + 8], ebx
    DB 00Fh,084h,004h,001h,000h,000h ; 00002409 je 0x2513
    DB 083h,0FBh,005h ; 0000240F cmp ebx, 5
    DB 075h,00Ch ; 00002412 jne 0x2420
    DB 083h,061h,008h,000h ; 00002414 and dword ptr [ecx + 8], 0
    DB 033h,0C0h ; 00002418 xor eax, eax
    DB 040h ; 0000241A inc eax
    DB 0E9h,0FCh,000h,000h,000h ; 0000241B jmp 0x251c
    DB 083h,0FBh,001h ; 00002420 cmp ebx, 1
    DB 00Fh,084h,0E5h,000h,000h,000h ; 00002423 je 0x250e
    DB 08Bh,046h,058h ; 00002429 mov eax, dword ptr [esi + 0x58]
    DB 089h,045h,0FCh ; 0000242C mov dword ptr [ebp - 4], eax
    DB 08Bh,045h,00Ch ; 0000242F mov eax, dword ptr [ebp + 0xc]
    DB 089h,046h,058h ; 00002432 mov dword ptr [esi + 0x58], eax
    DB 08Bh,041h,004h ; 00002435 mov eax, dword ptr [ecx + 4]
    DB 083h,0F8h,008h ; 00002438 cmp eax, 8
    DB 00Fh,085h,0BFh,000h,000h,000h ; 0000243B jne 0x2500
    DB 08Bh,015h,018h,091h,000h,010h ; 00002441 mov edx, dword ptr [0x10009118]
    DB 0A1h,01Ch,091h,000h,010h ; 00002447 mov eax, dword ptr [0x1000911c]
    DB 003h,0C2h ; 0000244C add eax, edx
    DB 03Bh,0D0h ; 0000244E cmp edx, eax
    DB 07Dh,027h ; 00002450 jge 0x2479
    DB 08Dh,004h,052h ; 00002452 lea eax, [edx + edx*2]
    DB 0C1h,0E0h,002h ; 00002455 shl eax, 2
    DB 08Bh,07Eh,054h ; 00002458 mov edi, dword ptr [esi + 0x54]
    DB 083h,064h,038h,008h,000h ; 0000245B and dword ptr [eax + edi + 8], 0
    DB 08Bh,03Dh,018h,091h,000h,010h ; 00002460 mov edi, dword ptr [0x10009118]
    DB 08Bh,01Dh,01Ch,091h,000h,010h ; 00002466 mov ebx, dword ptr [0x1000911c]
    DB 042h ; 0000246C inc edx
    DB 003h,0DFh ; 0000246D add ebx, edi
    DB 083h,0C0h,00Ch ; 0000246F add eax, 0xc
    DB 03Bh,0D3h ; 00002472 cmp edx, ebx
    DB 07Ch,0E2h ; 00002474 jl 0x2458
    DB 08Bh,05Dh,008h ; 00002476 mov ebx, dword ptr [ebp + 8]
    DB 08Bh,009h ; 00002479 mov ecx, dword ptr [ecx]
    DB 081h,0F9h,08Eh,000h,000h,0C0h ; 0000247B cmp ecx, 0xc000008e
    DB 08Bh,07Eh,05Ch ; 00002481 mov edi, dword ptr [esi + 0x5c]
    DB 075h,009h ; 00002484 jne 0x248f
    DB 0C7h,046h,05Ch,083h,000h,000h,000h ; 00002486 mov dword ptr [esi + 0x5c], 0x83
    DB 0EBh,064h ; 0000248D jmp 0x24f3
    DB 081h,0F9h,090h,000h,000h,0C0h ; 0000248F cmp ecx, 0xc0000090
    DB 075h,009h ; 00002495 jne 0x24a0
    DB 0C7h,046h,05Ch,081h,000h,000h,000h ; 00002497 mov dword ptr [esi + 0x5c], 0x81
    DB 0EBh,053h ; 0000249E jmp 0x24f3
    DB 081h,0F9h,091h,000h,000h,0C0h ; 000024A0 cmp ecx, 0xc0000091
    DB 075h,009h ; 000024A6 jne 0x24b1
    DB 0C7h,046h,05Ch,084h,000h,000h,000h ; 000024A8 mov dword ptr [esi + 0x5c], 0x84
    DB 0EBh,042h ; 000024AF jmp 0x24f3
    DB 081h,0F9h,093h,000h,000h,0C0h ; 000024B1 cmp ecx, 0xc0000093
    DB 075h,009h ; 000024B7 jne 0x24c2
    DB 0C7h,046h,05Ch,085h,000h,000h,000h ; 000024B9 mov dword ptr [esi + 0x5c], 0x85
    DB 0EBh,031h ; 000024C0 jmp 0x24f3
    DB 081h,0F9h,08Dh,000h,000h,0C0h ; 000024C2 cmp ecx, 0xc000008d
    DB 075h,009h ; 000024C8 jne 0x24d3
    DB 0C7h,046h,05Ch,082h,000h,000h,000h ; 000024CA mov dword ptr [esi + 0x5c], 0x82
    DB 0EBh,020h ; 000024D1 jmp 0x24f3
    DB 081h,0F9h,08Fh,000h,000h,0C0h ; 000024D3 cmp ecx, 0xc000008f
    DB 075h,009h ; 000024D9 jne 0x24e4
    DB 0C7h,046h,05Ch,086h,000h,000h,000h ; 000024DB mov dword ptr [esi + 0x5c], 0x86
    DB 0EBh,00Fh ; 000024E2 jmp 0x24f3
    DB 081h,0F9h,092h,000h,000h,0C0h ; 000024E4 cmp ecx, 0xc0000092
    DB 075h,007h ; 000024EA jne 0x24f3
    DB 0C7h,046h,05Ch,08Ah,000h,000h,000h ; 000024EC mov dword ptr [esi + 0x5c], 0x8a
    DB 0FFh,076h,05Ch ; 000024F3 push dword ptr [esi + 0x5c]
    DB 06Ah,008h ; 000024F6 push 8
    DB 0FFh,0D3h ; 000024F8 call ebx
    DB 059h ; 000024FA pop ecx
    DB 089h,07Eh,05Ch ; 000024FB mov dword ptr [esi + 0x5c], edi
    DB 0EBh,007h ; 000024FE jmp 0x2507
    DB 083h,061h,008h,000h ; 00002500 and dword ptr [ecx + 8], 0
    DB 050h ; 00002504 push eax
    DB 0FFh,0D3h ; 00002505 call ebx
    DB 08Bh,045h,0FCh ; 00002507 mov eax, dword ptr [ebp - 4]
    DB 059h ; 0000250A pop ecx
    DB 089h,046h,058h ; 0000250B mov dword ptr [esi + 0x58], eax
    DB 083h,0C8h,0FFh ; 0000250E or eax, 0xffffffff
    DB 0EBh,009h ; 00002511 jmp 0x251c
    DB 0FFh,075h,00Ch ; 00002513 push dword ptr [ebp + 0xc]
    DB 0FFh,015h,094h,070h,000h,010h ; 00002516 call dword ptr [0x10007094]
    DB 05Fh ; 0000251C pop edi
    DB 05Eh ; 0000251D pop esi
    DB 05Bh ; 0000251E pop ebx
    DB 0C9h ; 0000251F leave
    DB 0C3h ; 00002520 ret
    DB 0B8h,063h,073h,06Dh,0E0h ; 00002521 mov eax, 0xe06d7363
    DB 039h,044h,024h,004h ; 00002526 cmp dword ptr [esp + 4], eax
    DB 075h,00Dh ; 0000252A jne 0x2539
    DB 0FFh,074h,024h,008h ; 0000252C push dword ptr [esp + 8]
    DB 050h ; 00002530 push eax
    DB 0E8h,087h,0FEh,0FFh,0FFh ; 00002531 call 0x23bd
    DB 059h ; 00002536 pop ecx
    DB 059h ; 00002537 pop ecx
    DB 0C3h ; 00002538 ret
    DB 033h,0C0h ; 00002539 xor eax, eax
    DB 0C3h ; 0000253B ret
    DB 068h,090h,025h,000h,010h ; 0000253C push 0x10002590
    DB 064h,0A1h,000h,000h,000h,000h ; 00002541 mov eax, dword ptr fs:[0]
    DB 050h ; 00002547 push eax
    DB 08Bh,044h,024h,010h ; 00002548 mov eax, dword ptr [esp + 0x10]
    DB 089h,06Ch,024h,010h ; 0000254C mov dword ptr [esp + 0x10], ebp
    DB 08Dh,06Ch,024h,010h ; 00002550 lea ebp, [esp + 0x10]
    DB 02Bh,0E0h ; 00002554 sub esp, eax
    DB 053h ; 00002556 push ebx
    DB 056h ; 00002557 push esi
    DB 057h ; 00002558 push edi
    DB 08Bh,045h,0F8h ; 00002559 mov eax, dword ptr [ebp - 8]
    DB 089h,065h,0E8h ; 0000255C mov dword ptr [ebp - 0x18], esp
    DB 050h ; 0000255F push eax
    DB 08Bh,045h,0FCh ; 00002560 mov eax, dword ptr [ebp - 4]
    DB 0C7h,045h,0FCh,0FFh,0FFh,0FFh,0FFh ; 00002563 mov dword ptr [ebp - 4], 0xffffffff
    DB 089h,045h,0F8h ; 0000256A mov dword ptr [ebp - 8], eax
    DB 08Dh,045h,0F0h ; 0000256D lea eax, [ebp - 0x10]
    DB 064h,0A3h,000h,000h,000h,000h ; 00002570 mov dword ptr fs:[0], eax
    DB 0C3h ; 00002576 ret
    DB 08Bh,04Dh,0F0h ; 00002577 mov ecx, dword ptr [ebp - 0x10]
    DB 064h,089h,00Dh,000h,000h,000h,000h ; 0000257A mov dword ptr fs:[0], ecx
    DB 059h ; 00002581 pop ecx
    DB 05Fh ; 00002582 pop edi
    DB 05Eh ; 00002583 pop esi
    DB 05Bh ; 00002584 pop ebx
    DB 0C9h ; 00002585 leave
    DB 051h ; 00002586 push ecx
    DB 0C3h ; 00002587 ret
    DB 056h ; 00002588 push esi
    DB 043h ; 00002589 inc ebx
    DB 032h,030h ; 0000258A xor dh, byte ptr [eax]
    DB 058h ; 0000258C pop eax
    DB 043h ; 0000258D inc ebx
    DB 030h,030h ; 0000258E xor byte ptr [eax], dh
    DB 055h ; 00002590 push ebp
    DB 08Bh,0ECh ; 00002591 mov ebp, esp
    DB 083h,0ECh,008h ; 00002593 sub esp, 8
    DB 053h ; 00002596 push ebx
    DB 056h ; 00002597 push esi
    DB 057h ; 00002598 push edi
    DB 055h ; 00002599 push ebp
    DB 0FCh ; 0000259A cld
    DB 08Bh,05Dh,00Ch ; 0000259B mov ebx, dword ptr [ebp + 0xc]
    DB 08Bh,045h,008h ; 0000259E mov eax, dword ptr [ebp + 8]
    DB 0F7h,040h,004h,006h,000h,000h,000h ; 000025A1 test dword ptr [eax + 4], 6
    DB 00Fh,085h,0ABh,000h,000h,000h ; 000025A8 jne 0x2659
    DB 089h,045h,0F8h ; 000025AE mov dword ptr [ebp - 8], eax
    DB 08Bh,045h,010h ; 000025B1 mov eax, dword ptr [ebp + 0x10]
    DB 089h,045h,0FCh ; 000025B4 mov dword ptr [ebp - 4], eax
    DB 08Dh,045h,0F8h ; 000025B7 lea eax, [ebp - 8]
    DB 089h,043h,0FCh ; 000025BA mov dword ptr [ebx - 4], eax
    DB 08Bh,073h,00Ch ; 000025BD mov esi, dword ptr [ebx + 0xc]
    DB 08Bh,07Bh,008h ; 000025C0 mov edi, dword ptr [ebx + 8]
    DB 053h ; 000025C3 push ebx
    DB 0E8h,065h,01Eh,000h,000h ; 000025C4 call 0x442e
    DB 083h,0C4h,004h ; 000025C9 add esp, 4
    DB 00Bh,0C0h ; 000025CC or eax, eax
    DB 074h,07Bh ; 000025CE je 0x264b
    DB 083h,0FEh,0FFh ; 000025D0 cmp esi, -1
    DB 074h,07Dh ; 000025D3 je 0x2652
    DB 08Dh,00Ch,076h ; 000025D5 lea ecx, [esi + esi*2]
    DB 08Bh,044h,08Fh,004h ; 000025D8 mov eax, dword ptr [edi + ecx*4 + 4]
    DB 00Bh,0C0h ; 000025DC or eax, eax
    DB 074h,059h ; 000025DE je 0x2639
    DB 056h ; 000025E0 push esi
    DB 055h ; 000025E1 push ebp
    DB 08Dh,06Bh,010h ; 000025E2 lea ebp, [ebx + 0x10]
    DB 033h,0DBh ; 000025E5 xor ebx, ebx
    DB 033h,0C9h ; 000025E7 xor ecx, ecx
    DB 033h,0D2h ; 000025E9 xor edx, edx
    DB 033h,0F6h ; 000025EB xor esi, esi
    DB 033h,0FFh ; 000025ED xor edi, edi
    DB 0FFh,0D0h ; 000025EF call eax
    DB 05Dh ; 000025F1 pop ebp
    DB 05Eh ; 000025F2 pop esi
    DB 08Bh,05Dh,00Ch ; 000025F3 mov ebx, dword ptr [ebp + 0xc]
    DB 00Bh,0C0h ; 000025F6 or eax, eax
    DB 074h,03Fh ; 000025F8 je 0x2639
    DB 078h,048h ; 000025FA js 0x2644
    DB 08Bh,07Bh,008h ; 000025FC mov edi, dword ptr [ebx + 8]
    DB 053h ; 000025FF push ebx
    DB 0E8h,03Bh,01Dh,000h,000h ; 00002600 call 0x4340
    DB 083h,0C4h,004h ; 00002605 add esp, 4
    DB 08Dh,06Bh,010h ; 00002608 lea ebp, [ebx + 0x10]
    DB 056h ; 0000260B push esi
    DB 053h ; 0000260C push ebx
    DB 0E8h,070h,01Dh,000h,000h ; 0000260D call 0x4382
    DB 083h,0C4h,008h ; 00002612 add esp, 8
    DB 08Dh,00Ch,076h ; 00002615 lea ecx, [esi + esi*2]
    DB 06Ah,001h ; 00002618 push 1
    DB 08Bh,044h,08Fh,008h ; 0000261A mov eax, dword ptr [edi + ecx*4 + 8]
    DB 0E8h,0F3h,01Dh,000h,000h ; 0000261E call 0x4416
    DB 08Bh,004h,08Fh ; 00002623 mov eax, dword ptr [edi + ecx*4]
    DB 089h,043h,00Ch ; 00002626 mov dword ptr [ebx + 0xc], eax
    DB 08Bh,044h,08Fh,008h ; 00002629 mov eax, dword ptr [edi + ecx*4 + 8]
    DB 033h,0DBh ; 0000262D xor ebx, ebx
    DB 033h,0C9h ; 0000262F xor ecx, ecx
    DB 033h,0D2h ; 00002631 xor edx, edx
    DB 033h,0F6h ; 00002633 xor esi, esi
    DB 033h,0FFh ; 00002635 xor edi, edi
    DB 0FFh,0D0h ; 00002637 call eax
    DB 08Bh,07Bh,008h ; 00002639 mov edi, dword ptr [ebx + 8]
    DB 08Dh,00Ch,076h ; 0000263C lea ecx, [esi + esi*2]
    DB 08Bh,034h,08Fh ; 0000263F mov esi, dword ptr [edi + ecx*4]
    DB 0EBh,08Ch ; 00002642 jmp 0x25d0
    DB 0B8h,000h,000h,000h,000h ; 00002644 mov eax, 0
    DB 0EBh,023h ; 00002649 jmp 0x266e
    DB 08Bh,045h,008h ; 0000264B mov eax, dword ptr [ebp + 8]
    DB 083h,048h,004h,008h ; 0000264E or dword ptr [eax + 4], 8
    DB 0B8h,001h,000h,000h,000h ; 00002652 mov eax, 1
    DB 0EBh,015h ; 00002657 jmp 0x266e
    DB 055h ; 00002659 push ebp
    DB 08Dh,06Bh,010h ; 0000265A lea ebp, [ebx + 0x10]
    DB 06Ah,0FFh ; 0000265D push -1
    DB 053h ; 0000265F push ebx
    DB 0E8h,01Dh,01Dh,000h,000h ; 00002660 call 0x4382
    DB 083h,0C4h,008h ; 00002665 add esp, 8
    DB 05Dh ; 00002668 pop ebp
    DB 0B8h,001h,000h,000h,000h ; 00002669 mov eax, 1
    DB 05Dh ; 0000266E pop ebp
    DB 05Fh ; 0000266F pop edi
    DB 05Eh ; 00002670 pop esi
    DB 05Bh ; 00002671 pop ebx
    DB 08Bh,0E5h ; 00002672 mov esp, ebp
    DB 05Dh ; 00002674 pop ebp
    DB 0C3h ; 00002675 ret
    DB 055h ; 00002676 push ebp
    DB 08Bh,04Ch,024h,008h ; 00002677 mov ecx, dword ptr [esp + 8]
    DB 08Bh,029h ; 0000267B mov ebp, dword ptr [ecx]
    DB 08Bh,041h,01Ch ; 0000267D mov eax, dword ptr [ecx + 0x1c]
    DB 050h ; 00002680 push eax
    DB 08Bh,041h,018h ; 00002681 mov eax, dword ptr [ecx + 0x18]
    DB 050h ; 00002684 push eax
    DB 0E8h,0F8h,01Ch,000h,000h ; 00002685 call 0x4382
    DB 083h,0C4h,008h ; 0000268A add esp, 8
    DB 05Dh ; 0000268D pop ebp
    DB 0C2h,004h,000h ; 0000268E ret 4
    DB 055h ; 00002691 push ebp
    DB 08Dh,0ACh,024h,074h,0FFh,0FFh,0FFh ; 00002692 lea ebp, [esp - 0x8c]
    DB 081h,0ECh,00Ch,001h,000h,000h ; 00002699 sub esp, 0x10c
    DB 0A1h,080h,095h,000h,010h ; 0000269F mov eax, dword ptr [0x10009580]
    DB 08Bh,08Dh,094h,000h,000h,000h ; 000026A4 mov ecx, dword ptr [ebp + 0x94]
    DB 053h ; 000026AA push ebx
    DB 056h ; 000026AB push esi
    DB 089h,085h,088h,000h,000h,000h ; 000026AC mov dword ptr [ebp + 0x88], eax
    DB 033h,0D2h ; 000026B2 xor edx, edx
    DB 057h ; 000026B4 push edi
    DB 033h,0C0h ; 000026B5 xor eax, eax
    DB 03Bh,00Ch,0C5h,028h,091h,000h,010h ; 000026B7 cmp ecx, dword ptr [eax*8 + 0x10009128]
    DB 074h,006h ; 000026BE je 0x26c6
    DB 040h ; 000026C0 inc eax
    DB 083h,0F8h,013h ; 000026C1 cmp eax, 0x13
    DB 072h,0F1h ; 000026C4 jb 0x26b7
    DB 08Bh,0F0h ; 000026C6 mov esi, eax
    DB 0C1h,0E6h,003h ; 000026C8 shl esi, 3
    DB 03Bh,08Eh,028h,091h,000h,010h ; 000026CB cmp ecx, dword ptr [esi + 0x10009128]
    DB 00Fh,085h,015h,001h,000h,000h ; 000026D1 jne 0x27ec
    DB 0A1h,02Ch,0A1h,000h,010h ; 000026D7 mov eax, dword ptr [0x1000a12c]
    DB 083h,0F8h,001h ; 000026DC cmp eax, 1
    DB 00Fh,084h,0DFh,000h,000h,000h ; 000026DF je 0x27c4
    DB 03Bh,0C2h ; 000026E5 cmp eax, edx
    DB 075h,00Dh ; 000026E7 jne 0x26f6
    DB 083h,03Dh,030h,0A1h,000h,010h,001h ; 000026E9 cmp dword ptr [0x1000a130], 1
    DB 00Fh,084h,0CEh,000h,000h,000h ; 000026F0 je 0x27c4
    DB 081h,0F9h,0FCh,000h,000h,000h ; 000026F6 cmp ecx, 0xfc
    DB 00Fh,084h,0EAh,000h,000h,000h ; 000026FC je 0x27ec
    DB 068h,004h,001h,000h,000h ; 00002702 push 0x104
    DB 08Dh,045h,080h ; 00002707 lea eax, [ebp - 0x80]
    DB 050h ; 0000270A push eax
    DB 052h ; 0000270B push edx
    DB 088h,095h,084h,000h,000h,000h ; 0000270C mov byte ptr [ebp + 0x84], dl
    DB 0FFh,015h,004h,070h,000h,010h ; 00002712 call dword ptr [0x10007004]
    DB 085h,0C0h ; 00002718 test eax, eax
    DB 075h,010h ; 0000271A jne 0x272c
    DB 08Dh,045h,080h ; 0000271C lea eax, [ebp - 0x80]
    DB 068h,07Ch,076h,000h,010h ; 0000271F push 0x1000767c
    DB 050h ; 00002724 push eax
    DB 0E8h,046h,017h,000h,000h ; 00002725 call 0x3e70
    DB 059h ; 0000272A pop ecx
    DB 059h ; 0000272B pop ecx
    DB 08Dh,07Dh,080h ; 0000272C lea edi, [ebp - 0x80]
    DB 08Bh,0C7h ; 0000272F mov eax, edi
    DB 050h ; 00002731 push eax
    DB 0E8h,039h,018h,000h,000h ; 00002732 call 0x3f70
    DB 040h ; 00002737 inc eax
    DB 083h,0F8h,03Ch ; 00002738 cmp eax, 0x3c
    DB 059h ; 0000273B pop ecx
    DB 076h,022h ; 0000273C jbe 0x2760
    DB 08Bh,0C7h ; 0000273E mov eax, edi
    DB 050h ; 00002740 push eax
    DB 0E8h,02Ah,018h,000h,000h ; 00002741 call 0x3f70
    DB 08Bh,0F8h ; 00002746 mov edi, eax
    DB 08Dh,045h,080h ; 00002748 lea eax, [ebp - 0x80]
    DB 083h,0E8h,03Bh ; 0000274B sub eax, 0x3b
    DB 06Ah,003h ; 0000274E push 3
    DB 003h,0F8h ; 00002750 add edi, eax
    DB 068h,078h,076h,000h,010h ; 00002752 push 0x10007678
    DB 057h ; 00002757 push edi
    DB 0E8h,0F3h,01Fh,000h,000h ; 00002758 call 0x4750
    DB 083h,0C4h,010h ; 0000275D add esp, 0x10
    DB 057h ; 00002760 push edi
    DB 0E8h,00Ah,018h,000h,000h ; 00002761 call 0x3f70
    DB 0FFh,0B6h,02Ch,091h,000h,010h ; 00002766 push dword ptr [esi + 0x1000912c]
    DB 08Bh,0D8h ; 0000276C mov ebx, eax
    DB 0E8h,0FDh,017h,000h,000h ; 0000276E call 0x3f70
    DB 08Dh,044h,003h,01Ch ; 00002773 lea eax, [ebx + eax + 0x1c]
    DB 059h ; 00002777 pop ecx
    DB 083h,0C0h,003h ; 00002778 add eax, 3
    DB 059h ; 0000277B pop ecx
    DB 083h,0E0h,0FCh ; 0000277C and eax, 0xfffffffc
    DB 0E8h,0FCh,0FBh,0FFh,0FFh ; 0000277F call 0x2380
    DB 08Bh,0DCh ; 00002784 mov ebx, esp
    DB 068h,05Ch,076h,000h,010h ; 00002786 push 0x1000765c
    DB 053h ; 0000278B push ebx
    DB 0E8h,0DFh,016h,000h,000h ; 0000278C call 0x3e70
    DB 057h ; 00002791 push edi
    DB 053h ; 00002792 push ebx
    DB 0E8h,0E8h,016h,000h,000h ; 00002793 call 0x3e80
    DB 068h,058h,076h,000h,010h ; 00002798 push 0x10007658
    DB 053h ; 0000279D push ebx
    DB 0E8h,0DDh,016h,000h,000h ; 0000279E call 0x3e80
    DB 0FFh,0B6h,02Ch,091h,000h,010h ; 000027A3 push dword ptr [esi + 0x1000912c]
    DB 053h ; 000027A9 push ebx
    DB 0E8h,0D1h,016h,000h,000h ; 000027AA call 0x3e80
    DB 068h,010h,020h,001h,000h ; 000027AF push 0x12010
    DB 068h,030h,076h,000h,010h ; 000027B4 push 0x10007630
    DB 053h ; 000027B9 push ebx
    DB 0E8h,098h,01Eh,000h,000h ; 000027BA call 0x4657
    DB 083h,0C4h,02Ch ; 000027BF add esp, 0x2c
    DB 0EBh,028h ; 000027C2 jmp 0x27ec
    DB 052h ; 000027C4 push edx
    DB 08Dh,085h,094h,000h,000h,000h ; 000027C5 lea eax, [ebp + 0x94]
    DB 050h ; 000027CB push eax
    DB 08Dh,0B6h,02Ch,091h,000h,010h ; 000027CC lea esi, [esi + 0x1000912c]
    DB 0FFh,036h ; 000027D2 push dword ptr [esi]
    DB 0E8h,097h,017h,000h,000h ; 000027D4 call 0x3f70
    DB 059h ; 000027D9 pop ecx
    DB 050h ; 000027DA push eax
    DB 0FFh,036h ; 000027DB push dword ptr [esi]
    DB 06Ah,0F4h ; 000027DD push -0xc
    DB 0FFh,015h,064h,070h,000h,010h ; 000027DF call dword ptr [0x10007064]
    DB 050h ; 000027E5 push eax
    DB 0FFh,015h,098h,070h,000h,010h ; 000027E6 call dword ptr [0x10007098]
    DB 08Dh,0A5h,074h,0FFh,0FFh,0FFh ; 000027EC lea esp, [ebp - 0x8c]
    DB 08Bh,08Dh,088h,000h,000h,000h ; 000027F2 mov ecx, dword ptr [ebp + 0x88]
    DB 0E8h,0A8h,020h,000h,000h ; 000027F8 call 0x48a5
    DB 05Fh ; 000027FD pop edi
    DB 05Eh ; 000027FE pop esi
    DB 05Bh ; 000027FF pop ebx
    DB 081h,0C5h,08Ch,000h,000h,000h ; 00002800 add ebp, 0x8c
    DB 0C9h ; 00002806 leave
    DB 0C3h ; 00002807 ret
    DB 0A1h,02Ch,0A1h,000h,010h ; 00002808 mov eax, dword ptr [0x1000a12c]
    DB 083h,0F8h,001h ; 0000280D cmp eax, 1
    DB 074h,00Dh ; 00002810 je 0x281f
    DB 085h,0C0h ; 00002812 test eax, eax
    DB 075h,02Ah ; 00002814 jne 0x2840
    DB 083h,03Dh,030h,0A1h,000h,010h,001h ; 00002816 cmp dword ptr [0x1000a130], 1
    DB 075h,021h ; 0000281D jne 0x2840
    DB 068h,0FCh,000h,000h,000h ; 0000281F push 0xfc
    DB 0E8h,068h,0FEh,0FFh,0FFh ; 00002824 call 0x2691
    DB 0A1h,09Ch,0A2h,000h,010h ; 00002829 mov eax, dword ptr [0x1000a29c]
    DB 085h,0C0h ; 0000282E test eax, eax
    DB 059h ; 00002830 pop ecx
    DB 074h,002h ; 00002831 je 0x2835
    DB 0FFh,0D0h ; 00002833 call eax
    DB 068h,0FFh,000h,000h,000h ; 00002835 push 0xff
    DB 0E8h,052h,0FEh,0FFh,0FFh ; 0000283A call 0x2691
    DB 059h ; 0000283F pop ecx
    DB 0C3h ; 00002840 ret
    DB 056h ; 00002841 push esi
    DB 057h ; 00002842 push edi
    DB 033h,0F6h ; 00002843 xor esi, esi
    DB 0BFh,0A0h,0A2h,000h,010h ; 00002845 mov edi, 0x1000a2a0
    DB 083h,03Ch,0F5h,0C4h,091h,000h,010h,001h ; 0000284A cmp dword ptr [esi*8 + 0x100091c4], 1
    DB 075h,01Eh ; 00002852 jne 0x2872
    DB 08Dh,004h,0F5h,0C0h,091h,000h,010h ; 00002854 lea eax, [esi*8 + 0x100091c0]
    DB 089h,038h ; 0000285B mov dword ptr [eax], edi
    DB 068h,0A0h,00Fh,000h,000h ; 0000285D push 0xfa0
    DB 0FFh,030h ; 00002862 push dword ptr [eax]
    DB 083h,0C7h,018h ; 00002864 add edi, 0x18
    DB 0E8h,0B4h,014h,000h,000h ; 00002867 call 0x3d20
    DB 085h,0C0h ; 0000286C test eax, eax
    DB 059h ; 0000286E pop ecx
    DB 059h ; 0000286F pop ecx
    DB 074h,00Ch ; 00002870 je 0x287e
    DB 046h ; 00002872 inc esi
    DB 083h,0FEh,024h ; 00002873 cmp esi, 0x24
    DB 07Ch,0D2h ; 00002876 jl 0x284a
    DB 033h,0C0h ; 00002878 xor eax, eax
    DB 040h ; 0000287A inc eax
    DB 05Fh ; 0000287B pop edi
    DB 05Eh ; 0000287C pop esi
    DB 0C3h ; 0000287D ret
    DB 083h,024h,0F5h,0C0h,091h,000h,010h,000h ; 0000287E and dword ptr [esi*8 + 0x100091c0], 0
    DB 033h,0C0h ; 00002886 xor eax, eax
    DB 0EBh,0F1h ; 00002888 jmp 0x287b
    DB 053h ; 0000288A push ebx
    DB 08Bh,01Dh,070h,070h,000h,010h ; 0000288B mov ebx, dword ptr [0x10007070]
    DB 056h ; 00002891 push esi
    DB 0BEh,0C0h,091h,000h,010h ; 00002892 mov esi, 0x100091c0
    DB 057h ; 00002897 push edi
    DB 08Bh,03Eh ; 00002898 mov edi, dword ptr [esi]
    DB 085h,0FFh ; 0000289A test edi, edi
    DB 074h,013h ; 0000289C je 0x28b1
    DB 083h,07Eh,004h,001h ; 0000289E cmp dword ptr [esi + 4], 1
    DB 074h,00Dh ; 000028A2 je 0x28b1
    DB 057h ; 000028A4 push edi
    DB 0FFh,0D3h ; 000028A5 call ebx
    DB 057h ; 000028A7 push edi
    DB 0E8h,0ECh,0F1h,0FFh,0FFh ; 000028A8 call 0x1a99
    DB 083h,026h,000h ; 000028AD and dword ptr [esi], 0
    DB 059h ; 000028B0 pop ecx
    DB 083h,0C6h,008h ; 000028B1 add esi, 8
    DB 081h,0FEh,0E0h,092h,000h,010h ; 000028B4 cmp esi, 0x100092e0
    DB 07Ch,0DCh ; 000028BA jl 0x2898
    DB 0BEh,0C0h,091h,000h,010h ; 000028BC mov esi, 0x100091c0
    DB 05Fh ; 000028C1 pop edi
    DB 08Bh,006h ; 000028C2 mov eax, dword ptr [esi]
    DB 085h,0C0h ; 000028C4 test eax, eax
    DB 074h,009h ; 000028C6 je 0x28d1
    DB 083h,07Eh,004h,001h ; 000028C8 cmp dword ptr [esi + 4], 1
    DB 075h,003h ; 000028CC jne 0x28d1
    DB 050h ; 000028CE push eax
    DB 0FFh,0D3h ; 000028CF call ebx
    DB 083h,0C6h,008h ; 000028D1 add esi, 8
    DB 081h,0FEh,0E0h,092h,000h,010h ; 000028D4 cmp esi, 0x100092e0
    DB 07Ch,0E6h ; 000028DA jl 0x28c2
    DB 05Eh ; 000028DC pop esi
    DB 05Bh ; 000028DD pop ebx
    DB 0C3h ; 000028DE ret
    DB 055h ; 000028DF push ebp
    DB 08Bh,0ECh ; 000028E0 mov ebp, esp
    DB 08Bh,045h,008h ; 000028E2 mov eax, dword ptr [ebp + 8]
    DB 0FFh,034h,0C5h,0C0h,091h,000h,010h ; 000028E5 push dword ptr [eax*8 + 0x100091c0]
    DB 0FFh,015h,09Ch,070h,000h,010h ; 000028EC call dword ptr [0x1000709c]
    DB 05Dh ; 000028F2 pop ebp
    DB 0C3h ; 000028F3 ret
    DB 06Ah,008h ; 000028F4 push 8
    DB 068h,098h,076h,000h,010h ; 000028F6 push 0x10007698
    DB 0E8h,03Ch,0FCh,0FFh,0FFh ; 000028FB call 0x253c
    DB 08Bh,075h,008h ; 00002900 mov esi, dword ptr [ebp + 8]
    DB 08Dh,034h,0F5h,0C0h,091h,000h,010h ; 00002903 lea esi, [esi*8 + 0x100091c0]
    DB 033h,0DBh ; 0000290A xor ebx, ebx
    DB 039h,01Eh ; 0000290C cmp dword ptr [esi], ebx
    DB 075h,072h ; 0000290E jne 0x2982
    DB 06Ah,018h ; 00002910 push 0x18
    DB 0E8h,03Bh,015h,000h,000h ; 00002912 call 0x3e52
    DB 059h ; 00002917 pop ecx
    DB 08Bh,0F8h ; 00002918 mov edi, eax
    DB 03Bh,0FBh ; 0000291A cmp edi, ebx
    DB 075h,00Dh ; 0000291C jne 0x292b
    DB 0E8h,090h,01Fh,000h,000h ; 0000291E call 0x48b3
    DB 0C7h,000h,00Ch,000h,000h,000h ; 00002923 mov dword ptr [eax], 0xc
    DB 0EBh,03Fh ; 00002929 jmp 0x296a
    DB 06Ah,00Ah ; 0000292B push 0xa
    DB 0E8h,062h,000h,000h,000h ; 0000292D call 0x2994
    DB 059h ; 00002932 pop ecx
    DB 089h,05Dh,0FCh ; 00002933 mov dword ptr [ebp - 4], ebx
    DB 039h,01Eh ; 00002936 cmp dword ptr [esi], ebx
    DB 075h,038h ; 00002938 jne 0x2972
    DB 068h,0A0h,00Fh,000h,000h ; 0000293A push 0xfa0
    DB 057h ; 0000293F push edi
    DB 0E8h,0DBh,013h,000h,000h ; 00002940 call 0x3d20
    DB 059h ; 00002945 pop ecx
    DB 059h ; 00002946 pop ecx
    DB 085h,0C0h ; 00002947 test eax, eax
    DB 075h,023h ; 00002949 jne 0x296e
    DB 057h ; 0000294B push edi
    DB 0E8h,048h,0F1h,0FFh,0FFh ; 0000294C call 0x1a99
    DB 0E8h,05Dh,01Fh,000h,000h ; 00002951 call 0x48b3
    DB 0C7h,000h,00Ch,000h,000h,000h ; 00002956 mov dword ptr [eax], 0xc
    DB 06Ah,0FFh ; 0000295C push -1
    DB 08Dh,045h,0F0h ; 0000295E lea eax, [ebp - 0x10]
    DB 050h ; 00002961 push eax
    DB 0E8h,01Bh,01Ah,000h,000h ; 00002962 call 0x4382
    DB 083h,0C4h,00Ch ; 00002967 add esp, 0xc
    DB 033h,0C0h ; 0000296A xor eax, eax
    DB 0EBh,017h ; 0000296C jmp 0x2985
    DB 089h,03Eh ; 0000296E mov dword ptr [esi], edi
    DB 0EBh,007h ; 00002970 jmp 0x2979
    DB 057h ; 00002972 push edi
    DB 0E8h,021h,0F1h,0FFh,0FFh ; 00002973 call 0x1a99
    DB 059h ; 00002978 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00002979 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 0000297D call 0x298b
    DB 033h,0C0h ; 00002982 xor eax, eax
    DB 040h ; 00002984 inc eax
    DB 0E8h,0EDh,0FBh,0FFh,0FFh ; 00002985 call 0x2577
    DB 0C3h ; 0000298A ret
    DB 06Ah,00Ah ; 0000298B push 0xa
    DB 0E8h,04Dh,0FFh,0FFh,0FFh ; 0000298D call 0x28df
    DB 059h ; 00002992 pop ecx
    DB 0C3h ; 00002993 ret
    DB 055h ; 00002994 push ebp
    DB 08Bh,0ECh ; 00002995 mov ebp, esp
    DB 08Bh,045h,008h ; 00002997 mov eax, dword ptr [ebp + 8]
    DB 056h ; 0000299A push esi
    DB 08Dh,034h,0C5h,0C0h,091h,000h,010h ; 0000299B lea esi, [eax*8 + 0x100091c0]
    DB 083h,03Eh,000h ; 000029A2 cmp dword ptr [esi], 0
    DB 075h,013h ; 000029A5 jne 0x29ba
    DB 050h ; 000029A7 push eax
    DB 0E8h,047h,0FFh,0FFh,0FFh ; 000029A8 call 0x28f4
    DB 085h,0C0h ; 000029AD test eax, eax
    DB 059h ; 000029AF pop ecx
    DB 075h,008h ; 000029B0 jne 0x29ba
    DB 06Ah,011h ; 000029B2 push 0x11
    DB 0E8h,0F7h,0EBh,0FFh,0FFh ; 000029B4 call 0x15b0
    DB 059h ; 000029B9 pop ecx
    DB 0FFh,036h ; 000029BA push dword ptr [esi]
    DB 0FFh,015h,0A0h,070h,000h,010h ; 000029BC call dword ptr [0x100070a0]
    DB 05Eh ; 000029C2 pop esi
    DB 05Dh ; 000029C3 pop ebp
    DB 0C3h ; 000029C4 ret
    DB 056h ; 000029C5 push esi
    DB 0FFh,035h,048h,0A9h,000h,010h ; 000029C6 push dword ptr [0x1000a948]
    DB 0E8h,098h,020h,000h,000h ; 000029CC call 0x4a69
    DB 059h ; 000029D1 pop ecx
    DB 08Bh,00Dh,044h,0A9h,000h,010h ; 000029D2 mov ecx, dword ptr [0x1000a944]
    DB 08Bh,0F0h ; 000029D8 mov esi, eax
    DB 0A1h,048h,0A9h,000h,010h ; 000029DA mov eax, dword ptr [0x1000a948]
    DB 08Bh,0D1h ; 000029DF mov edx, ecx
    DB 02Bh,0D0h ; 000029E1 sub edx, eax
    DB 083h,0C2h,004h ; 000029E3 add edx, 4
    DB 03Bh,0F2h ; 000029E6 cmp esi, edx
    DB 073h,04Eh ; 000029E8 jae 0x2a38
    DB 0B9h,000h,008h,000h,000h ; 000029EA mov ecx, 0x800
    DB 03Bh,0F1h ; 000029EF cmp esi, ecx
    DB 073h,002h ; 000029F1 jae 0x29f5
    DB 08Bh,0CEh ; 000029F3 mov ecx, esi
    DB 003h,0CEh ; 000029F5 add ecx, esi
    DB 051h ; 000029F7 push ecx
    DB 050h ; 000029F8 push eax
    DB 0E8h,0BEh,01Eh,000h,000h ; 000029F9 call 0x48bc
    DB 085h,0C0h ; 000029FE test eax, eax
    DB 059h ; 00002A00 pop ecx
    DB 059h ; 00002A01 pop ecx
    DB 075h,017h ; 00002A02 jne 0x2a1b
    DB 083h,0C6h,010h ; 00002A04 add esi, 0x10
    DB 056h ; 00002A07 push esi
    DB 0FFh,035h,048h,0A9h,000h,010h ; 00002A08 push dword ptr [0x1000a948]
    DB 0E8h,0A9h,01Eh,000h,000h ; 00002A0E call 0x48bc
    DB 085h,0C0h ; 00002A13 test eax, eax
    DB 059h ; 00002A15 pop ecx
    DB 059h ; 00002A16 pop ecx
    DB 075h,002h ; 00002A17 jne 0x2a1b
    DB 05Eh ; 00002A19 pop esi
    DB 0C3h ; 00002A1A ret
    DB 08Bh,00Dh,044h,0A9h,000h,010h ; 00002A1B mov ecx, dword ptr [0x1000a944]
    DB 02Bh,00Dh,048h,0A9h,000h,010h ; 00002A21 sub ecx, dword ptr [0x1000a948]
    DB 0A3h,048h,0A9h,000h,010h ; 00002A27 mov dword ptr [0x1000a948], eax
    DB 0C1h,0F9h,002h ; 00002A2C sar ecx, 2
    DB 08Dh,00Ch,088h ; 00002A2F lea ecx, [eax + ecx*4]
    DB 089h,00Dh,044h,0A9h,000h,010h ; 00002A32 mov dword ptr [0x1000a944], ecx
    DB 089h,039h ; 00002A38 mov dword ptr [ecx], edi
    DB 083h,005h,044h,0A9h,000h,010h,004h ; 00002A3A add dword ptr [0x1000a944], 4
    DB 08Bh,0C7h ; 00002A41 mov eax, edi
    DB 05Eh ; 00002A43 pop esi
    DB 0C3h ; 00002A44 ret
    DB 068h,080h,000h,000h,000h ; 00002A45 push 0x80
    DB 0E8h,003h,014h,000h,000h ; 00002A4A call 0x3e52
    DB 085h,0C0h ; 00002A4F test eax, eax
    DB 059h ; 00002A51 pop ecx
    DB 0A3h,048h,0A9h,000h,010h ; 00002A52 mov dword ptr [0x1000a948], eax
    DB 075h,004h ; 00002A57 jne 0x2a5d
    DB 06Ah,018h ; 00002A59 push 0x18
    DB 058h ; 00002A5B pop eax
    DB 0C3h ; 00002A5C ret
    DB 083h,020h,000h ; 00002A5D and dword ptr [eax], 0
    DB 0A1h,048h,0A9h,000h,010h ; 00002A60 mov eax, dword ptr [0x1000a948]
    DB 0A3h,044h,0A9h,000h,010h ; 00002A65 mov dword ptr [0x1000a944], eax
    DB 033h,0C0h ; 00002A6A xor eax, eax
    DB 0C3h ; 00002A6C ret
    DB 06Ah,00Ch ; 00002A6D push 0xc
    DB 068h,0A8h,076h,000h,010h ; 00002A6F push 0x100076a8
    DB 0E8h,0C3h,0FAh,0FFh,0FFh ; 00002A74 call 0x253c
    DB 0E8h,095h,0EBh,0FFh,0FFh ; 00002A79 call 0x1613
    DB 083h,065h,0FCh,000h ; 00002A7E and dword ptr [ebp - 4], 0
    DB 08Bh,07Dh,008h ; 00002A82 mov edi, dword ptr [ebp + 8]
    DB 0E8h,03Bh,0FFh,0FFh,0FFh ; 00002A85 call 0x29c5
    DB 089h,045h,0E4h ; 00002A8A mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00002A8D or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 00002A91 call 0x2a9f
    DB 08Bh,045h,0E4h ; 00002A96 mov eax, dword ptr [ebp - 0x1c]
    DB 0E8h,0D9h,0FAh,0FFh,0FFh ; 00002A99 call 0x2577
    DB 0C3h ; 00002A9E ret
    DB 0E8h,078h,0EBh,0FFh,0FFh ; 00002A9F call 0x161c
    DB 0C3h ; 00002AA4 ret
    DB 0FFh,074h,024h,004h ; 00002AA5 push dword ptr [esp + 4]
    DB 0E8h,0BFh,0FFh,0FFh,0FFh ; 00002AA9 call 0x2a6d
    DB 0F7h,0D8h ; 00002AAE neg eax
    DB 01Bh,0C0h ; 00002AB0 sbb eax, eax
    DB 0F7h,0D8h ; 00002AB2 neg eax
    DB 059h ; 00002AB4 pop ecx
    DB 048h ; 00002AB5 dec eax
    DB 0C3h ; 00002AB6 ret
    DB 056h ; 00002AB7 push esi
    DB 08Bh,074h,024h,008h ; 00002AB8 mov esi, dword ptr [esp + 8]
    DB 08Bh,046h,03Ch ; 00002ABC mov eax, dword ptr [esi + 0x3c]
    DB 057h ; 00002ABF push edi
    DB 033h,0FFh ; 00002AC0 xor edi, edi
    DB 03Bh,005h,078h,0A4h,000h,010h ; 00002AC2 cmp eax, dword ptr [0x1000a478]
    DB 074h,063h ; 00002AC8 je 0x2b2d
    DB 03Bh,0C7h ; 00002ACA cmp eax, edi
    DB 074h,05Fh ; 00002ACC je 0x2b2d
    DB 08Bh,046h,02Ch ; 00002ACE mov eax, dword ptr [esi + 0x2c]
    DB 039h,038h ; 00002AD1 cmp dword ptr [eax], edi
    DB 075h,058h ; 00002AD3 jne 0x2b2d
    DB 08Bh,046h,034h ; 00002AD5 mov eax, dword ptr [esi + 0x34]
    DB 03Bh,0C7h ; 00002AD8 cmp eax, edi
    DB 074h,01Ch ; 00002ADA je 0x2af8
    DB 039h,038h ; 00002ADC cmp dword ptr [eax], edi
    DB 075h,018h ; 00002ADE jne 0x2af8
    DB 03Bh,005h,0C0h,0A5h,000h,010h ; 00002AE0 cmp eax, dword ptr [0x1000a5c0]
    DB 074h,010h ; 00002AE6 je 0x2af8
    DB 050h ; 00002AE8 push eax
    DB 0E8h,0ABh,0EFh,0FFh,0FFh ; 00002AE9 call 0x1a99
    DB 0FFh,076h,03Ch ; 00002AEE push dword ptr [esi + 0x3c]
    DB 0E8h,0D8h,021h,000h,000h ; 00002AF1 call 0x4cce
    DB 059h ; 00002AF6 pop ecx
    DB 059h ; 00002AF7 pop ecx
    DB 08Bh,046h,030h ; 00002AF8 mov eax, dword ptr [esi + 0x30]
    DB 03Bh,0C7h ; 00002AFB cmp eax, edi
    DB 074h,01Ch ; 00002AFD je 0x2b1b
    DB 039h,038h ; 00002AFF cmp dword ptr [eax], edi
    DB 075h,018h ; 00002B01 jne 0x2b1b
    DB 03Bh,005h,0C4h,0A5h,000h,010h ; 00002B03 cmp eax, dword ptr [0x1000a5c4]
    DB 074h,010h ; 00002B09 je 0x2b1b
    DB 050h ; 00002B0B push eax
    DB 0E8h,088h,0EFh,0FFh,0FFh ; 00002B0C call 0x1a99
    DB 0FFh,076h,03Ch ; 00002B11 push dword ptr [esi + 0x3c]
    DB 0E8h,056h,021h,000h,000h ; 00002B14 call 0x4c6f
    DB 059h ; 00002B19 pop ecx
    DB 059h ; 00002B1A pop ecx
    DB 0FFh,076h,02Ch ; 00002B1B push dword ptr [esi + 0x2c]
    DB 0E8h,076h,0EFh,0FFh,0FFh ; 00002B1E call 0x1a99
    DB 0FFh,076h,03Ch ; 00002B23 push dword ptr [esi + 0x3c]
    DB 0E8h,06Eh,0EFh,0FFh,0FFh ; 00002B26 call 0x1a99
    DB 059h ; 00002B2B pop ecx
    DB 059h ; 00002B2C pop ecx
    DB 08Bh,046h,040h ; 00002B2D mov eax, dword ptr [esi + 0x40]
    DB 03Bh,005h,0BCh,0A5h,000h,010h ; 00002B30 cmp eax, dword ptr [0x1000a5bc]
    DB 074h,01Eh ; 00002B36 je 0x2b56
    DB 03Bh,0C7h ; 00002B38 cmp eax, edi
    DB 074h,01Ah ; 00002B3A je 0x2b56
    DB 039h,038h ; 00002B3C cmp dword ptr [eax], edi
    DB 075h,016h ; 00002B3E jne 0x2b56
    DB 050h ; 00002B40 push eax
    DB 0E8h,053h,0EFh,0FFh,0FFh ; 00002B41 call 0x1a99
    DB 08Bh,046h,044h ; 00002B46 mov eax, dword ptr [esi + 0x44]
    DB 02Dh,0FEh,000h,000h,000h ; 00002B49 sub eax, 0xfe
    DB 050h ; 00002B4E push eax
    DB 0E8h,045h,0EFh,0FFh,0FFh ; 00002B4F call 0x1a99
    DB 059h ; 00002B54 pop ecx
    DB 059h ; 00002B55 pop ecx
    DB 08Bh,046h,050h ; 00002B56 mov eax, dword ptr [esi + 0x50]
    DB 03Bh,005h,074h,0A4h,000h,010h ; 00002B59 cmp eax, dword ptr [0x1000a474]
    DB 074h,01Ch ; 00002B5F je 0x2b7d
    DB 03Bh,0C7h ; 00002B61 cmp eax, edi
    DB 074h,018h ; 00002B63 je 0x2b7d
    DB 039h,0B8h,0B4h,000h,000h,000h ; 00002B65 cmp dword ptr [eax + 0xb4], edi
    DB 075h,010h ; 00002B6B jne 0x2b7d
    DB 050h ; 00002B6D push eax
    DB 0E8h,06Ch,01Fh,000h,000h ; 00002B6E call 0x4adf
    DB 0FFh,076h,050h ; 00002B73 push dword ptr [esi + 0x50]
    DB 0E8h,01Eh,0EFh,0FFh,0FFh ; 00002B76 call 0x1a99
    DB 059h ; 00002B7B pop ecx
    DB 059h ; 00002B7C pop ecx
    DB 056h ; 00002B7D push esi
    DB 0E8h,016h,0EFh,0FFh,0FFh ; 00002B7E call 0x1a99
    DB 059h ; 00002B83 pop ecx
    DB 05Fh ; 00002B84 pop edi
    DB 05Eh ; 00002B85 pop esi
    DB 0C3h ; 00002B86 ret
    DB 056h ; 00002B87 push esi
    DB 0E8h,036h,0ECh,0FFh,0FFh ; 00002B88 call 0x17c3
    DB 08Bh,0F0h ; 00002B8D mov esi, eax
    DB 08Bh,04Eh,064h ; 00002B8F mov ecx, dword ptr [esi + 0x64]
    DB 03Bh,00Dh,03Ch,093h,000h,010h ; 00002B92 cmp ecx, dword ptr [0x1000933c]
    DB 00Fh,084h,0A5h,000h,000h,000h ; 00002B98 je 0x2c43
    DB 033h,0D2h ; 00002B9E xor edx, edx
    DB 03Bh,0CAh ; 00002BA0 cmp ecx, edx
    DB 074h,02Fh ; 00002BA2 je 0x2bd3
    DB 08Bh,041h,02Ch ; 00002BA4 mov eax, dword ptr [ecx + 0x2c]
    DB 0FFh,009h ; 00002BA7 dec dword ptr [ecx]
    DB 03Bh,0C2h ; 00002BA9 cmp eax, edx
    DB 074h,002h ; 00002BAB je 0x2baf
    DB 0FFh,008h ; 00002BAD dec dword ptr [eax]
    DB 08Bh,041h,034h ; 00002BAF mov eax, dword ptr [ecx + 0x34]
    DB 03Bh,0C2h ; 00002BB2 cmp eax, edx
    DB 074h,002h ; 00002BB4 je 0x2bb8
    DB 0FFh,008h ; 00002BB6 dec dword ptr [eax]
    DB 08Bh,041h,030h ; 00002BB8 mov eax, dword ptr [ecx + 0x30]
    DB 03Bh,0C2h ; 00002BBB cmp eax, edx
    DB 074h,002h ; 00002BBD je 0x2bc1
    DB 0FFh,008h ; 00002BBF dec dword ptr [eax]
    DB 08Bh,041h,040h ; 00002BC1 mov eax, dword ptr [ecx + 0x40]
    DB 03Bh,0C2h ; 00002BC4 cmp eax, edx
    DB 074h,002h ; 00002BC6 je 0x2bca
    DB 0FFh,008h ; 00002BC8 dec dword ptr [eax]
    DB 08Bh,041h,04Ch ; 00002BCA mov eax, dword ptr [ecx + 0x4c]
    DB 0FFh,088h,0B4h,000h,000h,000h ; 00002BCD dec dword ptr [eax + 0xb4]
    DB 0A1h,03Ch,093h,000h,010h ; 00002BD3 mov eax, dword ptr [0x1000933c]
    DB 089h,046h,064h ; 00002BD8 mov dword ptr [esi + 0x64], eax
    DB 0A1h,03Ch,093h,000h,010h ; 00002BDB mov eax, dword ptr [0x1000933c]
    DB 0FFh,000h ; 00002BE0 inc dword ptr [eax]
    DB 0A1h,03Ch,093h,000h,010h ; 00002BE2 mov eax, dword ptr [0x1000933c]
    DB 039h,050h,02Ch ; 00002BE7 cmp dword ptr [eax + 0x2c], edx
    DB 074h,00Ah ; 00002BEA je 0x2bf6
    DB 08Bh,040h,02Ch ; 00002BEC mov eax, dword ptr [eax + 0x2c]
    DB 0FFh,000h ; 00002BEF inc dword ptr [eax]
    DB 0A1h,03Ch,093h,000h,010h ; 00002BF1 mov eax, dword ptr [0x1000933c]
    DB 039h,050h,034h ; 00002BF6 cmp dword ptr [eax + 0x34], edx
    DB 074h,00Ah ; 00002BF9 je 0x2c05
    DB 08Bh,040h,034h ; 00002BFB mov eax, dword ptr [eax + 0x34]
    DB 0FFh,000h ; 00002BFE inc dword ptr [eax]
    DB 0A1h,03Ch,093h,000h,010h ; 00002C00 mov eax, dword ptr [0x1000933c]
    DB 039h,050h,030h ; 00002C05 cmp dword ptr [eax + 0x30], edx
    DB 074h,00Ah ; 00002C08 je 0x2c14
    DB 08Bh,040h,030h ; 00002C0A mov eax, dword ptr [eax + 0x30]
    DB 0FFh,000h ; 00002C0D inc dword ptr [eax]
    DB 0A1h,03Ch,093h,000h,010h ; 00002C0F mov eax, dword ptr [0x1000933c]
    DB 039h,050h,040h ; 00002C14 cmp dword ptr [eax + 0x40], edx
    DB 074h,00Ah ; 00002C17 je 0x2c23
    DB 08Bh,040h,040h ; 00002C19 mov eax, dword ptr [eax + 0x40]
    DB 0FFh,000h ; 00002C1C inc dword ptr [eax]
    DB 0A1h,03Ch,093h,000h,010h ; 00002C1E mov eax, dword ptr [0x1000933c]
    DB 08Bh,040h,04Ch ; 00002C23 mov eax, dword ptr [eax + 0x4c]
    DB 0FFh,080h,0B4h,000h,000h,000h ; 00002C26 inc dword ptr [eax + 0xb4]
    DB 03Bh,0CAh ; 00002C2C cmp ecx, edx
    DB 074h,013h ; 00002C2E je 0x2c43
    DB 039h,011h ; 00002C30 cmp dword ptr [ecx], edx
    DB 075h,00Fh ; 00002C32 jne 0x2c43
    DB 081h,0F9h,0E8h,092h,000h,010h ; 00002C34 cmp ecx, 0x100092e8
    DB 074h,007h ; 00002C3A je 0x2c43
    DB 051h ; 00002C3C push ecx
    DB 0E8h,075h,0FEh,0FFh,0FFh ; 00002C3D call 0x2ab7
    DB 059h ; 00002C42 pop ecx
    DB 08Bh,046h,064h ; 00002C43 mov eax, dword ptr [esi + 0x64]
    DB 05Eh ; 00002C46 pop esi
    DB 0C3h ; 00002C47 ret
    DB 06Ah,00Ch ; 00002C48 push 0xc
    DB 068h,038h,078h,000h,010h ; 00002C4A push 0x10007838
    DB 0E8h,0E8h,0F8h,0FFh,0FFh ; 00002C4F call 0x253c
    DB 06Ah,00Ch ; 00002C54 push 0xc
    DB 0E8h,039h,0FDh,0FFh,0FFh ; 00002C56 call 0x2994
    DB 059h ; 00002C5B pop ecx
    DB 083h,065h,0FCh,000h ; 00002C5C and dword ptr [ebp - 4], 0
    DB 0E8h,022h,0FFh,0FFh,0FFh ; 00002C60 call 0x2b87
    DB 089h,045h,0E4h ; 00002C65 mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00002C68 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 00002C6C call 0x2c7a
    DB 08Bh,045h,0E4h ; 00002C71 mov eax, dword ptr [ebp - 0x1c]
    DB 0E8h,0FEh,0F8h,0FFh,0FFh ; 00002C74 call 0x2577
    DB 0C3h ; 00002C79 ret
    DB 06Ah,00Ch ; 00002C7A push 0xc
    DB 0E8h,05Eh,0FCh,0FFh,0FFh ; 00002C7C call 0x28df
    DB 059h ; 00002C81 pop ecx
    DB 0C3h ; 00002C82 ret
    DB 02Dh,0A4h,003h,000h,000h ; 00002C83 sub eax, 0x3a4
    DB 074h,022h ; 00002C88 je 0x2cac
    DB 083h,0E8h,004h ; 00002C8A sub eax, 4
    DB 074h,017h ; 00002C8D je 0x2ca6
    DB 083h,0E8h,00Dh ; 00002C8F sub eax, 0xd
    DB 074h,00Ch ; 00002C92 je 0x2ca0
    DB 048h ; 00002C94 dec eax
    DB 074h,003h ; 00002C95 je 0x2c9a
    DB 033h,0C0h ; 00002C97 xor eax, eax
    DB 0C3h ; 00002C99 ret
    DB 0B8h,004h,004h,000h,000h ; 00002C9A mov eax, 0x404
    DB 0C3h ; 00002C9F ret
    DB 0B8h,012h,004h,000h,000h ; 00002CA0 mov eax, 0x412
    DB 0C3h ; 00002CA5 ret
    DB 0B8h,004h,008h,000h,000h ; 00002CA6 mov eax, 0x804
    DB 0C3h ; 00002CAB ret
    DB 0B8h,011h,004h,000h,000h ; 00002CAC mov eax, 0x411
    DB 0C3h ; 00002CB1 ret
    DB 057h ; 00002CB2 push edi
    DB 06Ah,040h ; 00002CB3 push 0x40
    DB 033h,0C0h ; 00002CB5 xor eax, eax
    DB 059h ; 00002CB7 pop ecx
    DB 0BFh,000h,0A6h,000h,010h ; 00002CB8 mov edi, 0x1000a600
    DB 0F3h,0ABh ; 00002CBD rep stosd dword ptr es:[edi], eax
    DB 0AAh ; 00002CBF stosb byte ptr es:[edi], al
    DB 033h,0C0h ; 00002CC0 xor eax, eax
    DB 0A3h,004h,0A7h,000h,010h ; 00002CC2 mov dword ptr [0x1000a704], eax
    DB 0A3h,0ECh,0A5h,000h,010h ; 00002CC7 mov dword ptr [0x1000a5ec], eax
    DB 0A3h,0E4h,0A5h,000h,010h ; 00002CCC mov dword ptr [0x1000a5e4], eax
    DB 0BFh,010h,0A7h,000h,010h ; 00002CD1 mov edi, 0x1000a710
    DB 0ABh ; 00002CD6 stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002CD7 stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002CD8 stosd dword ptr es:[edi], eax
    DB 05Fh ; 00002CD9 pop edi
    DB 0C3h ; 00002CDA ret
    DB 055h ; 00002CDB push ebp
    DB 08Bh,0ECh ; 00002CDC mov ebp, esp
    DB 081h,0ECh,018h,005h,000h,000h ; 00002CDE sub esp, 0x518
    DB 0A1h,080h,095h,000h,010h ; 00002CE4 mov eax, dword ptr [0x10009580]
    DB 089h,045h,0FCh ; 00002CE9 mov dword ptr [ebp - 4], eax
    DB 056h ; 00002CEC push esi
    DB 08Dh,045h,0E8h ; 00002CED lea eax, [ebp - 0x18]
    DB 050h ; 00002CF0 push eax
    DB 0FFh,035h,004h,0A7h,000h,010h ; 00002CF1 push dword ptr [0x1000a704]
    DB 0FFh,015h,0ACh,070h,000h,010h ; 00002CF7 call dword ptr [0x100070ac]
    DB 083h,0F8h,001h ; 00002CFD cmp eax, 1
    DB 0BEh,000h,001h,000h,000h ; 00002D00 mov esi, 0x100
    DB 00Fh,085h,00Dh,001h,000h,000h ; 00002D05 jne 0x2e18
    DB 033h,0C0h ; 00002D0B xor eax, eax
    DB 088h,084h,005h,0E8h,0FEh,0FFh,0FFh ; 00002D0D mov byte ptr [ebp + eax - 0x118], al
    DB 040h ; 00002D14 inc eax
    DB 03Bh,0C6h ; 00002D15 cmp eax, esi
    DB 072h,0F4h ; 00002D17 jb 0x2d0d
    DB 08Ah,045h,0EEh ; 00002D19 mov al, byte ptr [ebp - 0x12]
    DB 084h,0C0h ; 00002D1C test al, al
    DB 0C6h,085h,0E8h,0FEh,0FFh,0FFh,020h ; 00002D1E mov byte ptr [ebp - 0x118], 0x20
    DB 074h,036h ; 00002D25 je 0x2d5d
    DB 053h ; 00002D27 push ebx
    DB 08Dh,055h,0EFh ; 00002D28 lea edx, [ebp - 0x11]
    DB 057h ; 00002D2B push edi
    DB 00Fh,0B6h,00Ah ; 00002D2C movzx ecx, byte ptr [edx]
    DB 00Fh,0B6h,0C0h ; 00002D2F movzx eax, al
    DB 03Bh,0C1h ; 00002D32 cmp eax, ecx
    DB 077h,01Dh ; 00002D34 ja 0x2d53
    DB 02Bh,0C8h ; 00002D36 sub ecx, eax
    DB 041h ; 00002D38 inc ecx
    DB 08Bh,0D9h ; 00002D39 mov ebx, ecx
    DB 0C1h,0E9h,002h ; 00002D3B shr ecx, 2
    DB 08Dh,0BCh,005h,0E8h,0FEh,0FFh,0FFh ; 00002D3E lea edi, [ebp + eax - 0x118]
    DB 0B8h,020h,020h,020h,020h ; 00002D45 mov eax, 0x20202020
    DB 0F3h,0ABh ; 00002D4A rep stosd dword ptr es:[edi], eax
    DB 08Bh,0CBh ; 00002D4C mov ecx, ebx
    DB 083h,0E1h,003h ; 00002D4E and ecx, 3
    DB 0F3h,0AAh ; 00002D51 rep stosb byte ptr es:[edi], al
    DB 042h ; 00002D53 inc edx
    DB 08Ah,002h ; 00002D54 mov al, byte ptr [edx]
    DB 042h ; 00002D56 inc edx
    DB 084h,0C0h ; 00002D57 test al, al
    DB 075h,0D1h ; 00002D59 jne 0x2d2c
    DB 05Fh ; 00002D5B pop edi
    DB 05Bh ; 00002D5C pop ebx
    DB 06Ah,000h ; 00002D5D push 0
    DB 0FFh,035h,0E4h,0A5h,000h,010h ; 00002D5F push dword ptr [0x1000a5e4]
    DB 08Dh,085h,0E8h,0FAh,0FFh,0FFh ; 00002D65 lea eax, [ebp - 0x518]
    DB 0FFh,035h,004h,0A7h,000h,010h ; 00002D6B push dword ptr [0x1000a704]
    DB 050h ; 00002D71 push eax
    DB 056h ; 00002D72 push esi
    DB 08Dh,085h,0E8h,0FEh,0FFh,0FFh ; 00002D73 lea eax, [ebp - 0x118]
    DB 050h ; 00002D79 push eax
    DB 06Ah,001h ; 00002D7A push 1
    DB 0E8h,0C7h,021h,000h,000h ; 00002D7C call 0x4f48
    DB 06Ah,000h ; 00002D81 push 0
    DB 0FFh,035h,004h,0A7h,000h,010h ; 00002D83 push dword ptr [0x1000a704]
    DB 08Dh,085h,0E8h,0FDh,0FFh,0FFh ; 00002D89 lea eax, [ebp - 0x218]
    DB 056h ; 00002D8F push esi
    DB 050h ; 00002D90 push eax
    DB 056h ; 00002D91 push esi
    DB 08Dh,085h,0E8h,0FEh,0FFh,0FFh ; 00002D92 lea eax, [ebp - 0x118]
    DB 050h ; 00002D98 push eax
    DB 056h ; 00002D99 push esi
    DB 0FFh,035h,0E4h,0A5h,000h,010h ; 00002D9A push dword ptr [0x1000a5e4]
    DB 0E8h,0EBh,023h,000h,000h ; 00002DA0 call 0x5190
    DB 06Ah,000h ; 00002DA5 push 0
    DB 0FFh,035h,004h,0A7h,000h,010h ; 00002DA7 push dword ptr [0x1000a704]
    DB 08Dh,085h,0E8h,0FCh,0FFh,0FFh ; 00002DAD lea eax, [ebp - 0x318]
    DB 056h ; 00002DB3 push esi
    DB 050h ; 00002DB4 push eax
    DB 056h ; 00002DB5 push esi
    DB 08Dh,085h,0E8h,0FEh,0FFh,0FFh ; 00002DB6 lea eax, [ebp - 0x118]
    DB 050h ; 00002DBC push eax
    DB 068h,000h,002h,000h,000h ; 00002DBD push 0x200
    DB 0FFh,035h,0E4h,0A5h,000h,010h ; 00002DC2 push dword ptr [0x1000a5e4]
    DB 0E8h,0C3h,023h,000h,000h ; 00002DC8 call 0x5190
    DB 083h,0C4h,05Ch ; 00002DCD add esp, 0x5c
    DB 033h,0C0h ; 00002DD0 xor eax, eax
    DB 066h,08Bh,08Ch,045h,0E8h,0FAh,0FFh,0FFh ; 00002DD2 mov cx, word ptr [ebp + eax*2 - 0x518]
    DB 0F6h,0C1h,001h ; 00002DDA test cl, 1
    DB 074h,016h ; 00002DDD je 0x2df5
    DB 080h,088h,001h,0A6h,000h,010h,010h ; 00002DDF or byte ptr [eax + 0x1000a601], 0x10
    DB 08Ah,08Ch,005h,0E8h,0FDh,0FFh,0FFh ; 00002DE6 mov cl, byte ptr [ebp + eax - 0x218]
    DB 088h,088h,020h,0A7h,000h,010h ; 00002DED mov byte ptr [eax + 0x1000a720], cl
    DB 0EBh,01Ch ; 00002DF3 jmp 0x2e11
    DB 0F6h,0C1h,002h ; 00002DF5 test cl, 2
    DB 074h,010h ; 00002DF8 je 0x2e0a
    DB 080h,088h,001h,0A6h,000h,010h,020h ; 00002DFA or byte ptr [eax + 0x1000a601], 0x20
    DB 08Ah,08Ch,005h,0E8h,0FCh,0FFh,0FFh ; 00002E01 mov cl, byte ptr [ebp + eax - 0x318]
    DB 0EBh,0E3h ; 00002E08 jmp 0x2ded
    DB 0C6h,080h,020h,0A7h,000h,010h,000h ; 00002E0A mov byte ptr [eax + 0x1000a720], 0
    DB 040h ; 00002E11 inc eax
    DB 03Bh,0C6h ; 00002E12 cmp eax, esi
    DB 072h,0BCh ; 00002E14 jb 0x2dd2
    DB 0EBh,044h ; 00002E16 jmp 0x2e5c
    DB 033h,0C0h ; 00002E18 xor eax, eax
    DB 083h,0F8h,041h ; 00002E1A cmp eax, 0x41
    DB 072h,019h ; 00002E1D jb 0x2e38
    DB 083h,0F8h,05Ah ; 00002E1F cmp eax, 0x5a
    DB 077h,014h ; 00002E22 ja 0x2e38
    DB 080h,088h,001h,0A6h,000h,010h,010h ; 00002E24 or byte ptr [eax + 0x1000a601], 0x10
    DB 08Ah,0C8h ; 00002E2B mov cl, al
    DB 080h,0C1h,020h ; 00002E2D add cl, 0x20
    DB 088h,088h,020h,0A7h,000h,010h ; 00002E30 mov byte ptr [eax + 0x1000a720], cl
    DB 0EBh,01Fh ; 00002E36 jmp 0x2e57
    DB 083h,0F8h,061h ; 00002E38 cmp eax, 0x61
    DB 072h,013h ; 00002E3B jb 0x2e50
    DB 083h,0F8h,07Ah ; 00002E3D cmp eax, 0x7a
    DB 077h,00Eh ; 00002E40 ja 0x2e50
    DB 080h,088h,001h,0A6h,000h,010h,020h ; 00002E42 or byte ptr [eax + 0x1000a601], 0x20
    DB 08Ah,0C8h ; 00002E49 mov cl, al
    DB 080h,0E9h,020h ; 00002E4B sub cl, 0x20
    DB 0EBh,0E0h ; 00002E4E jmp 0x2e30
    DB 0C6h,080h,020h,0A7h,000h,010h,000h ; 00002E50 mov byte ptr [eax + 0x1000a720], 0
    DB 040h ; 00002E57 inc eax
    DB 03Bh,0C6h ; 00002E58 cmp eax, esi
    DB 072h,0BEh ; 00002E5A jb 0x2e1a
    DB 08Bh,04Dh,0FCh ; 00002E5C mov ecx, dword ptr [ebp - 4]
    DB 05Eh ; 00002E5F pop esi
    DB 0E8h,040h,01Ah,000h,000h ; 00002E60 call 0x48a5
    DB 0C9h ; 00002E65 leave
    DB 0C3h ; 00002E66 ret
    DB 055h ; 00002E67 push ebp
    DB 08Bh,0ECh ; 00002E68 mov ebp, esp
    DB 083h,0ECh,01Ch ; 00002E6A sub esp, 0x1c
    DB 0A1h,080h,095h,000h,010h ; 00002E6D mov eax, dword ptr [0x10009580]
    DB 053h ; 00002E72 push ebx
    DB 056h ; 00002E73 push esi
    DB 08Bh,075h,008h ; 00002E74 mov esi, dword ptr [ebp + 8]
    DB 033h,0DBh ; 00002E77 xor ebx, ebx
    DB 03Bh,0F3h ; 00002E79 cmp esi, ebx
    DB 089h,045h,0FCh ; 00002E7B mov dword ptr [ebp - 4], eax
    DB 057h ; 00002E7E push edi
    DB 00Fh,084h,054h,001h,000h,000h ; 00002E7F je 0x2fd9
    DB 033h,0D2h ; 00002E85 xor edx, edx
    DB 033h,0C0h ; 00002E87 xor eax, eax
    DB 039h,0B0h,080h,094h,000h,010h ; 00002E89 cmp dword ptr [eax + 0x10009480], esi
    DB 074h,065h ; 00002E8F je 0x2ef6
    DB 083h,0C0h,030h ; 00002E91 add eax, 0x30
    DB 042h ; 00002E94 inc edx
    DB 03Dh,0F0h,000h,000h,000h ; 00002E95 cmp eax, 0xf0
    DB 072h,0EDh ; 00002E9A jb 0x2e89
    DB 08Dh,045h,0E8h ; 00002E9C lea eax, [ebp - 0x18]
    DB 050h ; 00002E9F push eax
    DB 056h ; 00002EA0 push esi
    DB 0FFh,015h,0ACh,070h,000h,010h ; 00002EA1 call dword ptr [0x100070ac]
    DB 083h,0F8h,001h ; 00002EA7 cmp eax, 1
    DB 00Fh,085h,021h,001h,000h,000h ; 00002EAA jne 0x2fd1
    DB 06Ah,040h ; 00002EB0 push 0x40
    DB 033h,0C0h ; 00002EB2 xor eax, eax
    DB 083h,07Dh,0E8h,001h ; 00002EB4 cmp dword ptr [ebp - 0x18], 1
    DB 059h ; 00002EB8 pop ecx
    DB 0BFh,000h,0A6h,000h,010h ; 00002EB9 mov edi, 0x1000a600
    DB 0F3h,0ABh ; 00002EBE rep stosd dword ptr es:[edi], eax
    DB 0AAh ; 00002EC0 stosb byte ptr es:[edi], al
    DB 089h,035h,004h,0A7h,000h,010h ; 00002EC1 mov dword ptr [0x1000a704], esi
    DB 089h,01Dh,0E4h,0A5h,000h,010h ; 00002EC7 mov dword ptr [0x1000a5e4], ebx
    DB 00Fh,086h,0ECh,000h,000h,000h ; 00002ECD jbe 0x2fbf
    DB 080h,07Dh,0EEh,000h ; 00002ED3 cmp byte ptr [ebp - 0x12], 0
    DB 00Fh,084h,0BAh,000h,000h,000h ; 00002ED7 je 0x2f97
    DB 08Dh,04Dh,0EFh ; 00002EDD lea ecx, [ebp - 0x11]
    DB 08Ah,011h ; 00002EE0 mov dl, byte ptr [ecx]
    DB 084h,0D2h ; 00002EE2 test dl, dl
    DB 00Fh,084h,0ADh,000h,000h,000h ; 00002EE4 je 0x2f97
    DB 00Fh,0B6h,041h,0FFh ; 00002EEA movzx eax, byte ptr [ecx - 1]
    DB 00Fh,0B6h,0D2h ; 00002EEE movzx edx, dl
    DB 0E9h,091h,000h,000h,000h ; 00002EF1 jmp 0x2f87
    DB 06Ah,040h ; 00002EF6 push 0x40
    DB 033h,0C0h ; 00002EF8 xor eax, eax
    DB 059h ; 00002EFA pop ecx
    DB 0BFh,000h,0A6h,000h,010h ; 00002EFB mov edi, 0x1000a600
    DB 0F3h,0ABh ; 00002F00 rep stosd dword ptr es:[edi], eax
    DB 08Dh,00Ch,052h ; 00002F02 lea ecx, [edx + edx*2]
    DB 0C1h,0E1h,004h ; 00002F05 shl ecx, 4
    DB 089h,05Dh,0E4h ; 00002F08 mov dword ptr [ebp - 0x1c], ebx
    DB 0AAh ; 00002F0B stosb byte ptr es:[edi], al
    DB 08Dh,099h,090h,094h,000h,010h ; 00002F0C lea ebx, [ecx + 0x10009490]
    DB 08Ah,003h ; 00002F12 mov al, byte ptr [ebx]
    DB 08Bh,0F3h ; 00002F14 mov esi, ebx
    DB 0EBh,029h ; 00002F16 jmp 0x2f41
    DB 08Ah,056h,001h ; 00002F18 mov dl, byte ptr [esi + 1]
    DB 084h,0D2h ; 00002F1B test dl, dl
    DB 074h,026h ; 00002F1D je 0x2f45
    DB 00Fh,0B6h,0C0h ; 00002F1F movzx eax, al
    DB 00Fh,0B6h,0FAh ; 00002F22 movzx edi, dl
    DB 03Bh,0C7h ; 00002F25 cmp eax, edi
    DB 077h,014h ; 00002F27 ja 0x2f3d
    DB 08Bh,055h,0E4h ; 00002F29 mov edx, dword ptr [ebp - 0x1c]
    DB 08Ah,092h,078h,094h,000h,010h ; 00002F2C mov dl, byte ptr [edx + 0x10009478]
    DB 008h,090h,001h,0A6h,000h,010h ; 00002F32 or byte ptr [eax + 0x1000a601], dl
    DB 040h ; 00002F38 inc eax
    DB 03Bh,0C7h ; 00002F39 cmp eax, edi
    DB 076h,0F5h ; 00002F3B jbe 0x2f32
    DB 046h ; 00002F3D inc esi
    DB 046h ; 00002F3E inc esi
    DB 08Ah,006h ; 00002F3F mov al, byte ptr [esi]
    DB 084h,0C0h ; 00002F41 test al, al
    DB 075h,0D3h ; 00002F43 jne 0x2f18
    DB 0FFh,045h,0E4h ; 00002F45 inc dword ptr [ebp - 0x1c]
    DB 083h,0C3h,008h ; 00002F48 add ebx, 8
    DB 083h,07Dh,0E4h,004h ; 00002F4B cmp dword ptr [ebp - 0x1c], 4
    DB 072h,0C1h ; 00002F4F jb 0x2f12
    DB 08Bh,045h,008h ; 00002F51 mov eax, dword ptr [ebp + 8]
    DB 0A3h,004h,0A7h,000h,010h ; 00002F54 mov dword ptr [0x1000a704], eax
    DB 0C7h,005h,0ECh,0A5h,000h,010h,001h,000h,000h,000h ; 00002F59 mov dword ptr [0x1000a5ec], 1
    DB 0E8h,01Bh,0FDh,0FFh,0FFh ; 00002F63 call 0x2c83
    DB 08Dh,089h,084h,094h,000h,010h ; 00002F68 lea ecx, [ecx + 0x10009484]
    DB 08Bh,0F1h ; 00002F6E mov esi, ecx
    DB 0BFh,010h,0A7h,000h,010h ; 00002F70 mov edi, 0x1000a710
    DB 0A5h ; 00002F75 movsd dword ptr es:[edi], dword ptr [esi]
    DB 0A5h ; 00002F76 movsd dword ptr es:[edi], dword ptr [esi]
    DB 0A3h,0E4h,0A5h,000h,010h ; 00002F77 mov dword ptr [0x1000a5e4], eax
    DB 0A5h ; 00002F7C movsd dword ptr es:[edi], dword ptr [esi]
    DB 0EBh,05Fh ; 00002F7D jmp 0x2fde
    DB 080h,088h,001h,0A6h,000h,010h,004h ; 00002F7F or byte ptr [eax + 0x1000a601], 4
    DB 040h ; 00002F86 inc eax
    DB 03Bh,0C2h ; 00002F87 cmp eax, edx
    DB 076h,0F4h ; 00002F89 jbe 0x2f7f
    DB 041h ; 00002F8B inc ecx
    DB 041h ; 00002F8C inc ecx
    DB 080h,079h,0FFh,000h ; 00002F8D cmp byte ptr [ecx - 1], 0
    DB 00Fh,085h,049h,0FFh,0FFh,0FFh ; 00002F91 jne 0x2ee0
    DB 033h,0C9h ; 00002F97 xor ecx, ecx
    DB 041h ; 00002F99 inc ecx
    DB 08Bh,0C1h ; 00002F9A mov eax, ecx
    DB 080h,088h,001h,0A6h,000h,010h,008h ; 00002F9C or byte ptr [eax + 0x1000a601], 8
    DB 040h ; 00002FA3 inc eax
    DB 03Dh,0FFh,000h,000h,000h ; 00002FA4 cmp eax, 0xff
    DB 072h,0F1h ; 00002FA9 jb 0x2f9c
    DB 08Bh,0C6h ; 00002FAB mov eax, esi
    DB 0E8h,0D1h,0FCh,0FFh,0FFh ; 00002FAD call 0x2c83
    DB 0A3h,0E4h,0A5h,000h,010h ; 00002FB2 mov dword ptr [0x1000a5e4], eax
    DB 089h,00Dh,0ECh,0A5h,000h,010h ; 00002FB7 mov dword ptr [0x1000a5ec], ecx
    DB 0EBh,006h ; 00002FBD jmp 0x2fc5
    DB 089h,01Dh,0ECh,0A5h,000h,010h ; 00002FBF mov dword ptr [0x1000a5ec], ebx
    DB 033h,0C0h ; 00002FC5 xor eax, eax
    DB 0BFh,010h,0A7h,000h,010h ; 00002FC7 mov edi, 0x1000a710
    DB 0ABh ; 00002FCC stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002FCD stosd dword ptr es:[edi], eax
    DB 0ABh ; 00002FCE stosd dword ptr es:[edi], eax
    DB 0EBh,00Dh ; 00002FCF jmp 0x2fde
    DB 039h,01Dh,0FCh,0A3h,000h,010h ; 00002FD1 cmp dword ptr [0x1000a3fc], ebx
    DB 074h,00Eh ; 00002FD7 je 0x2fe7
    DB 0E8h,0D4h,0FCh,0FFh,0FFh ; 00002FD9 call 0x2cb2
    DB 0E8h,0F8h,0FCh,0FFh,0FFh ; 00002FDE call 0x2cdb
    DB 033h,0C0h ; 00002FE3 xor eax, eax
    DB 0EBh,003h ; 00002FE5 jmp 0x2fea
    DB 083h,0C8h,0FFh ; 00002FE7 or eax, 0xffffffff
    DB 08Bh,04Dh,0FCh ; 00002FEA mov ecx, dword ptr [ebp - 4]
    DB 05Fh ; 00002FED pop edi
    DB 05Eh ; 00002FEE pop esi
    DB 05Bh ; 00002FEF pop ebx
    DB 0E8h,0B0h,018h,000h,000h ; 00002FF0 call 0x48a5
    DB 0C9h ; 00002FF5 leave
    DB 0C3h ; 00002FF6 ret
    DB 06Ah,014h ; 00002FF7 push 0x14
    DB 068h,048h,078h,000h,010h ; 00002FF9 push 0x10007848
    DB 0E8h,039h,0F5h,0FFh,0FFh ; 00002FFE call 0x253c
    DB 083h,04Dh,0E0h,0FFh ; 00003003 or dword ptr [ebp - 0x20], 0xffffffff
    DB 06Ah,00Dh ; 00003007 push 0xd
    DB 0E8h,086h,0F9h,0FFh,0FFh ; 00003009 call 0x2994
    DB 059h ; 0000300E pop ecx
    DB 033h,0FFh ; 0000300F xor edi, edi
    DB 089h,07Dh,0FCh ; 00003011 mov dword ptr [ebp - 4], edi
    DB 089h,03Dh,0FCh,0A3h,000h,010h ; 00003014 mov dword ptr [0x1000a3fc], edi
    DB 08Bh,045h,008h ; 0000301A mov eax, dword ptr [ebp + 8]
    DB 083h,0F8h,0FEh ; 0000301D cmp eax, -2
    DB 075h,012h ; 00003020 jne 0x3034
    DB 0C7h,005h,0FCh,0A3h,000h,010h,001h,000h,000h,000h ; 00003022 mov dword ptr [0x1000a3fc], 1
    DB 0FFh,015h,0A8h,070h,000h,010h ; 0000302C call dword ptr [0x100070a8]
    DB 0EBh,02Bh ; 00003032 jmp 0x305f
    DB 083h,0F8h,0FDh ; 00003034 cmp eax, -3
    DB 075h,012h ; 00003037 jne 0x304b
    DB 0C7h,005h,0FCh,0A3h,000h,010h,001h,000h,000h,000h ; 00003039 mov dword ptr [0x1000a3fc], 1
    DB 0FFh,015h,0A4h,070h,000h,010h ; 00003043 call dword ptr [0x100070a4]
    DB 0EBh,014h ; 00003049 jmp 0x305f
    DB 083h,0F8h,0FCh ; 0000304B cmp eax, -4
    DB 075h,00Fh ; 0000304E jne 0x305f
    DB 0C7h,005h,0FCh,0A3h,000h,010h,001h,000h,000h,000h ; 00003050 mov dword ptr [0x1000a3fc], 1
    DB 0A1h,0B8h,0A4h,000h,010h ; 0000305A mov eax, dword ptr [0x1000a4b8]
    DB 089h,045h,008h ; 0000305F mov dword ptr [ebp + 8], eax
    DB 03Bh,005h,004h,0A7h,000h,010h ; 00003062 cmp eax, dword ptr [0x1000a704]
    DB 00Fh,084h,0BBh,000h,000h,000h ; 00003068 je 0x3129
    DB 08Bh,035h,0E8h,0A5h,000h,010h ; 0000306E mov esi, dword ptr [0x1000a5e8]
    DB 089h,075h,0DCh ; 00003074 mov dword ptr [ebp - 0x24], esi
    DB 03Bh,0F7h ; 00003077 cmp esi, edi
    DB 074h,004h ; 00003079 je 0x307f
    DB 039h,03Eh ; 0000307B cmp dword ptr [esi], edi
    DB 074h,010h ; 0000307D je 0x308f
    DB 068h,020h,002h,000h,000h ; 0000307F push 0x220
    DB 0E8h,0C9h,00Dh,000h,000h ; 00003084 call 0x3e52
    DB 059h ; 00003089 pop ecx
    DB 08Bh,0F0h ; 0000308A mov esi, eax
    DB 089h,075h,0DCh ; 0000308C mov dword ptr [ebp - 0x24], esi
    DB 03Bh,0F7h ; 0000308F cmp esi, edi
    DB 074h,07Fh ; 00003091 je 0x3112
    DB 0FFh,075h,008h ; 00003093 push dword ptr [ebp + 8]
    DB 0E8h,0CCh,0FDh,0FFh,0FFh ; 00003096 call 0x2e67
    DB 059h ; 0000309B pop ecx
    DB 089h,045h,0E0h ; 0000309C mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C7h ; 0000309F cmp eax, edi
    DB 075h,06Fh ; 000030A1 jne 0x3112
    DB 089h,03Eh ; 000030A3 mov dword ptr [esi], edi
    DB 0A1h,004h,0A7h,000h,010h ; 000030A5 mov eax, dword ptr [0x1000a704]
    DB 089h,046h,004h ; 000030AA mov dword ptr [esi + 4], eax
    DB 0A1h,0ECh,0A5h,000h,010h ; 000030AD mov eax, dword ptr [0x1000a5ec]
    DB 089h,046h,008h ; 000030B2 mov dword ptr [esi + 8], eax
    DB 0A1h,0E4h,0A5h,000h,010h ; 000030B5 mov eax, dword ptr [0x1000a5e4]
    DB 089h,046h,00Ch ; 000030BA mov dword ptr [esi + 0xc], eax
    DB 033h,0C0h ; 000030BD xor eax, eax
    DB 089h,045h,0E4h ; 000030BF mov dword ptr [ebp - 0x1c], eax
    DB 083h,0F8h,005h ; 000030C2 cmp eax, 5
    DB 07Dh,010h ; 000030C5 jge 0x30d7
    DB 066h,08Bh,00Ch,045h,010h,0A7h,000h,010h ; 000030C7 mov cx, word ptr [eax*2 + 0x1000a710]
    DB 066h,089h,04Ch,046h,010h ; 000030CF mov word ptr [esi + eax*2 + 0x10], cx
    DB 040h ; 000030D4 inc eax
    DB 0EBh,0E8h ; 000030D5 jmp 0x30bf
    DB 033h,0C0h ; 000030D7 xor eax, eax
    DB 089h,045h,0E4h ; 000030D9 mov dword ptr [ebp - 0x1c], eax
    DB 03Dh,001h,001h,000h,000h ; 000030DC cmp eax, 0x101
    DB 07Dh,00Dh ; 000030E1 jge 0x30f0
    DB 08Ah,088h,000h,0A6h,000h,010h ; 000030E3 mov cl, byte ptr [eax + 0x1000a600]
    DB 088h,04Ch,030h,01Ch ; 000030E9 mov byte ptr [eax + esi + 0x1c], cl
    DB 040h ; 000030ED inc eax
    DB 0EBh,0E9h ; 000030EE jmp 0x30d9
    DB 033h,0C0h ; 000030F0 xor eax, eax
    DB 089h,045h,0E4h ; 000030F2 mov dword ptr [ebp - 0x1c], eax
    DB 03Dh,000h,001h,000h,000h ; 000030F5 cmp eax, 0x100
    DB 07Dh,010h ; 000030FA jge 0x310c
    DB 08Ah,088h,020h,0A7h,000h,010h ; 000030FC mov cl, byte ptr [eax + 0x1000a720]
    DB 088h,08Ch,030h,01Dh,001h,000h,000h ; 00003102 mov byte ptr [eax + esi + 0x11d], cl
    DB 040h ; 00003109 inc eax
    DB 0EBh,0E6h ; 0000310A jmp 0x30f2
    DB 089h,035h,0E8h,0A5h,000h,010h ; 0000310C mov dword ptr [0x1000a5e8], esi
    DB 083h,07Dh,0E0h,0FFh ; 00003112 cmp dword ptr [ebp - 0x20], -1
    DB 075h,014h ; 00003116 jne 0x312c
    DB 03Bh,035h,0E8h,0A5h,000h,010h ; 00003118 cmp esi, dword ptr [0x1000a5e8]
    DB 074h,00Ch ; 0000311E je 0x312c
    DB 056h ; 00003120 push esi
    DB 0E8h,073h,0E9h,0FFh,0FFh ; 00003121 call 0x1a99
    DB 059h ; 00003126 pop ecx
    DB 0EBh,003h ; 00003127 jmp 0x312c
    DB 089h,07Dh,0E0h ; 00003129 mov dword ptr [ebp - 0x20], edi
    DB 083h,04Dh,0FCh,0FFh ; 0000312C or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,009h,000h,000h,000h ; 00003130 call 0x313e
    DB 08Bh,045h,0E0h ; 00003135 mov eax, dword ptr [ebp - 0x20]
    DB 0E8h,03Ah,0F4h,0FFh,0FFh ; 00003138 call 0x2577
    DB 0C3h ; 0000313D ret
    DB 06Ah,00Dh ; 0000313E push 0xd
    DB 0E8h,09Ah,0F7h,0FFh,0FFh ; 00003140 call 0x28df
    DB 059h ; 00003145 pop ecx
    DB 0C3h ; 00003146 ret
    DB 083h,03Dh,04Ch,0A9h,000h,010h,000h ; 00003147 cmp dword ptr [0x1000a94c], 0
    DB 075h,012h ; 0000314E jne 0x3162
    DB 06Ah,0FDh ; 00003150 push -3
    DB 0E8h,0A0h,0FEh,0FFh,0FFh ; 00003152 call 0x2ff7
    DB 059h ; 00003157 pop ecx
    DB 0C7h,005h,04Ch,0A9h,000h,010h,001h,000h,000h,000h ; 00003158 mov dword ptr [0x1000a94c], 1
    DB 033h,0C0h ; 00003162 xor eax, eax
    DB 0C3h ; 00003164 ret
    DB 068h,040h,001h,000h,000h ; 00003165 push 0x140
    DB 06Ah,000h ; 0000316A push 0
    DB 0FFh,035h,020h,0A8h,000h,010h ; 0000316C push dword ptr [0x1000a820]
    DB 0FFh,015h,05Ch,070h,000h,010h ; 00003172 call dword ptr [0x1000705c]
    DB 085h,0C0h ; 00003178 test eax, eax
    DB 0A3h,0D0h,0A5h,000h,010h ; 0000317A mov dword ptr [0x1000a5d0], eax
    DB 075h,001h ; 0000317F jne 0x3182
    DB 0C3h ; 00003181 ret
    DB 08Bh,04Ch,024h,004h ; 00003182 mov ecx, dword ptr [esp + 4]
    DB 083h,025h,0C8h,0A5h,000h,010h,000h ; 00003186 and dword ptr [0x1000a5c8], 0
    DB 083h,025h,0CCh,0A5h,000h,010h,000h ; 0000318D and dword ptr [0x1000a5cc], 0
    DB 0A3h,0D8h,0A5h,000h,010h ; 00003194 mov dword ptr [0x1000a5d8], eax
    DB 033h,0C0h ; 00003199 xor eax, eax
    DB 089h,00Dh,0D4h,0A5h,000h,010h ; 0000319B mov dword ptr [0x1000a5d4], ecx
    DB 0C7h,005h,0DCh,0A5h,000h,010h,010h,000h,000h,000h ; 000031A1 mov dword ptr [0x1000a5dc], 0x10
    DB 040h ; 000031AB inc eax
    DB 0C3h ; 000031AC ret
    DB 0A1h,0CCh,0A5h,000h,010h ; 000031AD mov eax, dword ptr [0x1000a5cc]
    DB 08Dh,00Ch,080h ; 000031B2 lea ecx, [eax + eax*4]
    DB 0A1h,0D0h,0A5h,000h,010h ; 000031B5 mov eax, dword ptr [0x1000a5d0]
    DB 08Dh,00Ch,088h ; 000031BA lea ecx, [eax + ecx*4]
    DB 0EBh,012h ; 000031BD jmp 0x31d1
    DB 08Bh,054h,024h,004h ; 000031BF mov edx, dword ptr [esp + 4]
    DB 02Bh,050h,00Ch ; 000031C3 sub edx, dword ptr [eax + 0xc]
    DB 081h,0FAh,000h,000h,010h,000h ; 000031C6 cmp edx, 0x100000
    DB 072h,009h ; 000031CC jb 0x31d7
    DB 083h,0C0h,014h ; 000031CE add eax, 0x14
    DB 03Bh,0C1h ; 000031D1 cmp eax, ecx
    DB 072h,0EAh ; 000031D3 jb 0x31bf
    DB 033h,0C0h ; 000031D5 xor eax, eax
    DB 0C3h ; 000031D7 ret
    DB 055h ; 000031D8 push ebp
    DB 08Bh,0ECh ; 000031D9 mov ebp, esp
    DB 083h,0ECh,010h ; 000031DB sub esp, 0x10
    DB 08Bh,04Dh,008h ; 000031DE mov ecx, dword ptr [ebp + 8]
    DB 08Bh,041h,010h ; 000031E1 mov eax, dword ptr [ecx + 0x10]
    DB 056h ; 000031E4 push esi
    DB 08Bh,075h,00Ch ; 000031E5 mov esi, dword ptr [ebp + 0xc]
    DB 057h ; 000031E8 push edi
    DB 08Bh,0FEh ; 000031E9 mov edi, esi
    DB 02Bh,079h,00Ch ; 000031EB sub edi, dword ptr [ecx + 0xc]
    DB 083h,0C6h,0FCh ; 000031EE add esi, -4
    DB 0C1h,0EFh,00Fh ; 000031F1 shr edi, 0xf
    DB 08Bh,0CFh ; 000031F4 mov ecx, edi
    DB 069h,0C9h,004h,002h,000h,000h ; 000031F6 imul ecx, ecx, 0x204
    DB 08Dh,08Ch,001h,044h,001h,000h,000h ; 000031FC lea ecx, [ecx + eax + 0x144]
    DB 089h,04Dh,0F0h ; 00003203 mov dword ptr [ebp - 0x10], ecx
    DB 08Bh,00Eh ; 00003206 mov ecx, dword ptr [esi]
    DB 049h ; 00003208 dec ecx
    DB 0F6h,0C1h,001h ; 00003209 test cl, 1
    DB 089h,04Dh,0FCh ; 0000320C mov dword ptr [ebp - 4], ecx
    DB 00Fh,085h,0D7h,002h,000h,000h ; 0000320F jne 0x34ec
    DB 053h ; 00003215 push ebx
    DB 08Dh,01Ch,031h ; 00003216 lea ebx, [ecx + esi]
    DB 08Bh,013h ; 00003219 mov edx, dword ptr [ebx]
    DB 089h,055h,0F4h ; 0000321B mov dword ptr [ebp - 0xc], edx
    DB 08Bh,056h,0FCh ; 0000321E mov edx, dword ptr [esi - 4]
    DB 089h,055h,0F8h ; 00003221 mov dword ptr [ebp - 8], edx
    DB 08Bh,055h,0F4h ; 00003224 mov edx, dword ptr [ebp - 0xc]
    DB 0F6h,0C2h,001h ; 00003227 test dl, 1
    DB 089h,05Dh,00Ch ; 0000322A mov dword ptr [ebp + 0xc], ebx
    DB 075h,074h ; 0000322D jne 0x32a3
    DB 0C1h,0FAh,004h ; 0000322F sar edx, 4
    DB 04Ah ; 00003232 dec edx
    DB 083h,0FAh,03Fh ; 00003233 cmp edx, 0x3f
    DB 076h,003h ; 00003236 jbe 0x323b
    DB 06Ah,03Fh ; 00003238 push 0x3f
    DB 05Ah ; 0000323A pop edx
    DB 08Bh,04Bh,004h ; 0000323B mov ecx, dword ptr [ebx + 4]
    DB 03Bh,04Bh,008h ; 0000323E cmp ecx, dword ptr [ebx + 8]
    DB 075h,042h ; 00003241 jne 0x3285
    DB 083h,0FAh,020h ; 00003243 cmp edx, 0x20
    DB 0BBh,000h,000h,000h,080h ; 00003246 mov ebx, 0x80000000
    DB 073h,019h ; 0000324B jae 0x3266
    DB 08Bh,0CAh ; 0000324D mov ecx, edx
    DB 0D3h,0EBh ; 0000324F shr ebx, cl
    DB 08Dh,04Ch,002h,004h ; 00003251 lea ecx, [edx + eax + 4]
    DB 0F7h,0D3h ; 00003255 not ebx
    DB 021h,05Ch,0B8h,044h ; 00003257 and dword ptr [eax + edi*4 + 0x44], ebx
    DB 0FEh,009h ; 0000325B dec byte ptr [ecx]
    DB 075h,023h ; 0000325D jne 0x3282
    DB 08Bh,04Dh,008h ; 0000325F mov ecx, dword ptr [ebp + 8]
    DB 021h,019h ; 00003262 and dword ptr [ecx], ebx
    DB 0EBh,01Ch ; 00003264 jmp 0x3282
    DB 08Dh,04Ah,0E0h ; 00003266 lea ecx, [edx - 0x20]
    DB 0D3h,0EBh ; 00003269 shr ebx, cl
    DB 08Dh,04Ch,002h,004h ; 0000326B lea ecx, [edx + eax + 4]
    DB 0F7h,0D3h ; 0000326F not ebx
    DB 021h,09Ch,0B8h,0C4h,000h,000h,000h ; 00003271 and dword ptr [eax + edi*4 + 0xc4], ebx
    DB 0FEh,009h ; 00003278 dec byte ptr [ecx]
    DB 075h,006h ; 0000327A jne 0x3282
    DB 08Bh,04Dh,008h ; 0000327C mov ecx, dword ptr [ebp + 8]
    DB 021h,059h,004h ; 0000327F and dword ptr [ecx + 4], ebx
    DB 08Bh,05Dh,00Ch ; 00003282 mov ebx, dword ptr [ebp + 0xc]
    DB 08Bh,053h,008h ; 00003285 mov edx, dword ptr [ebx + 8]
    DB 08Bh,05Bh,004h ; 00003288 mov ebx, dword ptr [ebx + 4]
    DB 08Bh,04Dh,0FCh ; 0000328B mov ecx, dword ptr [ebp - 4]
    DB 003h,04Dh,0F4h ; 0000328E add ecx, dword ptr [ebp - 0xc]
    DB 089h,05Ah,004h ; 00003291 mov dword ptr [edx + 4], ebx
    DB 08Bh,055h,00Ch ; 00003294 mov edx, dword ptr [ebp + 0xc]
    DB 08Bh,05Ah,004h ; 00003297 mov ebx, dword ptr [edx + 4]
    DB 08Bh,052h,008h ; 0000329A mov edx, dword ptr [edx + 8]
    DB 089h,053h,008h ; 0000329D mov dword ptr [ebx + 8], edx
    DB 089h,04Dh,0FCh ; 000032A0 mov dword ptr [ebp - 4], ecx
    DB 08Bh,0D1h ; 000032A3 mov edx, ecx
    DB 0C1h,0FAh,004h ; 000032A5 sar edx, 4
    DB 04Ah ; 000032A8 dec edx
    DB 083h,0FAh,03Fh ; 000032A9 cmp edx, 0x3f
    DB 076h,003h ; 000032AC jbe 0x32b1
    DB 06Ah,03Fh ; 000032AE push 0x3f
    DB 05Ah ; 000032B0 pop edx
    DB 08Bh,05Dh,0F8h ; 000032B1 mov ebx, dword ptr [ebp - 8]
    DB 083h,0E3h,001h ; 000032B4 and ebx, 1
    DB 089h,05Dh,0F4h ; 000032B7 mov dword ptr [ebp - 0xc], ebx
    DB 00Fh,085h,08Fh,000h,000h,000h ; 000032BA jne 0x334f
    DB 02Bh,075h,0F8h ; 000032C0 sub esi, dword ptr [ebp - 8]
    DB 08Bh,05Dh,0F8h ; 000032C3 mov ebx, dword ptr [ebp - 8]
    DB 0C1h,0FBh,004h ; 000032C6 sar ebx, 4
    DB 06Ah,03Fh ; 000032C9 push 0x3f
    DB 089h,075h,00Ch ; 000032CB mov dword ptr [ebp + 0xc], esi
    DB 04Bh ; 000032CE dec ebx
    DB 05Eh ; 000032CF pop esi
    DB 03Bh,0DEh ; 000032D0 cmp ebx, esi
    DB 076h,002h ; 000032D2 jbe 0x32d6
    DB 08Bh,0DEh ; 000032D4 mov ebx, esi
    DB 003h,04Dh,0F8h ; 000032D6 add ecx, dword ptr [ebp - 8]
    DB 08Bh,0D1h ; 000032D9 mov edx, ecx
    DB 0C1h,0FAh,004h ; 000032DB sar edx, 4
    DB 04Ah ; 000032DE dec edx
    DB 03Bh,0D6h ; 000032DF cmp edx, esi
    DB 089h,04Dh,0FCh ; 000032E1 mov dword ptr [ebp - 4], ecx
    DB 076h,002h ; 000032E4 jbe 0x32e8
    DB 08Bh,0D6h ; 000032E6 mov edx, esi
    DB 03Bh,0DAh ; 000032E8 cmp ebx, edx
    DB 074h,05Eh ; 000032EA je 0x334a
    DB 08Bh,04Dh,00Ch ; 000032EC mov ecx, dword ptr [ebp + 0xc]
    DB 08Bh,071h,004h ; 000032EF mov esi, dword ptr [ecx + 4]
    DB 03Bh,071h,008h ; 000032F2 cmp esi, dword ptr [ecx + 8]
    DB 075h,03Bh ; 000032F5 jne 0x3332
    DB 083h,0FBh,020h ; 000032F7 cmp ebx, 0x20
    DB 0BEh,000h,000h,000h,080h ; 000032FA mov esi, 0x80000000
    DB 073h,017h ; 000032FF jae 0x3318
    DB 08Bh,0CBh ; 00003301 mov ecx, ebx
    DB 0D3h,0EEh ; 00003303 shr esi, cl
    DB 0F7h,0D6h ; 00003305 not esi
    DB 021h,074h,0B8h,044h ; 00003307 and dword ptr [eax + edi*4 + 0x44], esi
    DB 0FEh,04Ch,003h,004h ; 0000330B dec byte ptr [ebx + eax + 4]
    DB 075h,021h ; 0000330F jne 0x3332
    DB 08Bh,04Dh,008h ; 00003311 mov ecx, dword ptr [ebp + 8]
    DB 021h,031h ; 00003314 and dword ptr [ecx], esi
    DB 0EBh,01Ah ; 00003316 jmp 0x3332
    DB 08Dh,04Bh,0E0h ; 00003318 lea ecx, [ebx - 0x20]
    DB 0D3h,0EEh ; 0000331B shr esi, cl
    DB 0F7h,0D6h ; 0000331D not esi
    DB 021h,0B4h,0B8h,0C4h,000h,000h,000h ; 0000331F and dword ptr [eax + edi*4 + 0xc4], esi
    DB 0FEh,04Ch,003h,004h ; 00003326 dec byte ptr [ebx + eax + 4]
    DB 075h,006h ; 0000332A jne 0x3332
    DB 08Bh,04Dh,008h ; 0000332C mov ecx, dword ptr [ebp + 8]
    DB 021h,071h,004h ; 0000332F and dword ptr [ecx + 4], esi
    DB 08Bh,04Dh,00Ch ; 00003332 mov ecx, dword ptr [ebp + 0xc]
    DB 08Bh,071h,008h ; 00003335 mov esi, dword ptr [ecx + 8]
    DB 08Bh,049h,004h ; 00003338 mov ecx, dword ptr [ecx + 4]
    DB 089h,04Eh,004h ; 0000333B mov dword ptr [esi + 4], ecx
    DB 08Bh,04Dh,00Ch ; 0000333E mov ecx, dword ptr [ebp + 0xc]
    DB 08Bh,071h,004h ; 00003341 mov esi, dword ptr [ecx + 4]
    DB 08Bh,049h,008h ; 00003344 mov ecx, dword ptr [ecx + 8]
    DB 089h,04Eh,008h ; 00003347 mov dword ptr [esi + 8], ecx
    DB 08Bh,075h,00Ch ; 0000334A mov esi, dword ptr [ebp + 0xc]
    DB 0EBh,003h ; 0000334D jmp 0x3352
    DB 08Bh,05Dh,008h ; 0000334F mov ebx, dword ptr [ebp + 8]
    DB 083h,07Dh,0F4h,000h ; 00003352 cmp dword ptr [ebp - 0xc], 0
    DB 075h,008h ; 00003356 jne 0x3360
    DB 03Bh,0DAh ; 00003358 cmp ebx, edx
    DB 00Fh,084h,080h,000h,000h,000h ; 0000335A je 0x33e0
    DB 08Bh,04Dh,0F0h ; 00003360 mov ecx, dword ptr [ebp - 0x10]
    DB 08Dh,00Ch,0D1h ; 00003363 lea ecx, [ecx + edx*8]
    DB 08Bh,059h,004h ; 00003366 mov ebx, dword ptr [ecx + 4]
    DB 089h,04Eh,008h ; 00003369 mov dword ptr [esi + 8], ecx
    DB 089h,05Eh,004h ; 0000336C mov dword ptr [esi + 4], ebx
    DB 089h,071h,004h ; 0000336F mov dword ptr [ecx + 4], esi
    DB 08Bh,04Eh,004h ; 00003372 mov ecx, dword ptr [esi + 4]
    DB 089h,071h,008h ; 00003375 mov dword ptr [ecx + 8], esi
    DB 08Bh,04Eh,004h ; 00003378 mov ecx, dword ptr [esi + 4]
    DB 03Bh,04Eh,008h ; 0000337B cmp ecx, dword ptr [esi + 8]
    DB 075h,060h ; 0000337E jne 0x33e0
    DB 08Ah,04Ch,002h,004h ; 00003380 mov cl, byte ptr [edx + eax + 4]
    DB 088h,04Dh,00Fh ; 00003384 mov byte ptr [ebp + 0xf], cl
    DB 0FEh,0C1h ; 00003387 inc cl
    DB 083h,0FAh,020h ; 00003389 cmp edx, 0x20
    DB 088h,04Ch,002h,004h ; 0000338C mov byte ptr [edx + eax + 4], cl
    DB 073h,025h ; 00003390 jae 0x33b7
    DB 080h,07Dh,00Fh,000h ; 00003392 cmp byte ptr [ebp + 0xf], 0
    DB 075h,00Eh ; 00003396 jne 0x33a6
    DB 08Bh,0CAh ; 00003398 mov ecx, edx
    DB 0BBh,000h,000h,000h,080h ; 0000339A mov ebx, 0x80000000
    DB 0D3h,0EBh ; 0000339F shr ebx, cl
    DB 08Bh,04Dh,008h ; 000033A1 mov ecx, dword ptr [ebp + 8]
    DB 009h,019h ; 000033A4 or dword ptr [ecx], ebx
    DB 0BBh,000h,000h,000h,080h ; 000033A6 mov ebx, 0x80000000
    DB 08Bh,0CAh ; 000033AB mov ecx, edx
    DB 0D3h,0EBh ; 000033AD shr ebx, cl
    DB 08Dh,044h,0B8h,044h ; 000033AF lea eax, [eax + edi*4 + 0x44]
    DB 009h,018h ; 000033B3 or dword ptr [eax], ebx
    DB 0EBh,029h ; 000033B5 jmp 0x33e0
    DB 080h,07Dh,00Fh,000h ; 000033B7 cmp byte ptr [ebp + 0xf], 0
    DB 075h,010h ; 000033BB jne 0x33cd
    DB 08Dh,04Ah,0E0h ; 000033BD lea ecx, [edx - 0x20]
    DB 0BBh,000h,000h,000h,080h ; 000033C0 mov ebx, 0x80000000
    DB 0D3h,0EBh ; 000033C5 shr ebx, cl
    DB 08Bh,04Dh,008h ; 000033C7 mov ecx, dword ptr [ebp + 8]
    DB 009h,059h,004h ; 000033CA or dword ptr [ecx + 4], ebx
    DB 08Dh,04Ah,0E0h ; 000033CD lea ecx, [edx - 0x20]
    DB 0BAh,000h,000h,000h,080h ; 000033D0 mov edx, 0x80000000
    DB 0D3h,0EAh ; 000033D5 shr edx, cl
    DB 08Dh,084h,0B8h,0C4h,000h,000h,000h ; 000033D7 lea eax, [eax + edi*4 + 0xc4]
    DB 009h,010h ; 000033DE or dword ptr [eax], edx
    DB 08Bh,045h,0FCh ; 000033E0 mov eax, dword ptr [ebp - 4]
    DB 089h,006h ; 000033E3 mov dword ptr [esi], eax
    DB 089h,044h,030h,0FCh ; 000033E5 mov dword ptr [eax + esi - 4], eax
    DB 08Bh,045h,0F0h ; 000033E9 mov eax, dword ptr [ebp - 0x10]
    DB 0FFh,008h ; 000033EC dec dword ptr [eax]
    DB 00Fh,085h,0F7h,000h,000h,000h ; 000033EE jne 0x34eb
    DB 0A1h,0C8h,0A5h,000h,010h ; 000033F4 mov eax, dword ptr [0x1000a5c8]
    DB 085h,0C0h ; 000033F9 test eax, eax
    DB 00Fh,084h,0DCh,000h,000h,000h ; 000033FB je 0x34dd
    DB 08Bh,00Dh,0E0h,0A5h,000h,010h ; 00003401 mov ecx, dword ptr [0x1000a5e0]
    DB 08Bh,035h,090h,070h,000h,010h ; 00003407 mov esi, dword ptr [0x10007090]
    DB 068h,000h,040h,000h,000h ; 0000340D push 0x4000
    DB 0C1h,0E1h,00Fh ; 00003412 shl ecx, 0xf
    DB 003h,048h,00Ch ; 00003415 add ecx, dword ptr [eax + 0xc]
    DB 0BBh,000h,080h,000h,000h ; 00003418 mov ebx, 0x8000
    DB 053h ; 0000341D push ebx
    DB 051h ; 0000341E push ecx
    DB 0FFh,0D6h ; 0000341F call esi
    DB 08Bh,00Dh,0E0h,0A5h,000h,010h ; 00003421 mov ecx, dword ptr [0x1000a5e0]
    DB 0A1h,0C8h,0A5h,000h,010h ; 00003427 mov eax, dword ptr [0x1000a5c8]
    DB 0BAh,000h,000h,000h,080h ; 0000342C mov edx, 0x80000000
    DB 0D3h,0EAh ; 00003431 shr edx, cl
    DB 009h,050h,008h ; 00003433 or dword ptr [eax + 8], edx
    DB 0A1h,0C8h,0A5h,000h,010h ; 00003436 mov eax, dword ptr [0x1000a5c8]
    DB 08Bh,040h,010h ; 0000343B mov eax, dword ptr [eax + 0x10]
    DB 08Bh,00Dh,0E0h,0A5h,000h,010h ; 0000343E mov ecx, dword ptr [0x1000a5e0]
    DB 083h,0A4h,088h,0C4h,000h,000h,000h,000h ; 00003444 and dword ptr [eax + ecx*4 + 0xc4], 0
    DB 0A1h,0C8h,0A5h,000h,010h ; 0000344C mov eax, dword ptr [0x1000a5c8]
    DB 08Bh,040h,010h ; 00003451 mov eax, dword ptr [eax + 0x10]
    DB 0FEh,048h,043h ; 00003454 dec byte ptr [eax + 0x43]
    DB 0A1h,0C8h,0A5h,000h,010h ; 00003457 mov eax, dword ptr [0x1000a5c8]
    DB 08Bh,048h,010h ; 0000345C mov ecx, dword ptr [eax + 0x10]
    DB 080h,079h,043h,000h ; 0000345F cmp byte ptr [ecx + 0x43], 0
    DB 075h,009h ; 00003463 jne 0x346e
    DB 083h,060h,004h,0FEh ; 00003465 and dword ptr [eax + 4], 0xfffffffe
    DB 0A1h,0C8h,0A5h,000h,010h ; 00003469 mov eax, dword ptr [0x1000a5c8]
    DB 083h,078h,008h,0FFh ; 0000346E cmp dword ptr [eax + 8], -1
    DB 075h,069h ; 00003472 jne 0x34dd
    DB 053h ; 00003474 push ebx
    DB 06Ah,000h ; 00003475 push 0
    DB 0FFh,070h,00Ch ; 00003477 push dword ptr [eax + 0xc]
    DB 0FFh,0D6h ; 0000347A call esi
    DB 0A1h,0C8h,0A5h,000h,010h ; 0000347C mov eax, dword ptr [0x1000a5c8]
    DB 0FFh,070h,010h ; 00003481 push dword ptr [eax + 0x10]
    DB 06Ah,000h ; 00003484 push 0
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00003486 push dword ptr [0x1000a820]
    DB 0FFh,015h,058h,070h,000h,010h ; 0000348C call dword ptr [0x10007058]
    DB 0A1h,0CCh,0A5h,000h,010h ; 00003492 mov eax, dword ptr [0x1000a5cc]
    DB 08Bh,015h,0D0h,0A5h,000h,010h ; 00003497 mov edx, dword ptr [0x1000a5d0]
    DB 08Dh,004h,080h ; 0000349D lea eax, [eax + eax*4]
    DB 0C1h,0E0h,002h ; 000034A0 shl eax, 2
    DB 08Bh,0C8h ; 000034A3 mov ecx, eax
    DB 0A1h,0C8h,0A5h,000h,010h ; 000034A5 mov eax, dword ptr [0x1000a5c8]
    DB 02Bh,0C8h ; 000034AA sub ecx, eax
    DB 08Dh,04Ch,011h,0ECh ; 000034AC lea ecx, [ecx + edx - 0x14]
    DB 051h ; 000034B0 push ecx
    DB 08Dh,048h,014h ; 000034B1 lea ecx, [eax + 0x14]
    DB 051h ; 000034B4 push ecx
    DB 050h ; 000034B5 push eax
    DB 0E8h,095h,020h,000h,000h ; 000034B6 call 0x5550
    DB 08Bh,045h,008h ; 000034BB mov eax, dword ptr [ebp + 8]
    DB 083h,0C4h,00Ch ; 000034BE add esp, 0xc
    DB 0FFh,00Dh,0CCh,0A5h,000h,010h ; 000034C1 dec dword ptr [0x1000a5cc]
    DB 03Bh,005h,0C8h,0A5h,000h,010h ; 000034C7 cmp eax, dword ptr [0x1000a5c8]
    DB 076h,004h ; 000034CD jbe 0x34d3
    DB 083h,06Dh,008h,014h ; 000034CF sub dword ptr [ebp + 8], 0x14
    DB 0A1h,0D0h,0A5h,000h,010h ; 000034D3 mov eax, dword ptr [0x1000a5d0]
    DB 0A3h,0D8h,0A5h,000h,010h ; 000034D8 mov dword ptr [0x1000a5d8], eax
    DB 08Bh,045h,008h ; 000034DD mov eax, dword ptr [ebp + 8]
    DB 0A3h,0C8h,0A5h,000h,010h ; 000034E0 mov dword ptr [0x1000a5c8], eax
    DB 089h,03Dh,0E0h,0A5h,000h,010h ; 000034E5 mov dword ptr [0x1000a5e0], edi
    DB 05Bh ; 000034EB pop ebx
    DB 05Fh ; 000034EC pop edi
    DB 05Eh ; 000034ED pop esi
    DB 0C9h ; 000034EE leave
    DB 0C3h ; 000034EF ret
    DB 0A1h,0CCh,0A5h,000h,010h ; 000034F0 mov eax, dword ptr [0x1000a5cc]
    DB 08Bh,00Dh,0DCh,0A5h,000h,010h ; 000034F5 mov ecx, dword ptr [0x1000a5dc]
    DB 057h ; 000034FB push edi
    DB 033h,0FFh ; 000034FC xor edi, edi
    DB 03Bh,0C1h ; 000034FE cmp eax, ecx
    DB 075h,034h ; 00003500 jne 0x3536
    DB 08Dh,044h,089h,050h ; 00003502 lea eax, [ecx + ecx*4 + 0x50]
    DB 0C1h,0E0h,002h ; 00003506 shl eax, 2
    DB 050h ; 00003509 push eax
    DB 0FFh,035h,0D0h,0A5h,000h,010h ; 0000350A push dword ptr [0x1000a5d0]
    DB 057h ; 00003510 push edi
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00003511 push dword ptr [0x1000a820]
    DB 0FFh,015h,0B4h,070h,000h,010h ; 00003517 call dword ptr [0x100070b4]
    DB 03Bh,0C7h ; 0000351D cmp eax, edi
    DB 075h,004h ; 0000351F jne 0x3525
    DB 033h,0C0h ; 00003521 xor eax, eax
    DB 05Fh ; 00003523 pop edi
    DB 0C3h ; 00003524 ret
    DB 083h,005h,0DCh,0A5h,000h,010h,010h ; 00003525 add dword ptr [0x1000a5dc], 0x10
    DB 0A3h,0D0h,0A5h,000h,010h ; 0000352C mov dword ptr [0x1000a5d0], eax
    DB 0A1h,0CCh,0A5h,000h,010h ; 00003531 mov eax, dword ptr [0x1000a5cc]
    DB 08Bh,00Dh,0D0h,0A5h,000h,010h ; 00003536 mov ecx, dword ptr [0x1000a5d0]
    DB 056h ; 0000353C push esi
    DB 068h,0C4h,041h,000h,000h ; 0000353D push 0x41c4
    DB 06Ah,008h ; 00003542 push 8
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00003544 push dword ptr [0x1000a820]
    DB 08Dh,004h,080h ; 0000354A lea eax, [eax + eax*4]
    DB 08Dh,034h,081h ; 0000354D lea esi, [ecx + eax*4]
    DB 0FFh,015h,05Ch,070h,000h,010h ; 00003550 call dword ptr [0x1000705c]
    DB 03Bh,0C7h ; 00003556 cmp eax, edi
    DB 089h,046h,010h ; 00003558 mov dword ptr [esi + 0x10], eax
    DB 075h,004h ; 0000355B jne 0x3561
    DB 033h,0C0h ; 0000355D xor eax, eax
    DB 0EBh,043h ; 0000355F jmp 0x35a4
    DB 06Ah,004h ; 00003561 push 4
    DB 068h,000h,020h,000h,000h ; 00003563 push 0x2000
    DB 068h,000h,000h,010h,000h ; 00003568 push 0x100000
    DB 057h ; 0000356D push edi
    DB 0FFh,015h,0B0h,070h,000h,010h ; 0000356E call dword ptr [0x100070b0]
    DB 03Bh,0C7h ; 00003574 cmp eax, edi
    DB 089h,046h,00Ch ; 00003576 mov dword ptr [esi + 0xc], eax
    DB 075h,012h ; 00003579 jne 0x358d
    DB 0FFh,076h,010h ; 0000357B push dword ptr [esi + 0x10]
    DB 057h ; 0000357E push edi
    DB 0FFh,035h,020h,0A8h,000h,010h ; 0000357F push dword ptr [0x1000a820]
    DB 0FFh,015h,058h,070h,000h,010h ; 00003585 call dword ptr [0x10007058]
    DB 0EBh,0D0h ; 0000358B jmp 0x355d
    DB 083h,04Eh,008h,0FFh ; 0000358D or dword ptr [esi + 8], 0xffffffff
    DB 089h,03Eh ; 00003591 mov dword ptr [esi], edi
    DB 089h,07Eh,004h ; 00003593 mov dword ptr [esi + 4], edi
    DB 0FFh,005h,0CCh,0A5h,000h,010h ; 00003596 inc dword ptr [0x1000a5cc]
    DB 08Bh,046h,010h ; 0000359C mov eax, dword ptr [esi + 0x10]
    DB 083h,008h,0FFh ; 0000359F or dword ptr [eax], 0xffffffff
    DB 08Bh,0C6h ; 000035A2 mov eax, esi
    DB 05Eh ; 000035A4 pop esi
    DB 05Fh ; 000035A5 pop edi
    DB 0C3h ; 000035A6 ret
    DB 055h ; 000035A7 push ebp
    DB 08Bh,0ECh ; 000035A8 mov ebp, esp
    DB 051h ; 000035AA push ecx
    DB 051h ; 000035AB push ecx
    DB 08Bh,04Dh,008h ; 000035AC mov ecx, dword ptr [ebp + 8]
    DB 08Bh,041h,008h ; 000035AF mov eax, dword ptr [ecx + 8]
    DB 053h ; 000035B2 push ebx
    DB 056h ; 000035B3 push esi
    DB 08Bh,071h,010h ; 000035B4 mov esi, dword ptr [ecx + 0x10]
    DB 057h ; 000035B7 push edi
    DB 033h,0DBh ; 000035B8 xor ebx, ebx
    DB 0EBh,003h ; 000035BA jmp 0x35bf
    DB 0D1h,0E0h ; 000035BC shl eax, 1
    DB 043h ; 000035BE inc ebx
    DB 085h,0C0h ; 000035BF test eax, eax
    DB 07Dh,0F9h ; 000035C1 jge 0x35bc
    DB 08Bh,0C3h ; 000035C3 mov eax, ebx
    DB 069h,0C0h,004h,002h,000h,000h ; 000035C5 imul eax, eax, 0x204
    DB 08Dh,084h,030h,044h,001h,000h,000h ; 000035CB lea eax, [eax + esi + 0x144]
    DB 06Ah,03Fh ; 000035D2 push 0x3f
    DB 089h,045h,0F8h ; 000035D4 mov dword ptr [ebp - 8], eax
    DB 05Ah ; 000035D7 pop edx
    DB 089h,040h,008h ; 000035D8 mov dword ptr [eax + 8], eax
    DB 089h,040h,004h ; 000035DB mov dword ptr [eax + 4], eax
    DB 083h,0C0h,008h ; 000035DE add eax, 8
    DB 04Ah ; 000035E1 dec edx
    DB 075h,0F4h ; 000035E2 jne 0x35d8
    DB 06Ah,004h ; 000035E4 push 4
    DB 08Bh,0FBh ; 000035E6 mov edi, ebx
    DB 068h,000h,010h,000h,000h ; 000035E8 push 0x1000
    DB 0C1h,0E7h,00Fh ; 000035ED shl edi, 0xf
    DB 003h,079h,00Ch ; 000035F0 add edi, dword ptr [ecx + 0xc]
    DB 068h,000h,080h,000h,000h ; 000035F3 push 0x8000
    DB 057h ; 000035F8 push edi
    DB 0FFh,015h,0B0h,070h,000h,010h ; 000035F9 call dword ptr [0x100070b0]
    DB 085h,0C0h ; 000035FF test eax, eax
    DB 075h,008h ; 00003601 jne 0x360b
    DB 083h,0C8h,0FFh ; 00003603 or eax, 0xffffffff
    DB 0E9h,09Dh,000h,000h,000h ; 00003606 jmp 0x36a8
    DB 08Dh,097h,000h,070h,000h,000h ; 0000360B lea edx, [edi + 0x7000]
    DB 03Bh,0FAh ; 00003611 cmp edi, edx
    DB 089h,055h,0FCh ; 00003613 mov dword ptr [ebp - 4], edx
    DB 077h,043h ; 00003616 ja 0x365b
    DB 08Bh,0CAh ; 00003618 mov ecx, edx
    DB 02Bh,0CFh ; 0000361A sub ecx, edi
    DB 0C1h,0E9h,00Ch ; 0000361C shr ecx, 0xc
    DB 08Dh,047h,010h ; 0000361F lea eax, [edi + 0x10]
    DB 041h ; 00003622 inc ecx
    DB 083h,048h,0F8h,0FFh ; 00003623 or dword ptr [eax - 8], 0xffffffff
    DB 083h,088h,0ECh,00Fh,000h,000h,0FFh ; 00003627 or dword ptr [eax + 0xfec], 0xffffffff
    DB 08Dh,090h,0FCh,00Fh,000h,000h ; 0000362E lea edx, [eax + 0xffc]
    DB 089h,010h ; 00003634 mov dword ptr [eax], edx
    DB 08Dh,090h,0FCh,0EFh,0FFh,0FFh ; 00003636 lea edx, [eax - 0x1004]
    DB 0C7h,040h,0FCh,0F0h,00Fh,000h,000h ; 0000363C mov dword ptr [eax - 4], 0xff0
    DB 089h,050h,004h ; 00003643 mov dword ptr [eax + 4], edx
    DB 0C7h,080h,0E8h,00Fh,000h,000h,0F0h,00Fh,000h,000h ; 00003646 mov dword ptr [eax + 0xfe8], 0xff0
    DB 005h,000h,010h,000h,000h ; 00003650 add eax, 0x1000
    DB 049h ; 00003655 dec ecx
    DB 075h,0CBh ; 00003656 jne 0x3623
    DB 08Bh,055h,0FCh ; 00003658 mov edx, dword ptr [ebp - 4]
    DB 08Bh,045h,0F8h ; 0000365B mov eax, dword ptr [ebp - 8]
    DB 005h,0F8h,001h,000h,000h ; 0000365E add eax, 0x1f8
    DB 08Dh,04Fh,00Ch ; 00003663 lea ecx, [edi + 0xc]
    DB 089h,048h,004h ; 00003666 mov dword ptr [eax + 4], ecx
    DB 089h,041h,008h ; 00003669 mov dword ptr [ecx + 8], eax
    DB 08Dh,04Ah,00Ch ; 0000366C lea ecx, [edx + 0xc]
    DB 089h,048h,008h ; 0000366F mov dword ptr [eax + 8], ecx
    DB 089h,041h,004h ; 00003672 mov dword ptr [ecx + 4], eax
    DB 083h,064h,09Eh,044h,000h ; 00003675 and dword ptr [esi + ebx*4 + 0x44], 0
    DB 033h,0FFh ; 0000367A xor edi, edi
    DB 047h ; 0000367C inc edi
    DB 089h,0BCh,09Eh,0C4h,000h,000h,000h ; 0000367D mov dword ptr [esi + ebx*4 + 0xc4], edi
    DB 08Ah,046h,043h ; 00003684 mov al, byte ptr [esi + 0x43]
    DB 08Ah,0C8h ; 00003687 mov cl, al
    DB 0FEh,0C1h ; 00003689 inc cl
    DB 084h,0C0h ; 0000368B test al, al
    DB 08Bh,045h,008h ; 0000368D mov eax, dword ptr [ebp + 8]
    DB 088h,04Eh,043h ; 00003690 mov byte ptr [esi + 0x43], cl
    DB 075h,003h ; 00003693 jne 0x3698
    DB 009h,078h,004h ; 00003695 or dword ptr [eax + 4], edi
    DB 0BAh,000h,000h,000h,080h ; 00003698 mov edx, 0x80000000
    DB 08Bh,0CBh ; 0000369D mov ecx, ebx
    DB 0D3h,0EAh ; 0000369F shr edx, cl
    DB 0F7h,0D2h ; 000036A1 not edx
    DB 021h,050h,008h ; 000036A3 and dword ptr [eax + 8], edx
    DB 08Bh,0C3h ; 000036A6 mov eax, ebx
    DB 05Fh ; 000036A8 pop edi
    DB 05Eh ; 000036A9 pop esi
    DB 05Bh ; 000036AA pop ebx
    DB 0C9h ; 000036AB leave
    DB 0C3h ; 000036AC ret
    DB 055h ; 000036AD push ebp
    DB 08Bh,0ECh ; 000036AE mov ebp, esp
    DB 083h,0ECh,00Ch ; 000036B0 sub esp, 0xc
    DB 08Bh,04Dh,008h ; 000036B3 mov ecx, dword ptr [ebp + 8]
    DB 08Bh,041h,010h ; 000036B6 mov eax, dword ptr [ecx + 0x10]
    DB 053h ; 000036B9 push ebx
    DB 056h ; 000036BA push esi
    DB 08Bh,075h,010h ; 000036BB mov esi, dword ptr [ebp + 0x10]
    DB 057h ; 000036BE push edi
    DB 08Bh,07Dh,00Ch ; 000036BF mov edi, dword ptr [ebp + 0xc]
    DB 08Bh,0D7h ; 000036C2 mov edx, edi
    DB 02Bh,051h,00Ch ; 000036C4 sub edx, dword ptr [ecx + 0xc]
    DB 083h,0C6h,017h ; 000036C7 add esi, 0x17
    DB 0C1h,0EAh,00Fh ; 000036CA shr edx, 0xf
    DB 08Bh,0CAh ; 000036CD mov ecx, edx
    DB 069h,0C9h,004h,002h,000h,000h ; 000036CF imul ecx, ecx, 0x204
    DB 08Dh,08Ch,001h,044h,001h,000h,000h ; 000036D5 lea ecx, [ecx + eax + 0x144]
    DB 089h,04Dh,0F4h ; 000036DC mov dword ptr [ebp - 0xc], ecx
    DB 08Bh,04Fh,0FCh ; 000036DF mov ecx, dword ptr [edi - 4]
    DB 083h,0E6h,0F0h ; 000036E2 and esi, 0xfffffff0
    DB 049h ; 000036E5 dec ecx
    DB 03Bh,0F1h ; 000036E6 cmp esi, ecx
    DB 08Dh,07Ch,039h,0FCh ; 000036E8 lea edi, [ecx + edi - 4]
    DB 08Bh,01Fh ; 000036EC mov ebx, dword ptr [edi]
    DB 089h,04Dh,010h ; 000036EE mov dword ptr [ebp + 0x10], ecx
    DB 089h,05Dh,0FCh ; 000036F1 mov dword ptr [ebp - 4], ebx
    DB 00Fh,08Eh,055h,001h,000h,000h ; 000036F4 jle 0x384f
    DB 0F6h,0C3h,001h ; 000036FA test bl, 1
    DB 00Fh,085h,045h,001h,000h,000h ; 000036FD jne 0x3848
    DB 003h,0D9h ; 00003703 add ebx, ecx
    DB 03Bh,0F3h ; 00003705 cmp esi, ebx
    DB 00Fh,08Fh,03Bh,001h,000h,000h ; 00003707 jg 0x3848
    DB 08Bh,04Dh,0FCh ; 0000370D mov ecx, dword ptr [ebp - 4]
    DB 0C1h,0F9h,004h ; 00003710 sar ecx, 4
    DB 049h ; 00003713 dec ecx
    DB 083h,0F9h,03Fh ; 00003714 cmp ecx, 0x3f
    DB 089h,04Dh,0F8h ; 00003717 mov dword ptr [ebp - 8], ecx
    DB 076h,006h ; 0000371A jbe 0x3722
    DB 06Ah,03Fh ; 0000371C push 0x3f
    DB 059h ; 0000371E pop ecx
    DB 089h,04Dh,0F8h ; 0000371F mov dword ptr [ebp - 8], ecx
    DB 08Bh,05Fh,004h ; 00003722 mov ebx, dword ptr [edi + 4]
    DB 03Bh,05Fh,008h ; 00003725 cmp ebx, dword ptr [edi + 8]
    DB 075h,043h ; 00003728 jne 0x376d
    DB 083h,0F9h,020h ; 0000372A cmp ecx, 0x20
    DB 0BBh,000h,000h,000h,080h ; 0000372D mov ebx, 0x80000000
    DB 073h,01Ah ; 00003732 jae 0x374e
    DB 0D3h,0EBh ; 00003734 shr ebx, cl
    DB 08Bh,04Dh,0F8h ; 00003736 mov ecx, dword ptr [ebp - 8]
    DB 08Dh,04Ch,001h,004h ; 00003739 lea ecx, [ecx + eax + 4]
    DB 0F7h,0D3h ; 0000373D not ebx
    DB 021h,05Ch,090h,044h ; 0000373F and dword ptr [eax + edx*4 + 0x44], ebx
    DB 0FEh,009h ; 00003743 dec byte ptr [ecx]
    DB 075h,026h ; 00003745 jne 0x376d
    DB 08Bh,04Dh,008h ; 00003747 mov ecx, dword ptr [ebp + 8]
    DB 021h,019h ; 0000374A and dword ptr [ecx], ebx
    DB 0EBh,01Fh ; 0000374C jmp 0x376d
    DB 083h,0C1h,0E0h ; 0000374E add ecx, -0x20
    DB 0D3h,0EBh ; 00003751 shr ebx, cl
    DB 08Bh,04Dh,0F8h ; 00003753 mov ecx, dword ptr [ebp - 8]
    DB 08Dh,04Ch,001h,004h ; 00003756 lea ecx, [ecx + eax + 4]
    DB 0F7h,0D3h ; 0000375A not ebx
    DB 021h,09Ch,090h,0C4h,000h,000h,000h ; 0000375C and dword ptr [eax + edx*4 + 0xc4], ebx
    DB 0FEh,009h ; 00003763 dec byte ptr [ecx]
    DB 075h,006h ; 00003765 jne 0x376d
    DB 08Bh,04Dh,008h ; 00003767 mov ecx, dword ptr [ebp + 8]
    DB 021h,059h,004h ; 0000376A and dword ptr [ecx + 4], ebx
    DB 08Bh,04Fh,008h ; 0000376D mov ecx, dword ptr [edi + 8]
    DB 08Bh,05Fh,004h ; 00003770 mov ebx, dword ptr [edi + 4]
    DB 089h,059h,004h ; 00003773 mov dword ptr [ecx + 4], ebx
    DB 08Bh,04Fh,004h ; 00003776 mov ecx, dword ptr [edi + 4]
    DB 08Bh,07Fh,008h ; 00003779 mov edi, dword ptr [edi + 8]
    DB 089h,079h,008h ; 0000377C mov dword ptr [ecx + 8], edi
    DB 08Bh,04Dh,010h ; 0000377F mov ecx, dword ptr [ebp + 0x10]
    DB 02Bh,0CEh ; 00003782 sub ecx, esi
    DB 001h,04Dh,0FCh ; 00003784 add dword ptr [ebp - 4], ecx
    DB 083h,07Dh,0FCh,000h ; 00003787 cmp dword ptr [ebp - 4], 0
    DB 00Fh,08Eh,0A5h,000h,000h,000h ; 0000378B jle 0x3836
    DB 08Bh,07Dh,0FCh ; 00003791 mov edi, dword ptr [ebp - 4]
    DB 08Bh,04Dh,00Ch ; 00003794 mov ecx, dword ptr [ebp + 0xc]
    DB 0C1h,0FFh,004h ; 00003797 sar edi, 4
    DB 04Fh ; 0000379A dec edi
    DB 083h,0FFh,03Fh ; 0000379B cmp edi, 0x3f
    DB 08Dh,04Ch,031h,0FCh ; 0000379E lea ecx, [ecx + esi - 4]
    DB 076h,003h ; 000037A2 jbe 0x37a7
    DB 06Ah,03Fh ; 000037A4 push 0x3f
    DB 05Fh ; 000037A6 pop edi
    DB 08Bh,05Dh,0F4h ; 000037A7 mov ebx, dword ptr [ebp - 0xc]
    DB 08Dh,01Ch,0FBh ; 000037AA lea ebx, [ebx + edi*8]
    DB 089h,05Dh,010h ; 000037AD mov dword ptr [ebp + 0x10], ebx
    DB 08Bh,05Bh,004h ; 000037B0 mov ebx, dword ptr [ebx + 4]
    DB 089h,059h,004h ; 000037B3 mov dword ptr [ecx + 4], ebx
    DB 08Bh,05Dh,010h ; 000037B6 mov ebx, dword ptr [ebp + 0x10]
    DB 089h,059h,008h ; 000037B9 mov dword ptr [ecx + 8], ebx
    DB 089h,04Bh,004h ; 000037BC mov dword ptr [ebx + 4], ecx
    DB 08Bh,059h,004h ; 000037BF mov ebx, dword ptr [ecx + 4]
    DB 089h,04Bh,008h ; 000037C2 mov dword ptr [ebx + 8], ecx
    DB 08Bh,059h,004h ; 000037C5 mov ebx, dword ptr [ecx + 4]
    DB 03Bh,059h,008h ; 000037C8 cmp ebx, dword ptr [ecx + 8]
    DB 075h,057h ; 000037CB jne 0x3824
    DB 08Ah,04Ch,007h,004h ; 000037CD mov cl, byte ptr [edi + eax + 4]
    DB 088h,04Dh,013h ; 000037D1 mov byte ptr [ebp + 0x13], cl
    DB 0FEh,0C1h ; 000037D4 inc cl
    DB 083h,0FFh,020h ; 000037D6 cmp edi, 0x20
    DB 088h,04Ch,007h,004h ; 000037D9 mov byte ptr [edi + eax + 4], cl
    DB 073h,01Ch ; 000037DD jae 0x37fb
    DB 080h,07Dh,013h,000h ; 000037DF cmp byte ptr [ebp + 0x13], 0
    DB 075h,00Eh ; 000037E3 jne 0x37f3
    DB 08Bh,0CFh ; 000037E5 mov ecx, edi
    DB 0BBh,000h,000h,000h,080h ; 000037E7 mov ebx, 0x80000000
    DB 0D3h,0EBh ; 000037EC shr ebx, cl
    DB 08Bh,04Dh,008h ; 000037EE mov ecx, dword ptr [ebp + 8]
    DB 009h,019h ; 000037F1 or dword ptr [ecx], ebx
    DB 08Dh,044h,090h,044h ; 000037F3 lea eax, [eax + edx*4 + 0x44]
    DB 08Bh,0CFh ; 000037F7 mov ecx, edi
    DB 0EBh,020h ; 000037F9 jmp 0x381b
    DB 080h,07Dh,013h,000h ; 000037FB cmp byte ptr [ebp + 0x13], 0
    DB 075h,010h ; 000037FF jne 0x3811
    DB 08Dh,04Fh,0E0h ; 00003801 lea ecx, [edi - 0x20]
    DB 0BBh,000h,000h,000h,080h ; 00003804 mov ebx, 0x80000000
    DB 0D3h,0EBh ; 00003809 shr ebx, cl
    DB 08Bh,04Dh,008h ; 0000380B mov ecx, dword ptr [ebp + 8]
    DB 009h,059h,004h ; 0000380E or dword ptr [ecx + 4], ebx
    DB 08Dh,084h,090h,0C4h,000h,000h,000h ; 00003811 lea eax, [eax + edx*4 + 0xc4]
    DB 08Dh,04Fh,0E0h ; 00003818 lea ecx, [edi - 0x20]
    DB 0BAh,000h,000h,000h,080h ; 0000381B mov edx, 0x80000000
    DB 0D3h,0EAh ; 00003820 shr edx, cl
    DB 009h,010h ; 00003822 or dword ptr [eax], edx
    DB 08Bh,055h,00Ch ; 00003824 mov edx, dword ptr [ebp + 0xc]
    DB 08Bh,04Dh,0FCh ; 00003827 mov ecx, dword ptr [ebp - 4]
    DB 08Dh,044h,032h,0FCh ; 0000382A lea eax, [edx + esi - 4]
    DB 089h,008h ; 0000382E mov dword ptr [eax], ecx
    DB 089h,04Ch,001h,0FCh ; 00003830 mov dword ptr [ecx + eax - 4], ecx
    DB 0EBh,003h ; 00003834 jmp 0x3839
    DB 08Bh,055h,00Ch ; 00003836 mov edx, dword ptr [ebp + 0xc]
    DB 08Dh,046h,001h ; 00003839 lea eax, [esi + 1]
    DB 089h,042h,0FCh ; 0000383C mov dword ptr [edx - 4], eax
    DB 089h,044h,032h,0F8h ; 0000383F mov dword ptr [edx + esi - 8], eax
    DB 0E9h,03Ch,001h,000h,000h ; 00003843 jmp 0x3984
    DB 033h,0C0h ; 00003848 xor eax, eax
    DB 0E9h,038h,001h,000h,000h ; 0000384A jmp 0x3987
    DB 00Fh,08Dh,02Fh,001h,000h,000h ; 0000384F jge 0x3984
    DB 08Bh,05Dh,00Ch ; 00003855 mov ebx, dword ptr [ebp + 0xc]
    DB 029h,075h,010h ; 00003858 sub dword ptr [ebp + 0x10], esi
    DB 08Dh,04Eh,001h ; 0000385B lea ecx, [esi + 1]
    DB 089h,04Bh,0FCh ; 0000385E mov dword ptr [ebx - 4], ecx
    DB 08Dh,05Ch,033h,0FCh ; 00003861 lea ebx, [ebx + esi - 4]
    DB 08Bh,075h,010h ; 00003865 mov esi, dword ptr [ebp + 0x10]
    DB 0C1h,0FEh,004h ; 00003868 sar esi, 4
    DB 04Eh ; 0000386B dec esi
    DB 083h,0FEh,03Fh ; 0000386C cmp esi, 0x3f
    DB 089h,05Dh,00Ch ; 0000386F mov dword ptr [ebp + 0xc], ebx
    DB 089h,04Bh,0FCh ; 00003872 mov dword ptr [ebx - 4], ecx
    DB 076h,003h ; 00003875 jbe 0x387a
    DB 06Ah,03Fh ; 00003877 push 0x3f
    DB 05Eh ; 00003879 pop esi
    DB 0F6h,045h,0FCh,001h ; 0000387A test byte ptr [ebp - 4], 1
    DB 00Fh,085h,080h,000h,000h,000h ; 0000387E jne 0x3904
    DB 08Bh,075h,0FCh ; 00003884 mov esi, dword ptr [ebp - 4]
    DB 0C1h,0FEh,004h ; 00003887 sar esi, 4
    DB 04Eh ; 0000388A dec esi
    DB 083h,0FEh,03Fh ; 0000388B cmp esi, 0x3f
    DB 076h,003h ; 0000388E jbe 0x3893
    DB 06Ah,03Fh ; 00003890 push 0x3f
    DB 05Eh ; 00003892 pop esi
    DB 08Bh,04Fh,004h ; 00003893 mov ecx, dword ptr [edi + 4]
    DB 03Bh,04Fh,008h ; 00003896 cmp ecx, dword ptr [edi + 8]
    DB 075h,042h ; 00003899 jne 0x38dd
    DB 083h,0FEh,020h ; 0000389B cmp esi, 0x20
    DB 0BBh,000h,000h,000h,080h ; 0000389E mov ebx, 0x80000000
    DB 073h,019h ; 000038A3 jae 0x38be
    DB 08Bh,0CEh ; 000038A5 mov ecx, esi
    DB 0D3h,0EBh ; 000038A7 shr ebx, cl
    DB 08Dh,074h,006h,004h ; 000038A9 lea esi, [esi + eax + 4]
    DB 0F7h,0D3h ; 000038AD not ebx
    DB 021h,05Ch,090h,044h ; 000038AF and dword ptr [eax + edx*4 + 0x44], ebx
    DB 0FEh,00Eh ; 000038B3 dec byte ptr [esi]
    DB 075h,023h ; 000038B5 jne 0x38da
    DB 08Bh,04Dh,008h ; 000038B7 mov ecx, dword ptr [ebp + 8]
    DB 021h,019h ; 000038BA and dword ptr [ecx], ebx
    DB 0EBh,01Ch ; 000038BC jmp 0x38da
    DB 08Dh,04Eh,0E0h ; 000038BE lea ecx, [esi - 0x20]
    DB 0D3h,0EBh ; 000038C1 shr ebx, cl
    DB 08Dh,04Ch,006h,004h ; 000038C3 lea ecx, [esi + eax + 4]
    DB 0F7h,0D3h ; 000038C7 not ebx
    DB 021h,09Ch,090h,0C4h,000h,000h,000h ; 000038C9 and dword ptr [eax + edx*4 + 0xc4], ebx
    DB 0FEh,009h ; 000038D0 dec byte ptr [ecx]
    DB 075h,006h ; 000038D2 jne 0x38da
    DB 08Bh,04Dh,008h ; 000038D4 mov ecx, dword ptr [ebp + 8]
    DB 021h,059h,004h ; 000038D7 and dword ptr [ecx + 4], ebx
    DB 08Bh,05Dh,00Ch ; 000038DA mov ebx, dword ptr [ebp + 0xc]
    DB 08Bh,04Fh,008h ; 000038DD mov ecx, dword ptr [edi + 8]
    DB 08Bh,077h,004h ; 000038E0 mov esi, dword ptr [edi + 4]
    DB 089h,071h,004h ; 000038E3 mov dword ptr [ecx + 4], esi
    DB 08Bh,077h,008h ; 000038E6 mov esi, dword ptr [edi + 8]
    DB 08Bh,04Fh,004h ; 000038E9 mov ecx, dword ptr [edi + 4]
    DB 089h,071h,008h ; 000038EC mov dword ptr [ecx + 8], esi
    DB 08Bh,075h,010h ; 000038EF mov esi, dword ptr [ebp + 0x10]
    DB 003h,075h,0FCh ; 000038F2 add esi, dword ptr [ebp - 4]
    DB 089h,075h,010h ; 000038F5 mov dword ptr [ebp + 0x10], esi
    DB 0C1h,0FEh,004h ; 000038F8 sar esi, 4
    DB 04Eh ; 000038FB dec esi
    DB 083h,0FEh,03Fh ; 000038FC cmp esi, 0x3f
    DB 076h,003h ; 000038FF jbe 0x3904
    DB 06Ah,03Fh ; 00003901 push 0x3f
    DB 05Eh ; 00003903 pop esi
    DB 08Bh,04Dh,0F4h ; 00003904 mov ecx, dword ptr [ebp - 0xc]
    DB 08Dh,00Ch,0F1h ; 00003907 lea ecx, [ecx + esi*8]
    DB 08Bh,079h,004h ; 0000390A mov edi, dword ptr [ecx + 4]
    DB 089h,04Bh,008h ; 0000390D mov dword ptr [ebx + 8], ecx
    DB 089h,07Bh,004h ; 00003910 mov dword ptr [ebx + 4], edi
    DB 089h,059h,004h ; 00003913 mov dword ptr [ecx + 4], ebx
    DB 08Bh,04Bh,004h ; 00003916 mov ecx, dword ptr [ebx + 4]
    DB 089h,059h,008h ; 00003919 mov dword ptr [ecx + 8], ebx
    DB 08Bh,04Bh,004h ; 0000391C mov ecx, dword ptr [ebx + 4]
    DB 03Bh,04Bh,008h ; 0000391F cmp ecx, dword ptr [ebx + 8]
    DB 075h,057h ; 00003922 jne 0x397b
    DB 08Ah,04Ch,006h,004h ; 00003924 mov cl, byte ptr [esi + eax + 4]
    DB 088h,04Dh,00Fh ; 00003928 mov byte ptr [ebp + 0xf], cl
    DB 0FEh,0C1h ; 0000392B inc cl
    DB 083h,0FEh,020h ; 0000392D cmp esi, 0x20
    DB 088h,04Ch,006h,004h ; 00003930 mov byte ptr [esi + eax + 4], cl
    DB 073h,01Ch ; 00003934 jae 0x3952
    DB 080h,07Dh,00Fh,000h ; 00003936 cmp byte ptr [ebp + 0xf], 0
    DB 075h,00Eh ; 0000393A jne 0x394a
    DB 08Bh,0CEh ; 0000393C mov ecx, esi
    DB 0BFh,000h,000h,000h,080h ; 0000393E mov edi, 0x80000000
    DB 0D3h,0EFh ; 00003943 shr edi, cl
    DB 08Bh,04Dh,008h ; 00003945 mov ecx, dword ptr [ebp + 8]
    DB 009h,039h ; 00003948 or dword ptr [ecx], edi
    DB 08Dh,044h,090h,044h ; 0000394A lea eax, [eax + edx*4 + 0x44]
    DB 08Bh,0CEh ; 0000394E mov ecx, esi
    DB 0EBh,020h ; 00003950 jmp 0x3972
    DB 080h,07Dh,00Fh,000h ; 00003952 cmp byte ptr [ebp + 0xf], 0
    DB 075h,010h ; 00003956 jne 0x3968
    DB 08Dh,04Eh,0E0h ; 00003958 lea ecx, [esi - 0x20]
    DB 0BFh,000h,000h,000h,080h ; 0000395B mov edi, 0x80000000
    DB 0D3h,0EFh ; 00003960 shr edi, cl
    DB 08Bh,04Dh,008h ; 00003962 mov ecx, dword ptr [ebp + 8]
    DB 009h,079h,004h ; 00003965 or dword ptr [ecx + 4], edi
    DB 08Dh,084h,090h,0C4h,000h,000h,000h ; 00003968 lea eax, [eax + edx*4 + 0xc4]
    DB 08Dh,04Eh,0E0h ; 0000396F lea ecx, [esi - 0x20]
    DB 0BAh,000h,000h,000h,080h ; 00003972 mov edx, 0x80000000
    DB 0D3h,0EAh ; 00003977 shr edx, cl
    DB 009h,010h ; 00003979 or dword ptr [eax], edx
    DB 08Bh,045h,010h ; 0000397B mov eax, dword ptr [ebp + 0x10]
    DB 089h,003h ; 0000397E mov dword ptr [ebx], eax
    DB 089h,044h,018h,0FCh ; 00003980 mov dword ptr [eax + ebx - 4], eax
    DB 033h,0C0h ; 00003984 xor eax, eax
    DB 040h ; 00003986 inc eax
    DB 05Fh ; 00003987 pop edi
    DB 05Eh ; 00003988 pop esi
    DB 05Bh ; 00003989 pop ebx
    DB 0C9h ; 0000398A leave
    DB 0C3h ; 0000398B ret
    DB 055h ; 0000398C push ebp
    DB 08Bh,0ECh ; 0000398D mov ebp, esp
    DB 083h,0ECh,014h ; 0000398F sub esp, 0x14
    DB 08Bh,04Dh,008h ; 00003992 mov ecx, dword ptr [ebp + 8]
    DB 0A1h,0CCh,0A5h,000h,010h ; 00003995 mov eax, dword ptr [0x1000a5cc]
    DB 08Bh,015h,0D0h,0A5h,000h,010h ; 0000399A mov edx, dword ptr [0x1000a5d0]
    DB 083h,0C1h,017h ; 000039A0 add ecx, 0x17
    DB 083h,0E1h,0F0h ; 000039A3 and ecx, 0xfffffff0
    DB 053h ; 000039A6 push ebx
    DB 089h,04Dh,0F0h ; 000039A7 mov dword ptr [ebp - 0x10], ecx
    DB 0C1h,0F9h,004h ; 000039AA sar ecx, 4
    DB 056h ; 000039AD push esi
    DB 08Dh,004h,080h ; 000039AE lea eax, [eax + eax*4]
    DB 057h ; 000039B1 push edi
    DB 049h ; 000039B2 dec ecx
    DB 083h,0F9h,020h ; 000039B3 cmp ecx, 0x20
    DB 08Dh,03Ch,082h ; 000039B6 lea edi, [edx + eax*4]
    DB 089h,07Dh,0FCh ; 000039B9 mov dword ptr [ebp - 4], edi
    DB 07Dh,00Bh ; 000039BC jge 0x39c9
    DB 083h,0CEh,0FFh ; 000039BE or esi, 0xffffffff
    DB 0D3h,0EEh ; 000039C1 shr esi, cl
    DB 083h,04Dh,0F8h,0FFh ; 000039C3 or dword ptr [ebp - 8], 0xffffffff
    DB 0EBh,00Dh ; 000039C7 jmp 0x39d6
    DB 083h,0C1h,0E0h ; 000039C9 add ecx, -0x20
    DB 083h,0C8h,0FFh ; 000039CC or eax, 0xffffffff
    DB 033h,0F6h ; 000039CF xor esi, esi
    DB 0D3h,0E8h ; 000039D1 shr eax, cl
    DB 089h,045h,0F8h ; 000039D3 mov dword ptr [ebp - 8], eax
    DB 0A1h,0D8h,0A5h,000h,010h ; 000039D6 mov eax, dword ptr [0x1000a5d8]
    DB 08Bh,0D8h ; 000039DB mov ebx, eax
    DB 089h,075h,0F4h ; 000039DD mov dword ptr [ebp - 0xc], esi
    DB 03Bh,0DFh ; 000039E0 cmp ebx, edi
    DB 0EBh,014h ; 000039E2 jmp 0x39f8
    DB 08Bh,04Bh,004h ; 000039E4 mov ecx, dword ptr [ebx + 4]
    DB 08Bh,03Bh ; 000039E7 mov edi, dword ptr [ebx]
    DB 023h,04Dh,0F8h ; 000039E9 and ecx, dword ptr [ebp - 8]
    DB 023h,0FEh ; 000039EC and edi, esi
    DB 00Bh,0CFh ; 000039EE or ecx, edi
    DB 075h,00Bh ; 000039F0 jne 0x39fd
    DB 083h,0C3h,014h ; 000039F2 add ebx, 0x14
    DB 03Bh,05Dh,0FCh ; 000039F5 cmp ebx, dword ptr [ebp - 4]
    DB 089h,05Dh,008h ; 000039F8 mov dword ptr [ebp + 8], ebx
    DB 072h,0E7h ; 000039FB jb 0x39e4
    DB 03Bh,05Dh,0FCh ; 000039FD cmp ebx, dword ptr [ebp - 4]
    DB 075h,024h ; 00003A00 jne 0x3a26
    DB 08Bh,0DAh ; 00003A02 mov ebx, edx
    DB 0EBh,011h ; 00003A04 jmp 0x3a17
    DB 08Bh,04Bh,004h ; 00003A06 mov ecx, dword ptr [ebx + 4]
    DB 08Bh,03Bh ; 00003A09 mov edi, dword ptr [ebx]
    DB 023h,04Dh,0F8h ; 00003A0B and ecx, dword ptr [ebp - 8]
    DB 023h,0FEh ; 00003A0E and edi, esi
    DB 00Bh,0CFh ; 00003A10 or ecx, edi
    DB 075h,00Ah ; 00003A12 jne 0x3a1e
    DB 083h,0C3h,014h ; 00003A14 add ebx, 0x14
    DB 03Bh,0D8h ; 00003A17 cmp ebx, eax
    DB 089h,05Dh,008h ; 00003A19 mov dword ptr [ebp + 8], ebx
    DB 072h,0E8h ; 00003A1C jb 0x3a06
    DB 03Bh,0D8h ; 00003A1E cmp ebx, eax
    DB 00Fh,084h,094h,000h,000h,000h ; 00003A20 je 0x3aba
    DB 089h,01Dh,0D8h,0A5h,000h,010h ; 00003A26 mov dword ptr [0x1000a5d8], ebx
    DB 08Bh,043h,010h ; 00003A2C mov eax, dword ptr [ebx + 0x10]
    DB 08Bh,010h ; 00003A2F mov edx, dword ptr [eax]
    DB 083h,0FAh,0FFh ; 00003A31 cmp edx, -1
    DB 089h,055h,0FCh ; 00003A34 mov dword ptr [ebp - 4], edx
    DB 074h,014h ; 00003A37 je 0x3a4d
    DB 08Bh,08Ch,090h,0C4h,000h,000h,000h ; 00003A39 mov ecx, dword ptr [eax + edx*4 + 0xc4]
    DB 08Bh,07Ch,090h,044h ; 00003A40 mov edi, dword ptr [eax + edx*4 + 0x44]
    DB 023h,04Dh,0F8h ; 00003A44 and ecx, dword ptr [ebp - 8]
    DB 023h,0FEh ; 00003A47 and edi, esi
    DB 00Bh,0CFh ; 00003A49 or ecx, edi
    DB 075h,036h ; 00003A4B jne 0x3a83
    DB 08Bh,090h,0C4h,000h,000h,000h ; 00003A4D mov edx, dword ptr [eax + 0xc4]
    DB 023h,055h,0F8h ; 00003A53 and edx, dword ptr [ebp - 8]
    DB 083h,065h,0FCh,000h ; 00003A56 and dword ptr [ebp - 4], 0
    DB 08Dh,048h,044h ; 00003A5A lea ecx, [eax + 0x44]
    DB 08Bh,031h ; 00003A5D mov esi, dword ptr [ecx]
    DB 023h,075h,0F4h ; 00003A5F and esi, dword ptr [ebp - 0xc]
    DB 00Bh,0D6h ; 00003A62 or edx, esi
    DB 08Bh,075h,0F4h ; 00003A64 mov esi, dword ptr [ebp - 0xc]
    DB 075h,017h ; 00003A67 jne 0x3a80
    DB 08Bh,091h,084h,000h,000h,000h ; 00003A69 mov edx, dword ptr [ecx + 0x84]
    DB 023h,055h,0F8h ; 00003A6F and edx, dword ptr [ebp - 8]
    DB 0FFh,045h,0FCh ; 00003A72 inc dword ptr [ebp - 4]
    DB 083h,0C1h,004h ; 00003A75 add ecx, 4
    DB 08Bh,039h ; 00003A78 mov edi, dword ptr [ecx]
    DB 023h,0FEh ; 00003A7A and edi, esi
    DB 00Bh,0D7h ; 00003A7C or edx, edi
    DB 074h,0E9h ; 00003A7E je 0x3a69
    DB 08Bh,055h,0FCh ; 00003A80 mov edx, dword ptr [ebp - 4]
    DB 08Bh,0CAh ; 00003A83 mov ecx, edx
    DB 069h,0C9h,004h,002h,000h,000h ; 00003A85 imul ecx, ecx, 0x204
    DB 08Dh,08Ch,001h,044h,001h,000h,000h ; 00003A8B lea ecx, [ecx + eax + 0x144]
    DB 089h,04Dh,0F4h ; 00003A92 mov dword ptr [ebp - 0xc], ecx
    DB 08Bh,04Ch,090h,044h ; 00003A95 mov ecx, dword ptr [eax + edx*4 + 0x44]
    DB 033h,0FFh ; 00003A99 xor edi, edi
    DB 023h,0CEh ; 00003A9B and ecx, esi
    DB 075h,06Dh ; 00003A9D jne 0x3b0c
    DB 08Bh,08Ch,090h,0C4h,000h,000h,000h ; 00003A9F mov ecx, dword ptr [eax + edx*4 + 0xc4]
    DB 023h,04Dh,0F8h ; 00003AA6 and ecx, dword ptr [ebp - 8]
    DB 06Ah,020h ; 00003AA9 push 0x20
    DB 05Fh ; 00003AAB pop edi
    DB 0EBh,05Eh ; 00003AAC jmp 0x3b0c
    DB 083h,07Bh,008h,000h ; 00003AAE cmp dword ptr [ebx + 8], 0
    DB 075h,00Bh ; 00003AB2 jne 0x3abf
    DB 083h,0C3h,014h ; 00003AB4 add ebx, 0x14
    DB 089h,05Dh,008h ; 00003AB7 mov dword ptr [ebp + 8], ebx
    DB 03Bh,05Dh,0FCh ; 00003ABA cmp ebx, dword ptr [ebp - 4]
    DB 072h,0EFh ; 00003ABD jb 0x3aae
    DB 03Bh,05Dh,0FCh ; 00003ABF cmp ebx, dword ptr [ebp - 4]
    DB 075h,026h ; 00003AC2 jne 0x3aea
    DB 08Bh,0DAh ; 00003AC4 mov ebx, edx
    DB 0EBh,009h ; 00003AC6 jmp 0x3ad1
    DB 083h,07Bh,008h,000h ; 00003AC8 cmp dword ptr [ebx + 8], 0
    DB 075h,00Ah ; 00003ACC jne 0x3ad8
    DB 083h,0C3h,014h ; 00003ACE add ebx, 0x14
    DB 03Bh,0D8h ; 00003AD1 cmp ebx, eax
    DB 089h,05Dh,008h ; 00003AD3 mov dword ptr [ebp + 8], ebx
    DB 072h,0F0h ; 00003AD6 jb 0x3ac8
    DB 03Bh,0D8h ; 00003AD8 cmp ebx, eax
    DB 075h,00Eh ; 00003ADA jne 0x3aea
    DB 0E8h,00Fh,0FAh,0FFh,0FFh ; 00003ADC call 0x34f0
    DB 08Bh,0D8h ; 00003AE1 mov ebx, eax
    DB 085h,0DBh ; 00003AE3 test ebx, ebx
    DB 089h,05Dh,008h ; 00003AE5 mov dword ptr [ebp + 8], ebx
    DB 074h,018h ; 00003AE8 je 0x3b02
    DB 053h ; 00003AEA push ebx
    DB 0E8h,0B7h,0FAh,0FFh,0FFh ; 00003AEB call 0x35a7
    DB 059h ; 00003AF0 pop ecx
    DB 08Bh,04Bh,010h ; 00003AF1 mov ecx, dword ptr [ebx + 0x10]
    DB 089h,001h ; 00003AF4 mov dword ptr [ecx], eax
    DB 08Bh,043h,010h ; 00003AF6 mov eax, dword ptr [ebx + 0x10]
    DB 083h,038h,0FFh ; 00003AF9 cmp dword ptr [eax], -1
    DB 00Fh,085h,024h,0FFh,0FFh,0FFh ; 00003AFC jne 0x3a26
    DB 033h,0C0h ; 00003B02 xor eax, eax
    DB 0E9h,07Ah,001h,000h,000h ; 00003B04 jmp 0x3c83
    DB 0D1h,0E1h ; 00003B09 shl ecx, 1
    DB 047h ; 00003B0B inc edi
    DB 085h,0C9h ; 00003B0C test ecx, ecx
    DB 07Dh,0F9h ; 00003B0E jge 0x3b09
    DB 08Bh,04Dh,0F4h ; 00003B10 mov ecx, dword ptr [ebp - 0xc]
    DB 08Bh,054h,0F9h,004h ; 00003B13 mov edx, dword ptr [ecx + edi*8 + 4]
    DB 08Bh,00Ah ; 00003B17 mov ecx, dword ptr [edx]
    DB 02Bh,04Dh,0F0h ; 00003B19 sub ecx, dword ptr [ebp - 0x10]
    DB 08Bh,0F1h ; 00003B1C mov esi, ecx
    DB 0C1h,0FEh,004h ; 00003B1E sar esi, 4
    DB 04Eh ; 00003B21 dec esi
    DB 083h,0FEh,03Fh ; 00003B22 cmp esi, 0x3f
    DB 089h,04Dh,0F8h ; 00003B25 mov dword ptr [ebp - 8], ecx
    DB 07Eh,003h ; 00003B28 jle 0x3b2d
    DB 06Ah,03Fh ; 00003B2A push 0x3f
    DB 05Eh ; 00003B2C pop esi
    DB 03Bh,0F7h ; 00003B2D cmp esi, edi
    DB 00Fh,084h,001h,001h,000h,000h ; 00003B2F je 0x3c36
    DB 08Bh,04Ah,004h ; 00003B35 mov ecx, dword ptr [edx + 4]
    DB 03Bh,04Ah,008h ; 00003B38 cmp ecx, dword ptr [edx + 8]
    DB 075h,05Ch ; 00003B3B jne 0x3b99
    DB 083h,0FFh,020h ; 00003B3D cmp edi, 0x20
    DB 0BBh,000h,000h,000h,080h ; 00003B40 mov ebx, 0x80000000
    DB 07Dh,026h ; 00003B45 jge 0x3b6d
    DB 08Bh,0CFh ; 00003B47 mov ecx, edi
    DB 0D3h,0EBh ; 00003B49 shr ebx, cl
    DB 08Bh,04Dh,0FCh ; 00003B4B mov ecx, dword ptr [ebp - 4]
    DB 08Dh,07Ch,038h,004h ; 00003B4E lea edi, [eax + edi + 4]
    DB 0F7h,0D3h ; 00003B52 not ebx
    DB 089h,05Dh,0ECh ; 00003B54 mov dword ptr [ebp - 0x14], ebx
    DB 023h,05Ch,088h,044h ; 00003B57 and ebx, dword ptr [eax + ecx*4 + 0x44]
    DB 089h,05Ch,088h,044h ; 00003B5B mov dword ptr [eax + ecx*4 + 0x44], ebx
    DB 0FEh,00Fh ; 00003B5F dec byte ptr [edi]
    DB 075h,033h ; 00003B61 jne 0x3b96
    DB 08Bh,04Dh,0ECh ; 00003B63 mov ecx, dword ptr [ebp - 0x14]
    DB 08Bh,05Dh,008h ; 00003B66 mov ebx, dword ptr [ebp + 8]
    DB 021h,00Bh ; 00003B69 and dword ptr [ebx], ecx
    DB 0EBh,02Ch ; 00003B6B jmp 0x3b99
    DB 08Dh,04Fh,0E0h ; 00003B6D lea ecx, [edi - 0x20]
    DB 0D3h,0EBh ; 00003B70 shr ebx, cl
    DB 08Bh,04Dh,0FCh ; 00003B72 mov ecx, dword ptr [ebp - 4]
    DB 08Dh,08Ch,088h,0C4h,000h,000h,000h ; 00003B75 lea ecx, [eax + ecx*4 + 0xc4]
    DB 08Dh,07Ch,038h,004h ; 00003B7C lea edi, [eax + edi + 4]
    DB 0F7h,0D3h ; 00003B80 not ebx
    DB 021h,019h ; 00003B82 and dword ptr [ecx], ebx
    DB 0FEh,00Fh ; 00003B84 dec byte ptr [edi]
    DB 089h,05Dh,0ECh ; 00003B86 mov dword ptr [ebp - 0x14], ebx
    DB 075h,00Bh ; 00003B89 jne 0x3b96
    DB 08Bh,05Dh,008h ; 00003B8B mov ebx, dword ptr [ebp + 8]
    DB 08Bh,04Dh,0ECh ; 00003B8E mov ecx, dword ptr [ebp - 0x14]
    DB 021h,04Bh,004h ; 00003B91 and dword ptr [ebx + 4], ecx
    DB 0EBh,003h ; 00003B94 jmp 0x3b99
    DB 08Bh,05Dh,008h ; 00003B96 mov ebx, dword ptr [ebp + 8]
    DB 083h,07Dh,0F8h,000h ; 00003B99 cmp dword ptr [ebp - 8], 0
    DB 08Bh,04Ah,008h ; 00003B9D mov ecx, dword ptr [edx + 8]
    DB 08Bh,07Ah,004h ; 00003BA0 mov edi, dword ptr [edx + 4]
    DB 089h,079h,004h ; 00003BA3 mov dword ptr [ecx + 4], edi
    DB 08Bh,04Ah,004h ; 00003BA6 mov ecx, dword ptr [edx + 4]
    DB 08Bh,07Ah,008h ; 00003BA9 mov edi, dword ptr [edx + 8]
    DB 089h,079h,008h ; 00003BAC mov dword ptr [ecx + 8], edi
    DB 00Fh,084h,08Dh,000h,000h,000h ; 00003BAF je 0x3c42
    DB 08Bh,04Dh,0F4h ; 00003BB5 mov ecx, dword ptr [ebp - 0xc]
    DB 08Dh,00Ch,0F1h ; 00003BB8 lea ecx, [ecx + esi*8]
    DB 08Bh,079h,004h ; 00003BBB mov edi, dword ptr [ecx + 4]
    DB 089h,04Ah,008h ; 00003BBE mov dword ptr [edx + 8], ecx
    DB 089h,07Ah,004h ; 00003BC1 mov dword ptr [edx + 4], edi
    DB 089h,051h,004h ; 00003BC4 mov dword ptr [ecx + 4], edx
    DB 08Bh,04Ah,004h ; 00003BC7 mov ecx, dword ptr [edx + 4]
    DB 089h,051h,008h ; 00003BCA mov dword ptr [ecx + 8], edx
    DB 08Bh,04Ah,004h ; 00003BCD mov ecx, dword ptr [edx + 4]
    DB 03Bh,04Ah,008h ; 00003BD0 cmp ecx, dword ptr [edx + 8]
    DB 075h,05Eh ; 00003BD3 jne 0x3c33
    DB 08Ah,04Ch,006h,004h ; 00003BD5 mov cl, byte ptr [esi + eax + 4]
    DB 088h,04Dh,00Bh ; 00003BD9 mov byte ptr [ebp + 0xb], cl
    DB 0FEh,0C1h ; 00003BDC inc cl
    DB 083h,0FEh,020h ; 00003BDE cmp esi, 0x20
    DB 088h,04Ch,006h,004h ; 00003BE1 mov byte ptr [esi + eax + 4], cl
    DB 07Dh,023h ; 00003BE5 jge 0x3c0a
    DB 080h,07Dh,00Bh,000h ; 00003BE7 cmp byte ptr [ebp + 0xb], 0
    DB 075h,00Bh ; 00003BEB jne 0x3bf8
    DB 0BFh,000h,000h,000h,080h ; 00003BED mov edi, 0x80000000
    DB 08Bh,0CEh ; 00003BF2 mov ecx, esi
    DB 0D3h,0EFh ; 00003BF4 shr edi, cl
    DB 009h,03Bh ; 00003BF6 or dword ptr [ebx], edi
    DB 08Bh,0CEh ; 00003BF8 mov ecx, esi
    DB 0BFh,000h,000h,000h,080h ; 00003BFA mov edi, 0x80000000
    DB 0D3h,0EFh ; 00003BFF shr edi, cl
    DB 08Bh,04Dh,0FCh ; 00003C01 mov ecx, dword ptr [ebp - 4]
    DB 009h,07Ch,088h,044h ; 00003C04 or dword ptr [eax + ecx*4 + 0x44], edi
    DB 0EBh,029h ; 00003C08 jmp 0x3c33
    DB 080h,07Dh,00Bh,000h ; 00003C0A cmp byte ptr [ebp + 0xb], 0
    DB 075h,00Dh ; 00003C0E jne 0x3c1d
    DB 08Dh,04Eh,0E0h ; 00003C10 lea ecx, [esi - 0x20]
    DB 0BFh,000h,000h,000h,080h ; 00003C13 mov edi, 0x80000000
    DB 0D3h,0EFh ; 00003C18 shr edi, cl
    DB 009h,07Bh,004h ; 00003C1A or dword ptr [ebx + 4], edi
    DB 08Bh,04Dh,0FCh ; 00003C1D mov ecx, dword ptr [ebp - 4]
    DB 08Dh,0BCh,088h,0C4h,000h,000h,000h ; 00003C20 lea edi, [eax + ecx*4 + 0xc4]
    DB 08Dh,04Eh,0E0h ; 00003C27 lea ecx, [esi - 0x20]
    DB 0BEh,000h,000h,000h,080h ; 00003C2A mov esi, 0x80000000
    DB 0D3h,0EEh ; 00003C2F shr esi, cl
    DB 009h,037h ; 00003C31 or dword ptr [edi], esi
    DB 08Bh,04Dh,0F8h ; 00003C33 mov ecx, dword ptr [ebp - 8]
    DB 085h,0C9h ; 00003C36 test ecx, ecx
    DB 074h,00Bh ; 00003C38 je 0x3c45
    DB 089h,00Ah ; 00003C3A mov dword ptr [edx], ecx
    DB 089h,04Ch,011h,0FCh ; 00003C3C mov dword ptr [ecx + edx - 4], ecx
    DB 0EBh,003h ; 00003C40 jmp 0x3c45
    DB 08Bh,04Dh,0F8h ; 00003C42 mov ecx, dword ptr [ebp - 8]
    DB 08Bh,075h,0F0h ; 00003C45 mov esi, dword ptr [ebp - 0x10]
    DB 003h,0D1h ; 00003C48 add edx, ecx
    DB 08Dh,04Eh,001h ; 00003C4A lea ecx, [esi + 1]
    DB 089h,00Ah ; 00003C4D mov dword ptr [edx], ecx
    DB 089h,04Ch,032h,0FCh ; 00003C4F mov dword ptr [edx + esi - 4], ecx
    DB 08Bh,075h,0F4h ; 00003C53 mov esi, dword ptr [ebp - 0xc]
    DB 08Bh,00Eh ; 00003C56 mov ecx, dword ptr [esi]
    DB 085h,0C9h ; 00003C58 test ecx, ecx
    DB 08Dh,079h,001h ; 00003C5A lea edi, [ecx + 1]
    DB 089h,03Eh ; 00003C5D mov dword ptr [esi], edi
    DB 075h,01Ah ; 00003C5F jne 0x3c7b
    DB 03Bh,01Dh,0C8h,0A5h,000h,010h ; 00003C61 cmp ebx, dword ptr [0x1000a5c8]
    DB 075h,012h ; 00003C67 jne 0x3c7b
    DB 08Bh,04Dh,0FCh ; 00003C69 mov ecx, dword ptr [ebp - 4]
    DB 03Bh,00Dh,0E0h,0A5h,000h,010h ; 00003C6C cmp ecx, dword ptr [0x1000a5e0]
    DB 075h,007h ; 00003C72 jne 0x3c7b
    DB 083h,025h,0C8h,0A5h,000h,010h,000h ; 00003C74 and dword ptr [0x1000a5c8], 0
    DB 08Bh,04Dh,0FCh ; 00003C7B mov ecx, dword ptr [ebp - 4]
    DB 089h,008h ; 00003C7E mov dword ptr [eax], ecx
    DB 08Dh,042h,004h ; 00003C80 lea eax, [edx + 4]
    DB 05Fh ; 00003C83 pop edi
    DB 05Eh ; 00003C84 pop esi
    DB 05Bh ; 00003C85 pop ebx
    DB 0C9h ; 00003C86 leave
    DB 0C3h ; 00003C87 ret
    DB 0A1h,000h,0A4h,000h,010h ; 00003C88 mov eax, dword ptr [0x1000a400]
    DB 085h,0C0h ; 00003C8D test eax, eax
    DB 074h,00Fh ; 00003C8F je 0x3ca0
    DB 0FFh,074h,024h,004h ; 00003C91 push dword ptr [esp + 4]
    DB 0FFh,0D0h ; 00003C95 call eax
    DB 085h,0C0h ; 00003C97 test eax, eax
    DB 059h ; 00003C99 pop ecx
    DB 074h,004h ; 00003C9A je 0x3ca0
    DB 033h,0C0h ; 00003C9C xor eax, eax
    DB 040h ; 00003C9E inc eax
    DB 0C3h ; 00003C9F ret
    DB 033h,0C0h ; 00003CA0 xor eax, eax
    DB 0C3h ; 00003CA2 ret
    DB 0CCh ; 00003CA3 int3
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
    DB 08Bh,054h,024h,00Ch ; 00003CB0 mov edx, dword ptr [esp + 0xc]
    DB 08Bh,04Ch,024h,004h ; 00003CB4 mov ecx, dword ptr [esp + 4]
    DB 085h,0D2h ; 00003CB8 test edx, edx
    DB 074h,04Fh ; 00003CBA je 0x3d0b
    DB 033h,0C0h ; 00003CBC xor eax, eax
    DB 08Ah,044h,024h,008h ; 00003CBE mov al, byte ptr [esp + 8]
    DB 057h ; 00003CC2 push edi
    DB 08Bh,0F9h ; 00003CC3 mov edi, ecx
    DB 083h,0FAh,004h ; 00003CC5 cmp edx, 4
    DB 072h,031h ; 00003CC8 jb 0x3cfb
    DB 0F7h,0D9h ; 00003CCA neg ecx
    DB 083h,0E1h,003h ; 00003CCC and ecx, 3
    DB 074h,00Ch ; 00003CCF je 0x3cdd
    DB 02Bh,0D1h ; 00003CD1 sub edx, ecx
    DB 088h,007h ; 00003CD3 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 00003CD5 add edi, 1
    DB 083h,0E9h,001h ; 00003CD8 sub ecx, 1
    DB 075h,0F6h ; 00003CDB jne 0x3cd3
    DB 08Bh,0C8h ; 00003CDD mov ecx, eax
    DB 0C1h,0E0h,008h ; 00003CDF shl eax, 8
    DB 003h,0C1h ; 00003CE2 add eax, ecx
    DB 08Bh,0C8h ; 00003CE4 mov ecx, eax
    DB 0C1h,0E0h,010h ; 00003CE6 shl eax, 0x10
    DB 003h,0C1h ; 00003CE9 add eax, ecx
    DB 08Bh,0CAh ; 00003CEB mov ecx, edx
    DB 083h,0E2h,003h ; 00003CED and edx, 3
    DB 0C1h,0E9h,002h ; 00003CF0 shr ecx, 2
    DB 074h,006h ; 00003CF3 je 0x3cfb
    DB 0F3h,0ABh ; 00003CF5 rep stosd dword ptr es:[edi], eax
    DB 085h,0D2h ; 00003CF7 test edx, edx
    DB 074h,00Ah ; 00003CF9 je 0x3d05
    DB 088h,007h ; 00003CFB mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 00003CFD add edi, 1
    DB 083h,0EAh,001h ; 00003D00 sub edx, 1
    DB 075h,0F6h ; 00003D03 jne 0x3cfb
    DB 08Bh,044h,024h,008h ; 00003D05 mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003D09 pop edi
    DB 0C3h ; 00003D0A ret
    DB 08Bh,044h,024h,004h ; 00003D0B mov eax, dword ptr [esp + 4]
    DB 0C3h ; 00003D0F ret
    DB 0FFh,074h,024h,004h ; 00003D10 push dword ptr [esp + 4]
    DB 0FFh,015h,0B8h,070h,000h,010h ; 00003D14 call dword ptr [0x100070b8]
    DB 033h,0C0h ; 00003D1A xor eax, eax
    DB 040h ; 00003D1C inc eax
    DB 0C2h,008h,000h ; 00003D1D ret 8
    DB 06Ah,010h ; 00003D20 push 0x10
    DB 068h,080h,078h,000h,010h ; 00003D22 push 0x10007880
    DB 0E8h,010h,0E8h,0FFh,0FFh ; 00003D27 call 0x253c
    DB 0A1h,008h,0A4h,000h,010h ; 00003D2C mov eax, dword ptr [0x1000a408]
    DB 085h,0C0h ; 00003D31 test eax, eax
    DB 075h,037h ; 00003D33 jne 0x3d6c
    DB 083h,03Dh,038h,0A1h,000h,010h,001h ; 00003D35 cmp dword ptr [0x1000a138], 1
    DB 074h,024h ; 00003D3C je 0x3d62
    DB 068h,03Ch,072h,000h,010h ; 00003D3E push 0x1000723c
    DB 0FFh,015h,034h,070h,000h,010h ; 00003D43 call dword ptr [0x10007034]
    DB 085h,0C0h ; 00003D49 test eax, eax
    DB 074h,015h ; 00003D4B je 0x3d62
    DB 068h,054h,078h,000h,010h ; 00003D4D push 0x10007854
    DB 050h ; 00003D52 push eax
    DB 0FFh,015h,030h,070h,000h,010h ; 00003D53 call dword ptr [0x10007030]
    DB 0A3h,008h,0A4h,000h,010h ; 00003D59 mov dword ptr [0x1000a408], eax
    DB 085h,0C0h ; 00003D5E test eax, eax
    DB 075h,00Ah ; 00003D60 jne 0x3d6c
    DB 0B8h,010h,03Dh,000h,010h ; 00003D62 mov eax, 0x10003d10
    DB 0A3h,008h,0A4h,000h,010h ; 00003D67 mov dword ptr [0x1000a408], eax
    DB 083h,065h,0FCh,000h ; 00003D6C and dword ptr [ebp - 4], 0
    DB 0FFh,075h,00Ch ; 00003D70 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00003D73 push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 00003D76 call eax
    DB 089h,045h,0E0h ; 00003D78 mov dword ptr [ebp - 0x20], eax
    DB 0EBh,024h ; 00003D7B jmp 0x3da1
    DB 08Bh,045h,0ECh ; 00003D7D mov eax, dword ptr [ebp - 0x14]
    DB 08Bh,000h ; 00003D80 mov eax, dword ptr [eax]
    DB 08Bh,000h ; 00003D82 mov eax, dword ptr [eax]
    DB 089h,045h,0E4h ; 00003D84 mov dword ptr [ebp - 0x1c], eax
    DB 033h,0C0h ; 00003D87 xor eax, eax
    DB 040h ; 00003D89 inc eax
    DB 0C3h ; 00003D8A ret
    DB 08Bh,065h,0E8h ; 00003D8B mov esp, dword ptr [ebp - 0x18]
    DB 081h,07Dh,0E4h,017h,000h,000h,0C0h ; 00003D8E cmp dword ptr [ebp - 0x1c], 0xc0000017
    DB 075h,008h ; 00003D95 jne 0x3d9f
    DB 06Ah,008h ; 00003D97 push 8
    DB 0FFh,015h,044h,070h,000h,010h ; 00003D99 call dword ptr [0x10007044]
    DB 033h,0C0h ; 00003D9F xor eax, eax
    DB 083h,04Dh,0FCh,0FFh ; 00003DA1 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,0CDh,0E7h,0FFh,0FFh ; 00003DA5 call 0x2577
    DB 0C3h ; 00003DAA ret
    DB 06Ah,00Ch ; 00003DAB push 0xc
    DB 068h,090h,078h,000h,010h ; 00003DAD push 0x10007890
    DB 0E8h,085h,0E7h,0FFh,0FFh ; 00003DB2 call 0x253c
    DB 08Bh,075h,008h ; 00003DB7 mov esi, dword ptr [ebp + 8]
    DB 083h,03Dh,024h,0A8h,000h,010h,003h ; 00003DBA cmp dword ptr [0x1000a824], 3
    DB 075h,02Eh ; 00003DC1 jne 0x3df1
    DB 03Bh,035h,0D4h,0A5h,000h,010h ; 00003DC3 cmp esi, dword ptr [0x1000a5d4]
    DB 077h,026h ; 00003DC9 ja 0x3df1
    DB 06Ah,004h ; 00003DCB push 4
    DB 0E8h,0C2h,0EBh,0FFh,0FFh ; 00003DCD call 0x2994
    DB 059h ; 00003DD2 pop ecx
    DB 083h,065h,0FCh,000h ; 00003DD3 and dword ptr [ebp - 4], 0
    DB 056h ; 00003DD7 push esi
    DB 0E8h,0AFh,0FBh,0FFh,0FFh ; 00003DD8 call 0x398c
    DB 059h ; 00003DDD pop ecx
    DB 089h,045h,0E4h ; 00003DDE mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00003DE1 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,033h,000h,000h,000h ; 00003DE5 call 0x3e1d
    DB 08Bh,045h,0E4h ; 00003DEA mov eax, dword ptr [ebp - 0x1c]
    DB 085h,0C0h ; 00003DED test eax, eax
    DB 075h,023h ; 00003DEF jne 0x3e14
    DB 085h,0F6h ; 00003DF1 test esi, esi
    DB 075h,001h ; 00003DF3 jne 0x3df6
    DB 046h ; 00003DF5 inc esi
    DB 083h,03Dh,024h,0A8h,000h,010h,001h ; 00003DF6 cmp dword ptr [0x1000a824], 1
    DB 074h,006h ; 00003DFD je 0x3e05
    DB 083h,0C6h,00Fh ; 00003DFF add esi, 0xf
    DB 083h,0E6h,0F0h ; 00003E02 and esi, 0xfffffff0
    DB 056h ; 00003E05 push esi
    DB 06Ah,000h ; 00003E06 push 0
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00003E08 push dword ptr [0x1000a820]
    DB 0FFh,015h,05Ch,070h,000h,010h ; 00003E0E call dword ptr [0x1000705c]
    DB 0E8h,05Eh,0E7h,0FFh,0FFh ; 00003E14 call 0x2577
    DB 0C3h ; 00003E19 ret
    DB 08Bh,075h,008h ; 00003E1A mov esi, dword ptr [ebp + 8]
    DB 06Ah,004h ; 00003E1D push 4
    DB 0E8h,0BBh,0EAh,0FFh,0FFh ; 00003E1F call 0x28df
    DB 059h ; 00003E24 pop ecx
    DB 0C3h ; 00003E25 ret
    DB 083h,07Ch,024h,004h,0E0h ; 00003E26 cmp dword ptr [esp + 4], -0x20
    DB 077h,022h ; 00003E2B ja 0x3e4f
    DB 0FFh,074h,024h,004h ; 00003E2D push dword ptr [esp + 4]
    DB 0E8h,075h,0FFh,0FFh,0FFh ; 00003E31 call 0x3dab
    DB 085h,0C0h ; 00003E36 test eax, eax
    DB 059h ; 00003E38 pop ecx
    DB 075h,016h ; 00003E39 jne 0x3e51
    DB 039h,044h,024h,008h ; 00003E3B cmp dword ptr [esp + 8], eax
    DB 074h,010h ; 00003E3F je 0x3e51
    DB 0FFh,074h,024h,004h ; 00003E41 push dword ptr [esp + 4]
    DB 0E8h,03Eh,0FEh,0FFh,0FFh ; 00003E45 call 0x3c88
    DB 085h,0C0h ; 00003E4A test eax, eax
    DB 059h ; 00003E4C pop ecx
    DB 075h,0DEh ; 00003E4D jne 0x3e2d
    DB 033h,0C0h ; 00003E4F xor eax, eax
    DB 0C3h ; 00003E51 ret
    DB 0FFh,035h,004h,0A4h,000h,010h ; 00003E52 push dword ptr [0x1000a404]
    DB 0FFh,074h,024h,008h ; 00003E58 push dword ptr [esp + 8]
    DB 0E8h,0C5h,0FFh,0FFh,0FFh ; 00003E5C call 0x3e26
    DB 059h ; 00003E61 pop ecx
    DB 059h ; 00003E62 pop ecx
    DB 0C3h ; 00003E63 ret
    DB 0CCh ; 00003E64 int3
    DB 0CCh ; 00003E65 int3
    DB 0CCh ; 00003E66 int3
    DB 0CCh ; 00003E67 int3
    DB 0CCh ; 00003E68 int3
    DB 0CCh ; 00003E69 int3
    DB 0CCh ; 00003E6A int3
    DB 0CCh ; 00003E6B int3
    DB 0CCh ; 00003E6C int3
    DB 0CCh ; 00003E6D int3
    DB 0CCh ; 00003E6E int3
    DB 0CCh ; 00003E6F int3
    DB 057h ; 00003E70 push edi
    DB 08Bh,07Ch,024h,008h ; 00003E71 mov edi, dword ptr [esp + 8]
    DB 0EBh,06Eh ; 00003E75 jmp 0x3ee5
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00003E77 lea esp, [esp]
    DB 08Bh,0FFh ; 00003E7E mov edi, edi
    DB 08Bh,04Ch,024h,004h ; 00003E80 mov ecx, dword ptr [esp + 4]
    DB 057h ; 00003E84 push edi
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003E85 test ecx, 3
    DB 074h,013h ; 00003E8B je 0x3ea0
    DB 08Ah,001h ; 00003E8D mov al, byte ptr [ecx]
    DB 083h,0C1h,001h ; 00003E8F add ecx, 1
    DB 084h,0C0h ; 00003E92 test al, al
    DB 074h,03Dh ; 00003E94 je 0x3ed3
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003E96 test ecx, 3
    DB 075h,0EFh ; 00003E9C jne 0x3e8d
    DB 08Bh,0FFh ; 00003E9E mov edi, edi
    DB 08Bh,001h ; 00003EA0 mov eax, dword ptr [ecx]
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 00003EA2 mov edx, 0x7efefeff
    DB 003h,0D0h ; 00003EA7 add edx, eax
    DB 083h,0F0h,0FFh ; 00003EA9 xor eax, 0xffffffff
    DB 033h,0C2h ; 00003EAC xor eax, edx
    DB 083h,0C1h,004h ; 00003EAE add ecx, 4
    DB 0A9h,000h,001h,001h,081h ; 00003EB1 test eax, 0x81010100
    DB 074h,0E8h ; 00003EB6 je 0x3ea0
    DB 08Bh,041h,0FCh ; 00003EB8 mov eax, dword ptr [ecx - 4]
    DB 084h,0C0h ; 00003EBB test al, al
    DB 074h,023h ; 00003EBD je 0x3ee2
    DB 084h,0E4h ; 00003EBF test ah, ah
    DB 074h,01Ah ; 00003EC1 je 0x3edd
    DB 0A9h,000h,000h,0FFh,000h ; 00003EC3 test eax, 0xff0000
    DB 074h,00Eh ; 00003EC8 je 0x3ed8
    DB 0A9h,000h,000h,000h,0FFh ; 00003ECA test eax, 0xff000000
    DB 074h,002h ; 00003ECF je 0x3ed3
    DB 0EBh,0CDh ; 00003ED1 jmp 0x3ea0
    DB 08Dh,079h,0FFh ; 00003ED3 lea edi, [ecx - 1]
    DB 0EBh,00Dh ; 00003ED6 jmp 0x3ee5
    DB 08Dh,079h,0FEh ; 00003ED8 lea edi, [ecx - 2]
    DB 0EBh,008h ; 00003EDB jmp 0x3ee5
    DB 08Dh,079h,0FDh ; 00003EDD lea edi, [ecx - 3]
    DB 0EBh,003h ; 00003EE0 jmp 0x3ee5
    DB 08Dh,079h,0FCh ; 00003EE2 lea edi, [ecx - 4]
    DB 08Bh,04Ch,024h,00Ch ; 00003EE5 mov ecx, dword ptr [esp + 0xc]
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003EE9 test ecx, 3
    DB 074h,01Dh ; 00003EEF je 0x3f0e
    DB 08Ah,011h ; 00003EF1 mov dl, byte ptr [ecx]
    DB 083h,0C1h,001h ; 00003EF3 add ecx, 1
    DB 084h,0D2h ; 00003EF6 test dl, dl
    DB 074h,066h ; 00003EF8 je 0x3f60
    DB 088h,017h ; 00003EFA mov byte ptr [edi], dl
    DB 083h,0C7h,001h ; 00003EFC add edi, 1
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003EFF test ecx, 3
    DB 075h,0EAh ; 00003F05 jne 0x3ef1
    DB 0EBh,005h ; 00003F07 jmp 0x3f0e
    DB 089h,017h ; 00003F09 mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 00003F0B add edi, 4
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 00003F0E mov edx, 0x7efefeff
    DB 08Bh,001h ; 00003F13 mov eax, dword ptr [ecx]
    DB 003h,0D0h ; 00003F15 add edx, eax
    DB 083h,0F0h,0FFh ; 00003F17 xor eax, 0xffffffff
    DB 033h,0C2h ; 00003F1A xor eax, edx
    DB 08Bh,011h ; 00003F1C mov edx, dword ptr [ecx]
    DB 083h,0C1h,004h ; 00003F1E add ecx, 4
    DB 0A9h,000h,001h,001h,081h ; 00003F21 test eax, 0x81010100
    DB 074h,0E1h ; 00003F26 je 0x3f09
    DB 084h,0D2h ; 00003F28 test dl, dl
    DB 074h,034h ; 00003F2A je 0x3f60
    DB 084h,0F6h ; 00003F2C test dh, dh
    DB 074h,027h ; 00003F2E je 0x3f57
    DB 0F7h,0C2h,000h,000h,0FFh,000h ; 00003F30 test edx, 0xff0000
    DB 074h,012h ; 00003F36 je 0x3f4a
    DB 0F7h,0C2h,000h,000h,000h,0FFh ; 00003F38 test edx, 0xff000000
    DB 074h,002h ; 00003F3E je 0x3f42
    DB 0EBh,0C7h ; 00003F40 jmp 0x3f09
    DB 089h,017h ; 00003F42 mov dword ptr [edi], edx
    DB 08Bh,044h,024h,008h ; 00003F44 mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003F48 pop edi
    DB 0C3h ; 00003F49 ret
    DB 066h,089h,017h ; 00003F4A mov word ptr [edi], dx
    DB 08Bh,044h,024h,008h ; 00003F4D mov eax, dword ptr [esp + 8]
    DB 0C6h,047h,002h,000h ; 00003F51 mov byte ptr [edi + 2], 0
    DB 05Fh ; 00003F55 pop edi
    DB 0C3h ; 00003F56 ret
    DB 066h,089h,017h ; 00003F57 mov word ptr [edi], dx
    DB 08Bh,044h,024h,008h ; 00003F5A mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003F5E pop edi
    DB 0C3h ; 00003F5F ret
    DB 088h,017h ; 00003F60 mov byte ptr [edi], dl
    DB 08Bh,044h,024h,008h ; 00003F62 mov eax, dword ptr [esp + 8]
    DB 05Fh ; 00003F66 pop edi
    DB 0C3h ; 00003F67 ret
    DB 0CCh ; 00003F68 int3
    DB 0CCh ; 00003F69 int3
    DB 0CCh ; 00003F6A int3
    DB 0CCh ; 00003F6B int3
    DB 0CCh ; 00003F6C int3
    DB 0CCh ; 00003F6D int3
    DB 0CCh ; 00003F6E int3
    DB 0CCh ; 00003F6F int3
    DB 08Bh,04Ch,024h,004h ; 00003F70 mov ecx, dword ptr [esp + 4]
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003F74 test ecx, 3
    DB 074h,024h ; 00003F7A je 0x3fa0
    DB 08Ah,001h ; 00003F7C mov al, byte ptr [ecx]
    DB 083h,0C1h,001h ; 00003F7E add ecx, 1
    DB 084h,0C0h ; 00003F81 test al, al
    DB 074h,04Eh ; 00003F83 je 0x3fd3
    DB 0F7h,0C1h,003h,000h,000h,000h ; 00003F85 test ecx, 3
    DB 075h,0EFh ; 00003F8B jne 0x3f7c
    DB 005h,000h,000h,000h,000h ; 00003F8D add eax, 0
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00003F92 lea esp, [esp]
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00003F99 lea esp, [esp]
    DB 08Bh,001h ; 00003FA0 mov eax, dword ptr [ecx]
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 00003FA2 mov edx, 0x7efefeff
    DB 003h,0D0h ; 00003FA7 add edx, eax
    DB 083h,0F0h,0FFh ; 00003FA9 xor eax, 0xffffffff
    DB 033h,0C2h ; 00003FAC xor eax, edx
    DB 083h,0C1h,004h ; 00003FAE add ecx, 4
    DB 0A9h,000h,001h,001h,081h ; 00003FB1 test eax, 0x81010100
    DB 074h,0E8h ; 00003FB6 je 0x3fa0
    DB 08Bh,041h,0FCh ; 00003FB8 mov eax, dword ptr [ecx - 4]
    DB 084h,0C0h ; 00003FBB test al, al
    DB 074h,032h ; 00003FBD je 0x3ff1
    DB 084h,0E4h ; 00003FBF test ah, ah
    DB 074h,024h ; 00003FC1 je 0x3fe7
    DB 0A9h,000h,000h,0FFh,000h ; 00003FC3 test eax, 0xff0000
    DB 074h,013h ; 00003FC8 je 0x3fdd
    DB 0A9h,000h,000h,000h,0FFh ; 00003FCA test eax, 0xff000000
    DB 074h,002h ; 00003FCF je 0x3fd3
    DB 0EBh,0CDh ; 00003FD1 jmp 0x3fa0
    DB 08Dh,041h,0FFh ; 00003FD3 lea eax, [ecx - 1]
    DB 08Bh,04Ch,024h,004h ; 00003FD6 mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003FDA sub eax, ecx
    DB 0C3h ; 00003FDC ret
    DB 08Dh,041h,0FEh ; 00003FDD lea eax, [ecx - 2]
    DB 08Bh,04Ch,024h,004h ; 00003FE0 mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003FE4 sub eax, ecx
    DB 0C3h ; 00003FE6 ret
    DB 08Dh,041h,0FDh ; 00003FE7 lea eax, [ecx - 3]
    DB 08Bh,04Ch,024h,004h ; 00003FEA mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003FEE sub eax, ecx
    DB 0C3h ; 00003FF0 ret
    DB 08Dh,041h,0FCh ; 00003FF1 lea eax, [ecx - 4]
    DB 08Bh,04Ch,024h,004h ; 00003FF4 mov ecx, dword ptr [esp + 4]
    DB 02Bh,0C1h ; 00003FF8 sub eax, ecx
    DB 0C3h ; 00003FFA ret
    DB 0CCh ; 00003FFB int3
    DB 0CCh ; 00003FFC int3
    DB 0CCh ; 00003FFD int3
    DB 0CCh ; 00003FFE int3
    DB 0CCh ; 00003FFF int3
    DB 055h ; 00004000 push ebp
    DB 08Bh,0ECh ; 00004001 mov ebp, esp
    DB 057h ; 00004003 push edi
    DB 056h ; 00004004 push esi
    DB 08Bh,075h,00Ch ; 00004005 mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,04Dh,010h ; 00004008 mov ecx, dword ptr [ebp + 0x10]
    DB 08Bh,07Dh,008h ; 0000400B mov edi, dword ptr [ebp + 8]
    DB 08Bh,0C1h ; 0000400E mov eax, ecx
    DB 08Bh,0D1h ; 00004010 mov edx, ecx
    DB 003h,0C6h ; 00004012 add eax, esi
    DB 03Bh,0FEh ; 00004014 cmp edi, esi
    DB 076h,008h ; 00004016 jbe 0x4020
    DB 03Bh,0F8h ; 00004018 cmp edi, eax
    DB 00Fh,082h,07Ch,001h,000h,000h ; 0000401A jb 0x419c
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00004020 test edi, 3
    DB 075h,014h ; 00004026 jne 0x403c
    DB 0C1h,0E9h,002h ; 00004028 shr ecx, 2
    DB 083h,0E2h,003h ; 0000402B and edx, 3
    DB 083h,0F9h,008h ; 0000402E cmp ecx, 8
    DB 072h,029h ; 00004031 jb 0x405c
    DB 0F3h,0A5h ; 00004033 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,04Ch,041h,000h,010h ; 00004035 jmp dword ptr [edx*4 + 0x1000414c]
    DB 08Bh,0C7h ; 0000403C mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 0000403E mov edx, 3
    DB 083h,0E9h,004h ; 00004043 sub ecx, 4
    DB 072h,00Ch ; 00004046 jb 0x4054
    DB 083h,0E0h,003h ; 00004048 and eax, 3
    DB 003h,0C8h ; 0000404B add ecx, eax
    DB 0FFh,024h,085h,060h,040h,000h,010h ; 0000404D jmp dword ptr [eax*4 + 0x10004060]
    DB 0FFh,024h,08Dh,05Ch,041h,000h,010h ; 00004054 jmp dword ptr [ecx*4 + 0x1000415c]
    DB 090h ; 0000405B nop
    DB 0FFh,024h,08Dh,0E0h,040h,000h,010h ; 0000405C jmp dword ptr [ecx*4 + 0x100040e0]
    DB 090h ; 00004063 nop
    DB 070h,040h ; 00004064 jo 0x40a6
    DB 000h,010h ; 00004066 add byte ptr [eax], dl
    DB 09Ch ; 00004068 pushfd
    DB 040h ; 00004069 inc eax
    DB 000h,010h ; 0000406A add byte ptr [eax], dl
    DB 0C0h,040h,000h,010h ; 0000406C rol byte ptr [eax], 0x10
    DB 023h,0D1h ; 00004070 and edx, ecx
    DB 08Ah,006h ; 00004072 mov al, byte ptr [esi]
    DB 088h,007h ; 00004074 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00004076 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00004079 mov byte ptr [edi + 1], al
    DB 08Ah,046h,002h ; 0000407C mov al, byte ptr [esi + 2]
    DB 0C1h,0E9h,002h ; 0000407F shr ecx, 2
    DB 088h,047h,002h ; 00004082 mov byte ptr [edi + 2], al
    DB 083h,0C6h,003h ; 00004085 add esi, 3
    DB 083h,0C7h,003h ; 00004088 add edi, 3
    DB 083h,0F9h,008h ; 0000408B cmp ecx, 8
    DB 072h,0CCh ; 0000408E jb 0x405c
    DB 0F3h,0A5h ; 00004090 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,04Ch,041h,000h,010h ; 00004092 jmp dword ptr [edx*4 + 0x1000414c]
    DB 08Dh,049h,000h ; 00004099 lea ecx, [ecx]
    DB 023h,0D1h ; 0000409C and edx, ecx
    DB 08Ah,006h ; 0000409E mov al, byte ptr [esi]
    DB 088h,007h ; 000040A0 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 000040A2 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 000040A5 shr ecx, 2
    DB 088h,047h,001h ; 000040A8 mov byte ptr [edi + 1], al
    DB 083h,0C6h,002h ; 000040AB add esi, 2
    DB 083h,0C7h,002h ; 000040AE add edi, 2
    DB 083h,0F9h,008h ; 000040B1 cmp ecx, 8
    DB 072h,0A6h ; 000040B4 jb 0x405c
    DB 0F3h,0A5h ; 000040B6 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,04Ch,041h,000h,010h ; 000040B8 jmp dword ptr [edx*4 + 0x1000414c]
    DB 090h ; 000040BF nop
    DB 023h,0D1h ; 000040C0 and edx, ecx
    DB 08Ah,006h ; 000040C2 mov al, byte ptr [esi]
    DB 088h,007h ; 000040C4 mov byte ptr [edi], al
    DB 083h,0C6h,001h ; 000040C6 add esi, 1
    DB 0C1h,0E9h,002h ; 000040C9 shr ecx, 2
    DB 083h,0C7h,001h ; 000040CC add edi, 1
    DB 083h,0F9h,008h ; 000040CF cmp ecx, 8
    DB 072h,088h ; 000040D2 jb 0x405c
    DB 0F3h,0A5h ; 000040D4 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,04Ch,041h,000h,010h ; 000040D6 jmp dword ptr [edx*4 + 0x1000414c]
    DB 08Dh,049h,000h ; 000040DD lea ecx, [ecx]
    DB 043h ; 000040E0 inc ebx
    DB 041h ; 000040E1 inc ecx
    DB 000h,010h ; 000040E2 add byte ptr [eax], dl
    DB 030h,041h,000h ; 000040E4 xor byte ptr [ecx], al
    DB 010h,028h ; 000040E7 adc byte ptr [eax], ch
    DB 041h ; 000040E9 inc ecx
    DB 000h,010h ; 000040EA add byte ptr [eax], dl
    DB 020h,041h,000h ; 000040EC and byte ptr [ecx], al
    DB 010h,018h ; 000040EF adc byte ptr [eax], bl
    DB 041h ; 000040F1 inc ecx
    DB 000h,010h ; 000040F2 add byte ptr [eax], dl
    DB 010h,041h,000h ; 000040F4 adc byte ptr [ecx], al
    DB 010h,008h ; 000040F7 adc byte ptr [eax], cl
    DB 041h ; 000040F9 inc ecx
    DB 000h,010h ; 000040FA add byte ptr [eax], dl
    DB 000h,041h,000h ; 000040FC add byte ptr [ecx], al
    DB 010h,08Bh,044h,08Eh,0E4h,089h ; 000040FF adc byte ptr [ebx - 0x761b71bc], cl
    DB 044h ; 00004105 inc esp
    DB 08Fh ; 00004106 .byte 0x8f
    DB 0E4h,08Bh ; 00004107 in al, 0x8b
    DB 044h ; 00004109 inc esp
    DB 08Eh,0E8h ; 0000410A mov gs, eax
    DB 089h,044h,08Fh,0E8h ; 0000410C mov dword ptr [edi + ecx*4 - 0x18], eax
    DB 08Bh,044h,08Eh,0ECh ; 00004110 mov eax, dword ptr [esi + ecx*4 - 0x14]
    DB 089h,044h,08Fh,0ECh ; 00004114 mov dword ptr [edi + ecx*4 - 0x14], eax
    DB 08Bh,044h,08Eh,0F0h ; 00004118 mov eax, dword ptr [esi + ecx*4 - 0x10]
    DB 089h,044h,08Fh,0F0h ; 0000411C mov dword ptr [edi + ecx*4 - 0x10], eax
    DB 08Bh,044h,08Eh,0F4h ; 00004120 mov eax, dword ptr [esi + ecx*4 - 0xc]
    DB 089h,044h,08Fh,0F4h ; 00004124 mov dword ptr [edi + ecx*4 - 0xc], eax
    DB 08Bh,044h,08Eh,0F8h ; 00004128 mov eax, dword ptr [esi + ecx*4 - 8]
    DB 089h,044h,08Fh,0F8h ; 0000412C mov dword ptr [edi + ecx*4 - 8], eax
    DB 08Bh,044h,08Eh,0FCh ; 00004130 mov eax, dword ptr [esi + ecx*4 - 4]
    DB 089h,044h,08Fh,0FCh ; 00004134 mov dword ptr [edi + ecx*4 - 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 00004138 lea eax, [ecx*4]
    DB 003h,0F0h ; 0000413F add esi, eax
    DB 003h,0F8h ; 00004141 add edi, eax
    DB 0FFh,024h,095h,04Ch,041h,000h,010h ; 00004143 jmp dword ptr [edx*4 + 0x1000414c]
    DB 08Bh,0FFh ; 0000414A mov edi, edi
    DB 05Ch ; 0000414C pop esp
    DB 041h ; 0000414D inc ecx
    DB 000h,010h ; 0000414E add byte ptr [eax], dl
    DB 064h,041h ; 00004150 inc ecx
    DB 000h,010h ; 00004152 add byte ptr [eax], dl
    DB 070h,041h ; 00004154 jo 0x4197
    DB 000h,010h ; 00004156 add byte ptr [eax], dl
    DB 084h,041h,000h ; 00004158 test byte ptr [ecx], al
    DB 010h,08Bh,045h,008h,05Eh,05Fh ; 0000415B adc byte ptr [ebx + 0x5f5e0845], cl
    DB 0C9h ; 00004161 leave
    DB 0C3h ; 00004162 ret
    DB 090h ; 00004163 nop
    DB 08Ah,006h ; 00004164 mov al, byte ptr [esi]
    DB 088h,007h ; 00004166 mov byte ptr [edi], al
    DB 08Bh,045h,008h ; 00004168 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000416B pop esi
    DB 05Fh ; 0000416C pop edi
    DB 0C9h ; 0000416D leave
    DB 0C3h ; 0000416E ret
    DB 090h ; 0000416F nop
    DB 08Ah,006h ; 00004170 mov al, byte ptr [esi]
    DB 088h,007h ; 00004172 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00004174 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00004177 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 0000417A mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000417D pop esi
    DB 05Fh ; 0000417E pop edi
    DB 0C9h ; 0000417F leave
    DB 0C3h ; 00004180 ret
    DB 08Dh,049h,000h ; 00004181 lea ecx, [ecx]
    DB 08Ah,006h ; 00004184 mov al, byte ptr [esi]
    DB 088h,007h ; 00004186 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 00004188 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 0000418B mov byte ptr [edi + 1], al
    DB 08Ah,046h,002h ; 0000418E mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00004191 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 00004194 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00004197 pop esi
    DB 05Fh ; 00004198 pop edi
    DB 0C9h ; 00004199 leave
    DB 0C3h ; 0000419A ret
    DB 090h ; 0000419B nop
    DB 08Dh,074h,031h,0FCh ; 0000419C lea esi, [ecx + esi - 4]
    DB 08Dh,07Ch,039h,0FCh ; 000041A0 lea edi, [ecx + edi - 4]
    DB 0F7h,0C7h,003h,000h,000h,000h ; 000041A4 test edi, 3
    DB 075h,024h ; 000041AA jne 0x41d0
    DB 0C1h,0E9h,002h ; 000041AC shr ecx, 2
    DB 083h,0E2h,003h ; 000041AF and edx, 3
    DB 083h,0F9h,008h ; 000041B2 cmp ecx, 8
    DB 072h,00Dh ; 000041B5 jb 0x41c4
    DB 0FDh ; 000041B7 std
    DB 0F3h,0A5h ; 000041B8 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 000041BA cld
    DB 0FFh,024h,095h,0E8h,042h,000h,010h ; 000041BB jmp dword ptr [edx*4 + 0x100042e8]
    DB 08Bh,0FFh ; 000041C2 mov edi, edi
    DB 0F7h,0D9h ; 000041C4 neg ecx
    DB 0FFh,024h,08Dh,098h,042h,000h,010h ; 000041C6 jmp dword ptr [ecx*4 + 0x10004298]
    DB 08Dh,049h,000h ; 000041CD lea ecx, [ecx]
    DB 08Bh,0C7h ; 000041D0 mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 000041D2 mov edx, 3
    DB 083h,0F9h,004h ; 000041D7 cmp ecx, 4
    DB 072h,00Ch ; 000041DA jb 0x41e8
    DB 083h,0E0h,003h ; 000041DC and eax, 3
    DB 02Bh,0C8h ; 000041DF sub ecx, eax
    DB 0FFh,024h,085h,0ECh,041h,000h,010h ; 000041E1 jmp dword ptr [eax*4 + 0x100041ec]
    DB 0FFh,024h,08Dh,0E8h,042h,000h,010h ; 000041E8 jmp dword ptr [ecx*4 + 0x100042e8]
    DB 090h ; 000041EF nop
    DB 0FCh ; 000041F0 cld
    DB 041h ; 000041F1 inc ecx
    DB 000h,010h ; 000041F2 add byte ptr [eax], dl
    DB 020h,042h,000h ; 000041F4 and byte ptr [edx], al
    DB 010h,048h,042h ; 000041F7 adc byte ptr [eax + 0x42], cl
    DB 000h,010h ; 000041FA add byte ptr [eax], dl
    DB 08Ah,046h,003h ; 000041FC mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 000041FF and edx, ecx
    DB 088h,047h,003h ; 00004201 mov byte ptr [edi + 3], al
    DB 083h,0EEh,001h ; 00004204 sub esi, 1
    DB 0C1h,0E9h,002h ; 00004207 shr ecx, 2
    DB 083h,0EFh,001h ; 0000420A sub edi, 1
    DB 083h,0F9h,008h ; 0000420D cmp ecx, 8
    DB 072h,0B2h ; 00004210 jb 0x41c4
    DB 0FDh ; 00004212 std
    DB 0F3h,0A5h ; 00004213 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 00004215 cld
    DB 0FFh,024h,095h,0E8h,042h,000h,010h ; 00004216 jmp dword ptr [edx*4 + 0x100042e8]
    DB 08Dh,049h,000h ; 0000421D lea ecx, [ecx]
    DB 08Ah,046h,003h ; 00004220 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 00004223 and edx, ecx
    DB 088h,047h,003h ; 00004225 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00004228 mov al, byte ptr [esi + 2]
    DB 0C1h,0E9h,002h ; 0000422B shr ecx, 2
    DB 088h,047h,002h ; 0000422E mov byte ptr [edi + 2], al
    DB 083h,0EEh,002h ; 00004231 sub esi, 2
    DB 083h,0EFh,002h ; 00004234 sub edi, 2
    DB 083h,0F9h,008h ; 00004237 cmp ecx, 8
    DB 072h,088h ; 0000423A jb 0x41c4
    DB 0FDh ; 0000423C std
    DB 0F3h,0A5h ; 0000423D rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 0000423F cld
    DB 0FFh,024h,095h,0E8h,042h,000h,010h ; 00004240 jmp dword ptr [edx*4 + 0x100042e8]
    DB 090h ; 00004247 nop
    DB 08Ah,046h,003h ; 00004248 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 0000424B and edx, ecx
    DB 088h,047h,003h ; 0000424D mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00004250 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00004253 mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 00004256 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 00004259 shr ecx, 2
    DB 088h,047h,001h ; 0000425C mov byte ptr [edi + 1], al
    DB 083h,0EEh,003h ; 0000425F sub esi, 3
    DB 083h,0EFh,003h ; 00004262 sub edi, 3
    DB 083h,0F9h,008h ; 00004265 cmp ecx, 8
    DB 00Fh,082h,056h,0FFh,0FFh,0FFh ; 00004268 jb 0x41c4
    DB 0FDh ; 0000426E std
    DB 0F3h,0A5h ; 0000426F rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 00004271 cld
    DB 0FFh,024h,095h,0E8h,042h,000h,010h ; 00004272 jmp dword ptr [edx*4 + 0x100042e8]
    DB 08Dh,049h,000h ; 00004279 lea ecx, [ecx]
    DB 09Ch ; 0000427C pushfd
    DB 042h ; 0000427D inc edx
    DB 000h,010h ; 0000427E add byte ptr [eax], dl
    DB 0A4h ; 00004280 movsb byte ptr es:[edi], byte ptr [esi]
    DB 042h ; 00004281 inc edx
    DB 000h,010h ; 00004282 add byte ptr [eax], dl
    DB 0ACh ; 00004284 lodsb al, byte ptr [esi]
    DB 042h ; 00004285 inc edx
    DB 000h,010h ; 00004286 add byte ptr [eax], dl
    DB 0B4h,042h ; 00004288 mov ah, 0x42
    DB 000h,010h ; 0000428A add byte ptr [eax], dl
    DB 0BCh,042h,000h,010h,0C4h ; 0000428C mov esp, 0xc4100042
    DB 042h ; 00004291 inc edx
    DB 000h,010h ; 00004292 add byte ptr [eax], dl
    DB 0CCh ; 00004294 int3
    DB 042h ; 00004295 inc edx
    DB 000h,010h ; 00004296 add byte ptr [eax], dl
    DB 0DFh,042h,000h ; 00004298 fild word ptr [edx]
    DB 010h,08Bh,044h,08Eh,01Ch,089h ; 0000429B adc byte ptr [ebx - 0x76e371bc], cl
    DB 044h ; 000042A1 inc esp
    DB 08Fh ; 000042A2 .byte 0x8f
    DB 01Ch,08Bh ; 000042A3 sbb al, 0x8b
    DB 044h ; 000042A5 inc esp
    DB 08Eh,018h ; 000042A6 mov ds, word ptr [eax]
    DB 089h,044h,08Fh,018h ; 000042A8 mov dword ptr [edi + ecx*4 + 0x18], eax
    DB 08Bh,044h,08Eh,014h ; 000042AC mov eax, dword ptr [esi + ecx*4 + 0x14]
    DB 089h,044h,08Fh,014h ; 000042B0 mov dword ptr [edi + ecx*4 + 0x14], eax
    DB 08Bh,044h,08Eh,010h ; 000042B4 mov eax, dword ptr [esi + ecx*4 + 0x10]
    DB 089h,044h,08Fh,010h ; 000042B8 mov dword ptr [edi + ecx*4 + 0x10], eax
    DB 08Bh,044h,08Eh,00Ch ; 000042BC mov eax, dword ptr [esi + ecx*4 + 0xc]
    DB 089h,044h,08Fh,00Ch ; 000042C0 mov dword ptr [edi + ecx*4 + 0xc], eax
    DB 08Bh,044h,08Eh,008h ; 000042C4 mov eax, dword ptr [esi + ecx*4 + 8]
    DB 089h,044h,08Fh,008h ; 000042C8 mov dword ptr [edi + ecx*4 + 8], eax
    DB 08Bh,044h,08Eh,004h ; 000042CC mov eax, dword ptr [esi + ecx*4 + 4]
    DB 089h,044h,08Fh,004h ; 000042D0 mov dword ptr [edi + ecx*4 + 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 000042D4 lea eax, [ecx*4]
    DB 003h,0F0h ; 000042DB add esi, eax
    DB 003h,0F8h ; 000042DD add edi, eax
    DB 0FFh,024h,095h,0E8h,042h,000h,010h ; 000042DF jmp dword ptr [edx*4 + 0x100042e8]
    DB 08Bh,0FFh ; 000042E6 mov edi, edi
    DB 0F8h ; 000042E8 clc
    DB 042h ; 000042E9 inc edx
    DB 000h,010h ; 000042EA add byte ptr [eax], dl
    DB 000h,043h,000h ; 000042EC add byte ptr [ebx], al
    DB 010h,010h ; 000042EF adc byte ptr [eax], dl
    DB 043h ; 000042F1 inc ebx
    DB 000h,010h ; 000042F2 add byte ptr [eax], dl
    DB 024h,043h ; 000042F4 and al, 0x43
    DB 000h,010h ; 000042F6 add byte ptr [eax], dl
    DB 08Bh,045h,008h ; 000042F8 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000042FB pop esi
    DB 05Fh ; 000042FC pop edi
    DB 0C9h ; 000042FD leave
    DB 0C3h ; 000042FE ret
    DB 090h ; 000042FF nop
    DB 08Ah,046h,003h ; 00004300 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00004303 mov byte ptr [edi + 3], al
    DB 08Bh,045h,008h ; 00004306 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00004309 pop esi
    DB 05Fh ; 0000430A pop edi
    DB 0C9h ; 0000430B leave
    DB 0C3h ; 0000430C ret
    DB 08Dh,049h,000h ; 0000430D lea ecx, [ecx]
    DB 08Ah,046h,003h ; 00004310 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00004313 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00004316 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00004319 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 0000431C mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000431F pop esi
    DB 05Fh ; 00004320 pop edi
    DB 0C9h ; 00004321 leave
    DB 0C3h ; 00004322 ret
    DB 090h ; 00004323 nop
    DB 08Ah,046h,003h ; 00004324 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00004327 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 0000432A mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 0000432D mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 00004330 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00004333 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 00004336 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00004339 pop esi
    DB 05Fh ; 0000433A pop edi
    DB 0C9h ; 0000433B leave
    DB 0C3h ; 0000433C ret
    DB 0CCh ; 0000433D int3
    DB 0CCh ; 0000433E int3
    DB 0CCh ; 0000433F int3
    DB 055h ; 00004340 push ebp
    DB 08Bh,0ECh ; 00004341 mov ebp, esp
    DB 053h ; 00004343 push ebx
    DB 056h ; 00004344 push esi
    DB 057h ; 00004345 push edi
    DB 055h ; 00004346 push ebp
    DB 06Ah,000h ; 00004347 push 0
    DB 06Ah,000h ; 00004349 push 0
    DB 068h,058h,043h,000h,010h ; 0000434B push 0x10004358
    DB 0FFh,075h,008h ; 00004350 push dword ptr [ebp + 8]
    DB 0E8h,046h,01Dh,000h,000h ; 00004353 call 0x609e
    DB 05Dh ; 00004358 pop ebp
    DB 05Fh ; 00004359 pop edi
    DB 05Eh ; 0000435A pop esi
    DB 05Bh ; 0000435B pop ebx
    DB 08Bh,0E5h ; 0000435C mov esp, ebp
    DB 05Dh ; 0000435E pop ebp
    DB 0C3h ; 0000435F ret
    DB 08Bh,04Ch,024h,004h ; 00004360 mov ecx, dword ptr [esp + 4]
    DB 0F7h,041h,004h,006h,000h,000h,000h ; 00004364 test dword ptr [ecx + 4], 6
    DB 0B8h,001h,000h,000h,000h ; 0000436B mov eax, 1
    DB 074h,00Fh ; 00004370 je 0x4381
    DB 08Bh,044h,024h,008h ; 00004372 mov eax, dword ptr [esp + 8]
    DB 08Bh,054h,024h,010h ; 00004376 mov edx, dword ptr [esp + 0x10]
    DB 089h,002h ; 0000437A mov dword ptr [edx], eax
    DB 0B8h,003h,000h,000h,000h ; 0000437C mov eax, 3
    DB 0C3h ; 00004381 ret
    DB 053h ; 00004382 push ebx
    DB 056h ; 00004383 push esi
    DB 057h ; 00004384 push edi
    DB 08Bh,044h,024h,010h ; 00004385 mov eax, dword ptr [esp + 0x10]
    DB 050h ; 00004389 push eax
    DB 06Ah,0FEh ; 0000438A push -2
    DB 068h,060h,043h,000h,010h ; 0000438C push 0x10004360
    DB 064h,0FFh,035h,000h,000h,000h,000h ; 00004391 push dword ptr fs:[0]
    DB 064h,089h,025h,000h,000h,000h,000h ; 00004398 mov dword ptr fs:[0], esp
    DB 08Bh,044h,024h,020h ; 0000439F mov eax, dword ptr [esp + 0x20]
    DB 08Bh,058h,008h ; 000043A3 mov ebx, dword ptr [eax + 8]
    DB 08Bh,070h,00Ch ; 000043A6 mov esi, dword ptr [eax + 0xc]
    DB 083h,0FEh,0FFh ; 000043A9 cmp esi, -1
    DB 074h,02Eh ; 000043AC je 0x43dc
    DB 03Bh,074h,024h,024h ; 000043AE cmp esi, dword ptr [esp + 0x24]
    DB 074h,028h ; 000043B2 je 0x43dc
    DB 08Dh,034h,076h ; 000043B4 lea esi, [esi + esi*2]
    DB 08Bh,00Ch,0B3h ; 000043B7 mov ecx, dword ptr [ebx + esi*4]
    DB 089h,04Ch,024h,008h ; 000043BA mov dword ptr [esp + 8], ecx
    DB 089h,048h,00Ch ; 000043BE mov dword ptr [eax + 0xc], ecx
    DB 083h,07Ch,0B3h,004h,000h ; 000043C1 cmp dword ptr [ebx + esi*4 + 4], 0
    DB 075h,012h ; 000043C6 jne 0x43da
    DB 068h,001h,001h,000h,000h ; 000043C8 push 0x101
    DB 08Bh,044h,0B3h,008h ; 000043CD mov eax, dword ptr [ebx + esi*4 + 8]
    DB 0E8h,040h,000h,000h,000h ; 000043D1 call 0x4416
    DB 0FFh,054h,0B3h,008h ; 000043D6 call dword ptr [ebx + esi*4 + 8]
    DB 0EBh,0C3h ; 000043DA jmp 0x439f
    DB 064h,08Fh,005h,000h,000h,000h,000h ; 000043DC pop dword ptr fs:[0]
    DB 083h,0C4h,00Ch ; 000043E3 add esp, 0xc
    DB 05Fh ; 000043E6 pop edi
    DB 05Eh ; 000043E7 pop esi
    DB 05Bh ; 000043E8 pop ebx
    DB 0C3h ; 000043E9 ret
    DB 033h,0C0h ; 000043EA xor eax, eax
    DB 064h,08Bh,00Dh,000h,000h,000h,000h ; 000043EC mov ecx, dword ptr fs:[0]
    DB 081h,079h,004h,060h,043h,000h,010h ; 000043F3 cmp dword ptr [ecx + 4], 0x10004360
    DB 075h,010h ; 000043FA jne 0x440c
    DB 08Bh,051h,00Ch ; 000043FC mov edx, dword ptr [ecx + 0xc]
    DB 08Bh,052h,00Ch ; 000043FF mov edx, dword ptr [edx + 0xc]
    DB 039h,051h,008h ; 00004402 cmp dword ptr [ecx + 8], edx
    DB 075h,005h ; 00004405 jne 0x440c
    DB 0B8h,001h,000h,000h,000h ; 00004407 mov eax, 1
    DB 0C3h ; 0000440C ret
    DB 053h ; 0000440D push ebx
    DB 051h ; 0000440E push ecx
    DB 0BBh,070h,095h,000h,010h ; 0000440F mov ebx, 0x10009570
    DB 0EBh,00Ah ; 00004414 jmp 0x4420
    DB 053h ; 00004416 push ebx
    DB 051h ; 00004417 push ecx
    DB 0BBh,070h,095h,000h,010h ; 00004418 mov ebx, 0x10009570
    DB 08Bh,04Dh,008h ; 0000441D mov ecx, dword ptr [ebp + 8]
    DB 089h,04Bh,008h ; 00004420 mov dword ptr [ebx + 8], ecx
    DB 089h,043h,004h ; 00004423 mov dword ptr [ebx + 4], eax
    DB 089h,06Bh,00Ch ; 00004426 mov dword ptr [ebx + 0xc], ebp
    DB 059h ; 00004429 pop ecx
    DB 05Bh ; 0000442A pop ebx
    DB 0C2h,004h,000h ; 0000442B ret 4
    DB 055h ; 0000442E push ebp
    DB 08Bh,0ECh ; 0000442F mov ebp, esp
    DB 083h,0ECh,020h ; 00004431 sub esp, 0x20
    DB 053h ; 00004434 push ebx
    DB 056h ; 00004435 push esi
    DB 08Bh,075h,008h ; 00004436 mov esi, dword ptr [ebp + 8]
    DB 08Bh,05Eh,008h ; 00004439 mov ebx, dword ptr [esi + 8]
    DB 0F6h,0C3h,003h ; 0000443C test bl, 3
    DB 075h,01Bh ; 0000443F jne 0x445c
    DB 064h,0A1h,018h,000h,000h,000h ; 00004441 mov eax, dword ptr fs:[0x18]
    DB 089h,045h,008h ; 00004447 mov dword ptr [ebp + 8], eax
    DB 08Bh,045h,008h ; 0000444A mov eax, dword ptr [ebp + 8]
    DB 08Bh,048h,008h ; 0000444D mov ecx, dword ptr [eax + 8]
    DB 03Bh,0D9h ; 00004450 cmp ebx, ecx
    DB 089h,04Dh,0FCh ; 00004452 mov dword ptr [ebp - 4], ecx
    DB 072h,00Ch ; 00004455 jb 0x4463
    DB 03Bh,058h,004h ; 00004457 cmp ebx, dword ptr [eax + 4]
    DB 073h,007h ; 0000445A jae 0x4463
    DB 033h,0C0h ; 0000445C xor eax, eax
    DB 0E9h,0F0h,001h,000h,000h ; 0000445E jmp 0x4653
    DB 057h ; 00004463 push edi
    DB 08Bh,07Eh,00Ch ; 00004464 mov edi, dword ptr [esi + 0xc]
    DB 083h,0FFh,0FFh ; 00004467 cmp edi, -1
    DB 075h,008h ; 0000446A jne 0x4474
    DB 033h,0C0h ; 0000446C xor eax, eax
    DB 040h ; 0000446E inc eax
    DB 0E9h,0DEh,001h,000h,000h ; 0000446F jmp 0x4652
    DB 033h,0D2h ; 00004474 xor edx, edx
    DB 089h,055h,008h ; 00004476 mov dword ptr [ebp + 8], edx
    DB 08Bh,0C3h ; 00004479 mov eax, ebx
    DB 08Bh,008h ; 0000447B mov ecx, dword ptr [eax]
    DB 083h,0F9h,0FFh ; 0000447D cmp ecx, -1
    DB 074h,008h ; 00004480 je 0x448a
    DB 03Bh,0CAh ; 00004482 cmp ecx, edx
    DB 00Fh,083h,045h,001h,000h,000h ; 00004484 jae 0x45cf
    DB 083h,078h,004h,000h ; 0000448A cmp dword ptr [eax + 4], 0
    DB 074h,003h ; 0000448E je 0x4493
    DB 0FFh,045h,008h ; 00004490 inc dword ptr [ebp + 8]
    DB 042h ; 00004493 inc edx
    DB 083h,0C0h,00Ch ; 00004494 add eax, 0xc
    DB 03Bh,0D7h ; 00004497 cmp edx, edi
    DB 076h,0E0h ; 00004499 jbe 0x447b
    DB 083h,07Dh,008h,000h ; 0000449B cmp dword ptr [ebp + 8], 0
    DB 074h,014h ; 0000449F je 0x44b5
    DB 08Bh,046h,0F8h ; 000044A1 mov eax, dword ptr [esi - 8]
    DB 03Bh,045h,0FCh ; 000044A4 cmp eax, dword ptr [ebp - 4]
    DB 00Fh,082h,022h,001h,000h,000h ; 000044A7 jb 0x45cf
    DB 03Bh,0C6h ; 000044AD cmp eax, esi
    DB 00Fh,083h,01Ah,001h,000h,000h ; 000044AF jae 0x45cf
    DB 0A1h,010h,0A4h,000h,010h ; 000044B5 mov eax, dword ptr [0x1000a410]
    DB 08Bh,0FBh ; 000044BA mov edi, ebx
    DB 081h,0E7h,000h,0F0h,0FFh,0FFh ; 000044BC and edi, 0xfffff000
    DB 033h,0F6h ; 000044C2 xor esi, esi
    DB 085h,0C0h ; 000044C4 test eax, eax
    DB 07Eh,012h ; 000044C6 jle 0x44da
    DB 039h,03Ch,0B5h,018h,0A4h,000h,010h ; 000044C8 cmp dword ptr [esi*4 + 0x1000a418], edi
    DB 00Fh,084h,0FEh,000h,000h,000h ; 000044CF je 0x45d3
    DB 046h ; 000044D5 inc esi
    DB 03Bh,0F0h ; 000044D6 cmp esi, eax
    DB 07Ch,0EEh ; 000044D8 jl 0x44c8
    DB 06Ah,01Ch ; 000044DA push 0x1c
    DB 08Dh,045h,0E0h ; 000044DC lea eax, [ebp - 0x20]
    DB 050h ; 000044DF push eax
    DB 053h ; 000044E0 push ebx
    DB 0FFh,015h,0C4h,070h,000h,010h ; 000044E1 call dword ptr [0x100070c4]
    DB 085h,0C0h ; 000044E7 test eax, eax
    DB 00Fh,084h,060h,001h,000h,000h ; 000044E9 je 0x464f
    DB 081h,07Dh,0F8h,000h,000h,000h,001h ; 000044EF cmp dword ptr [ebp - 8], 0x1000000
    DB 00Fh,085h,053h,001h,000h,000h ; 000044F6 jne 0x464f
    DB 0F6h,045h,0F4h,0CCh ; 000044FC test byte ptr [ebp - 0xc], 0xcc
    DB 074h,056h ; 00004500 je 0x4558
    DB 08Bh,04Dh,0E4h ; 00004502 mov ecx, dword ptr [ebp - 0x1c]
    DB 066h,081h,039h,04Dh,05Ah ; 00004505 cmp word ptr [ecx], 0x5a4d
    DB 00Fh,085h,03Fh,001h,000h,000h ; 0000450A jne 0x464f
    DB 08Bh,041h,03Ch ; 00004510 mov eax, dword ptr [ecx + 0x3c]
    DB 003h,0C1h ; 00004513 add eax, ecx
    DB 081h,038h,050h,045h,000h,000h ; 00004515 cmp dword ptr [eax], 0x4550
    DB 00Fh,085h,02Eh,001h,000h,000h ; 0000451B jne 0x464f
    DB 066h,081h,078h,018h,00Bh,001h ; 00004521 cmp word ptr [eax + 0x18], 0x10b
    DB 00Fh,085h,022h,001h,000h,000h ; 00004527 jne 0x464f
    DB 02Bh,0D9h ; 0000452D sub ebx, ecx
    DB 066h,083h,078h,006h,000h ; 0000452F cmp word ptr [eax + 6], 0
    DB 00Fh,0B7h,048h,014h ; 00004534 movzx ecx, word ptr [eax + 0x14]
    DB 08Dh,04Ch,001h,018h ; 00004538 lea ecx, [ecx + eax + 0x18]
    DB 00Fh,086h,00Dh,001h,000h,000h ; 0000453C jbe 0x464f
    DB 08Bh,041h,00Ch ; 00004542 mov eax, dword ptr [ecx + 0xc]
    DB 03Bh,0D8h ; 00004545 cmp ebx, eax
    DB 072h,00Fh ; 00004547 jb 0x4558
    DB 08Bh,051h,008h ; 00004549 mov edx, dword ptr [ecx + 8]
    DB 003h,0D0h ; 0000454C add edx, eax
    DB 03Bh,0DAh ; 0000454E cmp ebx, edx
    DB 073h,006h ; 00004550 jae 0x4558
    DB 0F6h,041h,027h,080h ; 00004552 test byte ptr [ecx + 0x27], 0x80
    DB 075h,077h ; 00004556 jne 0x45cf
    DB 06Ah,001h ; 00004558 push 1
    DB 068h,058h,0A4h,000h,010h ; 0000455A push 0x1000a458
    DB 0FFh,015h,0C0h,070h,000h,010h ; 0000455F call dword ptr [0x100070c0]
    DB 085h,0C0h ; 00004565 test eax, eax
    DB 00Fh,085h,0FFh,0FEh,0FFh,0FFh ; 00004567 jne 0x446c
    DB 08Bh,00Dh,010h,0A4h,000h,010h ; 0000456D mov ecx, dword ptr [0x1000a410]
    DB 085h,0C9h ; 00004573 test ecx, ecx
    DB 08Bh,0D1h ; 00004575 mov edx, ecx
    DB 07Eh,013h ; 00004577 jle 0x458c
    DB 08Dh,004h,08Dh,014h,0A4h,000h,010h ; 00004579 lea eax, [ecx*4 + 0x1000a414]
    DB 039h,038h ; 00004580 cmp dword ptr [eax], edi
    DB 074h,008h ; 00004582 je 0x458c
    DB 04Ah ; 00004584 dec edx
    DB 083h,0E8h,004h ; 00004585 sub eax, 4
    DB 085h,0D2h ; 00004588 test edx, edx
    DB 07Fh,0F4h ; 0000458A jg 0x4580
    DB 085h,0D2h ; 0000458C test edx, edx
    DB 075h,02Dh ; 0000458E jne 0x45bd
    DB 06Ah,00Fh ; 00004590 push 0xf
    DB 05Bh ; 00004592 pop ebx
    DB 03Bh,0CBh ; 00004593 cmp ecx, ebx
    DB 07Fh,002h ; 00004595 jg 0x4599
    DB 08Bh,0D9h ; 00004597 mov ebx, ecx
    DB 033h,0D2h ; 00004599 xor edx, edx
    DB 085h,0DBh ; 0000459B test ebx, ebx
    DB 07Ch,012h ; 0000459D jl 0x45b1
    DB 08Dh,004h,095h,018h,0A4h,000h,010h ; 0000459F lea eax, [edx*4 + 0x1000a418]
    DB 08Bh,030h ; 000045A6 mov esi, dword ptr [eax]
    DB 042h ; 000045A8 inc edx
    DB 03Bh,0D3h ; 000045A9 cmp edx, ebx
    DB 089h,038h ; 000045AB mov dword ptr [eax], edi
    DB 08Bh,0FEh ; 000045AD mov edi, esi
    DB 07Eh,0EEh ; 000045AF jle 0x459f
    DB 083h,0F9h,010h ; 000045B1 cmp ecx, 0x10
    DB 07Dh,007h ; 000045B4 jge 0x45bd
    DB 041h ; 000045B6 inc ecx
    DB 089h,00Dh,010h,0A4h,000h,010h ; 000045B7 mov dword ptr [0x1000a410], ecx
    DB 06Ah,000h ; 000045BD push 0
    DB 068h,058h,0A4h,000h,010h ; 000045BF push 0x1000a458
    DB 0FFh,015h,0C0h,070h,000h,010h ; 000045C4 call dword ptr [0x100070c0]
    DB 0E9h,09Dh,0FEh,0FFh,0FFh ; 000045CA jmp 0x446c
    DB 033h,0C0h ; 000045CF xor eax, eax
    DB 0EBh,07Fh ; 000045D1 jmp 0x4652
    DB 085h,0F6h ; 000045D3 test esi, esi
    DB 00Fh,08Eh,091h,0FEh,0FFh,0FFh ; 000045D5 jle 0x446c
    DB 08Bh,01Dh,0C0h,070h,000h,010h ; 000045DB mov ebx, dword ptr [0x100070c0]
    DB 06Ah,001h ; 000045E1 push 1
    DB 068h,058h,0A4h,000h,010h ; 000045E3 push 0x1000a458
    DB 0FFh,0D3h ; 000045E8 call ebx
    DB 085h,0C0h ; 000045EA test eax, eax
    DB 00Fh,085h,07Ah,0FEh,0FFh,0FFh ; 000045EC jne 0x446c
    DB 039h,03Ch,0B5h,018h,0A4h,000h,010h ; 000045F2 cmp dword ptr [esi*4 + 0x1000a418], edi
    DB 074h,02Eh ; 000045F9 je 0x4629
    DB 0A1h,010h,0A4h,000h,010h ; 000045FB mov eax, dword ptr [0x1000a410]
    DB 08Dh,070h,0FFh ; 00004600 lea esi, [eax - 1]
    DB 085h,0F6h ; 00004603 test esi, esi
    DB 07Ch,010h ; 00004605 jl 0x4617
    DB 039h,03Ch,0B5h,018h,0A4h,000h,010h ; 00004607 cmp dword ptr [esi*4 + 0x1000a418], edi
    DB 074h,003h ; 0000460E je 0x4613
    DB 04Eh ; 00004610 dec esi
    DB 079h,0F4h ; 00004611 jns 0x4607
    DB 085h,0F6h ; 00004613 test esi, esi
    DB 07Dh,010h ; 00004615 jge 0x4627
    DB 083h,0F8h,010h ; 00004617 cmp eax, 0x10
    DB 07Dh,006h ; 0000461A jge 0x4622
    DB 040h ; 0000461C inc eax
    DB 0A3h,010h,0A4h,000h,010h ; 0000461D mov dword ptr [0x1000a410], eax
    DB 08Dh,070h,0FFh ; 00004622 lea esi, [eax - 1]
    DB 0EBh,002h ; 00004625 jmp 0x4629
    DB 074h,018h ; 00004627 je 0x4641
    DB 033h,0C9h ; 00004629 xor ecx, ecx
    DB 085h,0F6h ; 0000462B test esi, esi
    DB 07Ch,012h ; 0000462D jl 0x4641
    DB 08Dh,004h,08Dh,018h,0A4h,000h,010h ; 0000462F lea eax, [ecx*4 + 0x1000a418]
    DB 08Bh,010h ; 00004636 mov edx, dword ptr [eax]
    DB 041h ; 00004638 inc ecx
    DB 03Bh,0CEh ; 00004639 cmp ecx, esi
    DB 089h,038h ; 0000463B mov dword ptr [eax], edi
    DB 08Bh,0FAh ; 0000463D mov edi, edx
    DB 07Eh,0EEh ; 0000463F jle 0x462f
    DB 06Ah,000h ; 00004641 push 0
    DB 068h,058h,0A4h,000h,010h ; 00004643 push 0x1000a458
    DB 0FFh,0D3h ; 00004648 call ebx
    DB 0E9h,01Dh,0FEh,0FFh,0FFh ; 0000464A jmp 0x446c
    DB 083h,0C8h,0FFh ; 0000464F or eax, 0xffffffff
    DB 05Fh ; 00004652 pop edi
    DB 05Eh ; 00004653 pop esi
    DB 05Bh ; 00004654 pop ebx
    DB 0C9h ; 00004655 leave
    DB 0C3h ; 00004656 ret
    DB 055h ; 00004657 push ebp
    DB 08Bh,0ECh ; 00004658 mov ebp, esp
    DB 083h,0ECh,010h ; 0000465A sub esp, 0x10
    DB 053h ; 0000465D push ebx
    DB 033h,0DBh ; 0000465E xor ebx, ebx
    DB 039h,01Dh,05Ch,0A4h,000h,010h ; 00004660 cmp dword ptr [0x1000a45c], ebx
    DB 056h ; 00004666 push esi
    DB 057h ; 00004667 push edi
    DB 075h,06Dh ; 00004668 jne 0x46d7
    DB 068h,000h,079h,000h,010h ; 0000466A push 0x10007900
    DB 0FFh,015h,0C8h,070h,000h,010h ; 0000466F call dword ptr [0x100070c8]
    DB 08Bh,0F8h ; 00004675 mov edi, eax
    DB 03Bh,0FBh ; 00004677 cmp edi, ebx
    DB 00Fh,084h,093h,000h,000h,000h ; 00004679 je 0x4712
    DB 08Bh,035h,030h,070h,000h,010h ; 0000467F mov esi, dword ptr [0x10007030]
    DB 068h,0F4h,078h,000h,010h ; 00004685 push 0x100078f4
    DB 057h ; 0000468A push edi
    DB 0FFh,0D6h ; 0000468B call esi
    DB 085h,0C0h ; 0000468D test eax, eax
    DB 0A3h,05Ch,0A4h,000h,010h ; 0000468F mov dword ptr [0x1000a45c], eax
    DB 074h,07Ch ; 00004694 je 0x4712
    DB 068h,0E4h,078h,000h,010h ; 00004696 push 0x100078e4
    DB 057h ; 0000469B push edi
    DB 0FFh,0D6h ; 0000469C call esi
    DB 068h,0D0h,078h,000h,010h ; 0000469E push 0x100078d0
    DB 057h ; 000046A3 push edi
    DB 0A3h,060h,0A4h,000h,010h ; 000046A4 mov dword ptr [0x1000a460], eax
    DB 0FFh,0D6h ; 000046A9 call esi
    DB 083h,03Dh,038h,0A1h,000h,010h,002h ; 000046AB cmp dword ptr [0x1000a138], 2
    DB 0A3h,064h,0A4h,000h,010h ; 000046B2 mov dword ptr [0x1000a464], eax
    DB 075h,01Eh ; 000046B7 jne 0x46d7
    DB 068h,0B4h,078h,000h,010h ; 000046B9 push 0x100078b4
    DB 057h ; 000046BE push edi
    DB 0FFh,0D6h ; 000046BF call esi
    DB 085h,0C0h ; 000046C1 test eax, eax
    DB 0A3h,06Ch,0A4h,000h,010h ; 000046C3 mov dword ptr [0x1000a46c], eax
    DB 074h,00Dh ; 000046C8 je 0x46d7
    DB 068h,09Ch,078h,000h,010h ; 000046CA push 0x1000789c
    DB 057h ; 000046CF push edi
    DB 0FFh,0D6h ; 000046D0 call esi
    DB 0A3h,068h,0A4h,000h,010h ; 000046D2 mov dword ptr [0x1000a468], eax
    DB 0A1h,068h,0A4h,000h,010h ; 000046D7 mov eax, dword ptr [0x1000a468]
    DB 085h,0C0h ; 000046DC test eax, eax
    DB 074h,03Ch ; 000046DE je 0x471c
    DB 0FFh,0D0h ; 000046E0 call eax
    DB 085h,0C0h ; 000046E2 test eax, eax
    DB 074h,01Dh ; 000046E4 je 0x4703
    DB 08Dh,04Dh,0FCh ; 000046E6 lea ecx, [ebp - 4]
    DB 051h ; 000046E9 push ecx
    DB 06Ah,00Ch ; 000046EA push 0xc
    DB 08Dh,04Dh,0F0h ; 000046EC lea ecx, [ebp - 0x10]
    DB 051h ; 000046EF push ecx
    DB 06Ah,001h ; 000046F0 push 1
    DB 050h ; 000046F2 push eax
    DB 0FFh,015h,06Ch,0A4h,000h,010h ; 000046F3 call dword ptr [0x1000a46c]
    DB 085h,0C0h ; 000046F9 test eax, eax
    DB 074h,006h ; 000046FB je 0x4703
    DB 0F6h,045h,0F8h,001h ; 000046FD test byte ptr [ebp - 8], 1
    DB 075h,019h ; 00004701 jne 0x471c
    DB 083h,03Dh,044h,0A1h,000h,010h,004h ; 00004703 cmp dword ptr [0x1000a144], 4
    DB 072h,00Ah ; 0000470A jb 0x4716
    DB 080h,04Dh,012h,020h ; 0000470C or byte ptr [ebp + 0x12], 0x20
    DB 0EBh,029h ; 00004710 jmp 0x473b
    DB 033h,0C0h ; 00004712 xor eax, eax
    DB 0EBh,035h ; 00004714 jmp 0x474b
    DB 080h,04Dh,012h,004h ; 00004716 or byte ptr [ebp + 0x12], 4
    DB 0EBh,01Fh ; 0000471A jmp 0x473b
    DB 0A1h,060h,0A4h,000h,010h ; 0000471C mov eax, dword ptr [0x1000a460]
    DB 085h,0C0h ; 00004721 test eax, eax
    DB 074h,016h ; 00004723 je 0x473b
    DB 0FFh,0D0h ; 00004725 call eax
    DB 08Bh,0D8h ; 00004727 mov ebx, eax
    DB 085h,0DBh ; 00004729 test ebx, ebx
    DB 074h,00Eh ; 0000472B je 0x473b
    DB 0A1h,064h,0A4h,000h,010h ; 0000472D mov eax, dword ptr [0x1000a464]
    DB 085h,0C0h ; 00004732 test eax, eax
    DB 074h,005h ; 00004734 je 0x473b
    DB 053h ; 00004736 push ebx
    DB 0FFh,0D0h ; 00004737 call eax
    DB 08Bh,0D8h ; 00004739 mov ebx, eax
    DB 0FFh,075h,010h ; 0000473B push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 0000473E push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00004741 push dword ptr [ebp + 8]
    DB 053h ; 00004744 push ebx
    DB 0FFh,015h,05Ch,0A4h,000h,010h ; 00004745 call dword ptr [0x1000a45c]
    DB 05Fh ; 0000474B pop edi
    DB 05Eh ; 0000474C pop esi
    DB 05Bh ; 0000474D pop ebx
    DB 0C9h ; 0000474E leave
    DB 0C3h ; 0000474F ret
    DB 08Bh,04Ch,024h,00Ch ; 00004750 mov ecx, dword ptr [esp + 0xc]
    DB 057h ; 00004754 push edi
    DB 085h,0C9h ; 00004755 test ecx, ecx
    DB 00Fh,084h,092h,000h,000h,000h ; 00004757 je 0x47ef
    DB 056h ; 0000475D push esi
    DB 053h ; 0000475E push ebx
    DB 08Bh,0D9h ; 0000475F mov ebx, ecx
    DB 08Bh,074h,024h,014h ; 00004761 mov esi, dword ptr [esp + 0x14]
    DB 0F7h,0C6h,003h,000h,000h,000h ; 00004765 test esi, 3
    DB 08Bh,07Ch,024h,010h ; 0000476B mov edi, dword ptr [esp + 0x10]
    DB 075h,00Bh ; 0000476F jne 0x477c
    DB 0C1h,0E9h,002h ; 00004771 shr ecx, 2
    DB 00Fh,085h,085h,000h,000h,000h ; 00004774 jne 0x47ff
    DB 0EBh,027h ; 0000477A jmp 0x47a3
    DB 08Ah,006h ; 0000477C mov al, byte ptr [esi]
    DB 083h,0C6h,001h ; 0000477E add esi, 1
    DB 088h,007h ; 00004781 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 00004783 add edi, 1
    DB 083h,0E9h,001h ; 00004786 sub ecx, 1
    DB 074h,02Bh ; 00004789 je 0x47b6
    DB 084h,0C0h ; 0000478B test al, al
    DB 074h,02Fh ; 0000478D je 0x47be
    DB 0F7h,0C6h,003h,000h,000h,000h ; 0000478F test esi, 3
    DB 075h,0E5h ; 00004795 jne 0x477c
    DB 08Bh,0D9h ; 00004797 mov ebx, ecx
    DB 0C1h,0E9h,002h ; 00004799 shr ecx, 2
    DB 075h,061h ; 0000479C jne 0x47ff
    DB 083h,0E3h,003h ; 0000479E and ebx, 3
    DB 074h,013h ; 000047A1 je 0x47b6
    DB 08Ah,006h ; 000047A3 mov al, byte ptr [esi]
    DB 083h,0C6h,001h ; 000047A5 add esi, 1
    DB 088h,007h ; 000047A8 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 000047AA add edi, 1
    DB 084h,0C0h ; 000047AD test al, al
    DB 074h,037h ; 000047AF je 0x47e8
    DB 083h,0EBh,001h ; 000047B1 sub ebx, 1
    DB 075h,0EDh ; 000047B4 jne 0x47a3
    DB 08Bh,044h,024h,010h ; 000047B6 mov eax, dword ptr [esp + 0x10]
    DB 05Bh ; 000047BA pop ebx
    DB 05Eh ; 000047BB pop esi
    DB 05Fh ; 000047BC pop edi
    DB 0C3h ; 000047BD ret
    DB 0F7h,0C7h,003h,000h,000h,000h ; 000047BE test edi, 3
    DB 074h,016h ; 000047C4 je 0x47dc
    DB 088h,007h ; 000047C6 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 000047C8 add edi, 1
    DB 083h,0E9h,001h ; 000047CB sub ecx, 1
    DB 00Fh,084h,098h,000h,000h,000h ; 000047CE je 0x486c
    DB 0F7h,0C7h,003h,000h,000h,000h ; 000047D4 test edi, 3
    DB 075h,0EAh ; 000047DA jne 0x47c6
    DB 08Bh,0D9h ; 000047DC mov ebx, ecx
    DB 0C1h,0E9h,002h ; 000047DE shr ecx, 2
    DB 075h,074h ; 000047E1 jne 0x4857
    DB 088h,007h ; 000047E3 mov byte ptr [edi], al
    DB 083h,0C7h,001h ; 000047E5 add edi, 1
    DB 083h,0EBh,001h ; 000047E8 sub ebx, 1
    DB 075h,0F6h ; 000047EB jne 0x47e3
    DB 05Bh ; 000047ED pop ebx
    DB 05Eh ; 000047EE pop esi
    DB 08Bh,044h,024h,008h ; 000047EF mov eax, dword ptr [esp + 8]
    DB 05Fh ; 000047F3 pop edi
    DB 0C3h ; 000047F4 ret
    DB 089h,017h ; 000047F5 mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 000047F7 add edi, 4
    DB 083h,0E9h,001h ; 000047FA sub ecx, 1
    DB 074h,09Fh ; 000047FD je 0x479e
    DB 0BAh,0FFh,0FEh,0FEh,07Eh ; 000047FF mov edx, 0x7efefeff
    DB 08Bh,006h ; 00004804 mov eax, dword ptr [esi]
    DB 003h,0D0h ; 00004806 add edx, eax
    DB 083h,0F0h,0FFh ; 00004808 xor eax, 0xffffffff
    DB 033h,0C2h ; 0000480B xor eax, edx
    DB 08Bh,016h ; 0000480D mov edx, dword ptr [esi]
    DB 083h,0C6h,004h ; 0000480F add esi, 4
    DB 0A9h,000h,001h,001h,081h ; 00004812 test eax, 0x81010100
    DB 074h,0DCh ; 00004817 je 0x47f5
    DB 084h,0D2h ; 00004819 test dl, dl
    DB 074h,02Ch ; 0000481B je 0x4849
    DB 084h,0F6h ; 0000481D test dh, dh
    DB 074h,01Eh ; 0000481F je 0x483f
    DB 0F7h,0C2h,000h,000h,0FFh,000h ; 00004821 test edx, 0xff0000
    DB 074h,00Ch ; 00004827 je 0x4835
    DB 0F7h,0C2h,000h,000h,000h,0FFh ; 00004829 test edx, 0xff000000
    DB 075h,0C4h ; 0000482F jne 0x47f5
    DB 089h,017h ; 00004831 mov dword ptr [edi], edx
    DB 0EBh,018h ; 00004833 jmp 0x484d
    DB 081h,0E2h,0FFh,0FFh,000h,000h ; 00004835 and edx, 0xffff
    DB 089h,017h ; 0000483B mov dword ptr [edi], edx
    DB 0EBh,00Eh ; 0000483D jmp 0x484d
    DB 081h,0E2h,0FFh,000h,000h,000h ; 0000483F and edx, 0xff
    DB 089h,017h ; 00004845 mov dword ptr [edi], edx
    DB 0EBh,004h ; 00004847 jmp 0x484d
    DB 033h,0D2h ; 00004849 xor edx, edx
    DB 089h,017h ; 0000484B mov dword ptr [edi], edx
    DB 083h,0C7h,004h ; 0000484D add edi, 4
    DB 033h,0C0h ; 00004850 xor eax, eax
    DB 083h,0E9h,001h ; 00004852 sub ecx, 1
    DB 074h,00Ch ; 00004855 je 0x4863
    DB 033h,0C0h ; 00004857 xor eax, eax
    DB 089h,007h ; 00004859 mov dword ptr [edi], eax
    DB 083h,0C7h,004h ; 0000485B add edi, 4
    DB 083h,0E9h,001h ; 0000485E sub ecx, 1
    DB 075h,0F6h ; 00004861 jne 0x4859
    DB 083h,0E3h,003h ; 00004863 and ebx, 3
    DB 00Fh,085h,077h,0FFh,0FFh,0FFh ; 00004866 jne 0x47e3
    DB 08Bh,044h,024h,010h ; 0000486C mov eax, dword ptr [esp + 0x10]
    DB 05Bh ; 00004870 pop ebx
    DB 05Eh ; 00004871 pop esi
    DB 05Fh ; 00004872 pop edi
    DB 0C3h ; 00004873 ret
    DB 06Ah,008h ; 00004874 push 8
    DB 068h,010h,079h,000h,010h ; 00004876 push 0x10007910
    DB 0E8h,0BCh,0DCh,0FFh,0FFh ; 0000487B call 0x253c
    DB 083h,065h,0FCh,000h ; 00004880 and dword ptr [ebp - 4], 0
    DB 06Ah,000h ; 00004884 push 0
    DB 06Ah,001h ; 00004886 push 1
    DB 0E8h,066h,010h,000h,000h ; 00004888 call 0x58f3
    DB 059h ; 0000488D pop ecx
    DB 059h ; 0000488E pop ecx
    DB 0EBh,007h ; 0000488F jmp 0x4898
    DB 033h,0C0h ; 00004891 xor eax, eax
    DB 040h ; 00004893 inc eax
    DB 0C3h ; 00004894 ret
    DB 08Bh,065h,0E8h ; 00004895 mov esp, dword ptr [ebp - 0x18]
    DB 083h,04Dh,0FCh,0FFh ; 00004898 or dword ptr [ebp - 4], 0xffffffff
    DB 06Ah,003h ; 0000489C push 3
    DB 0FFh,015h,02Ch,070h,000h,010h ; 0000489E call dword ptr [0x1000702c]
    DB 0CCh ; 000048A4 int3
    DB 03Bh,00Dh,080h,095h,000h,010h ; 000048A5 cmp ecx, dword ptr [0x10009580]
    DB 075h,001h ; 000048AB jne 0x48ae
    DB 0C3h ; 000048AD ret
    DB 0E9h,0C1h,0FFh,0FFh,0FFh ; 000048AE jmp 0x4874
    DB 0E8h,00Bh,0CFh,0FFh,0FFh ; 000048B3 call 0x17c3
    DB 083h,0C0h,008h ; 000048B8 add eax, 8
    DB 0C3h ; 000048BB ret
    DB 06Ah,014h ; 000048BC push 0x14
    DB 068h,020h,079h,000h,010h ; 000048BE push 0x10007920
    DB 0E8h,074h,0DCh,0FFh,0FFh ; 000048C3 call 0x253c
    DB 08Bh,07Dh,008h ; 000048C8 mov edi, dword ptr [ebp + 8]
    DB 033h,0DBh ; 000048CB xor ebx, ebx
    DB 03Bh,0FBh ; 000048CD cmp edi, ebx
    DB 075h,00Eh ; 000048CF jne 0x48df
    DB 0FFh,075h,00Ch ; 000048D1 push dword ptr [ebp + 0xc]
    DB 0E8h,079h,0F5h,0FFh,0FFh ; 000048D4 call 0x3e52
    DB 059h ; 000048D9 pop ecx
    DB 0E9h,084h,001h,000h,000h ; 000048DA jmp 0x4a63
    DB 08Bh,075h,00Ch ; 000048DF mov esi, dword ptr [ebp + 0xc]
    DB 03Bh,0F3h ; 000048E2 cmp esi, ebx
    DB 075h,00Ch ; 000048E4 jne 0x48f2
    DB 057h ; 000048E6 push edi
    DB 0E8h,0ADh,0D1h,0FFh,0FFh ; 000048E7 call 0x1a99
    DB 059h ; 000048EC pop ecx
    DB 0E9h,06Fh,001h,000h,000h ; 000048ED jmp 0x4a61
    DB 083h,03Dh,024h,0A8h,000h,010h,003h ; 000048F2 cmp dword ptr [0x1000a824], 3
    DB 00Fh,085h,02Eh,001h,000h,000h ; 000048F9 jne 0x4a2d
    DB 089h,05Dh,0E4h ; 000048FF mov dword ptr [ebp - 0x1c], ebx
    DB 083h,0FEh,0E0h ; 00004902 cmp esi, -0x20
    DB 00Fh,087h,0F1h,000h,000h,000h ; 00004905 ja 0x49fc
    DB 06Ah,004h ; 0000490B push 4
    DB 0E8h,082h,0E0h,0FFh,0FFh ; 0000490D call 0x2994
    DB 059h ; 00004912 pop ecx
    DB 089h,05Dh,0FCh ; 00004913 mov dword ptr [ebp - 4], ebx
    DB 057h ; 00004916 push edi
    DB 0E8h,091h,0E8h,0FFh,0FFh ; 00004917 call 0x31ad
    DB 059h ; 0000491C pop ecx
    DB 089h,045h,0E0h ; 0000491D mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C3h ; 00004920 cmp eax, ebx
    DB 00Fh,084h,0A4h,000h,000h,000h ; 00004922 je 0x49cc
    DB 03Bh,035h,0D4h,0A5h,000h,010h ; 00004928 cmp esi, dword ptr [0x1000a5d4]
    DB 077h,04Ch ; 0000492E ja 0x497c
    DB 056h ; 00004930 push esi
    DB 057h ; 00004931 push edi
    DB 050h ; 00004932 push eax
    DB 0E8h,075h,0EDh,0FFh,0FFh ; 00004933 call 0x36ad
    DB 083h,0C4h,00Ch ; 00004938 add esp, 0xc
    DB 085h,0C0h ; 0000493B test eax, eax
    DB 074h,005h ; 0000493D je 0x4944
    DB 089h,07Dh,0E4h ; 0000493F mov dword ptr [ebp - 0x1c], edi
    DB 0EBh,038h ; 00004942 jmp 0x497c
    DB 056h ; 00004944 push esi
    DB 0E8h,042h,0F0h,0FFh,0FFh ; 00004945 call 0x398c
    DB 059h ; 0000494A pop ecx
    DB 089h,045h,0E4h ; 0000494B mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C3h ; 0000494E cmp eax, ebx
    DB 074h,02Ah ; 00004950 je 0x497c
    DB 08Bh,047h,0FCh ; 00004952 mov eax, dword ptr [edi - 4]
    DB 048h ; 00004955 dec eax
    DB 089h,045h,0DCh ; 00004956 mov dword ptr [ebp - 0x24], eax
    DB 03Bh,0C6h ; 00004959 cmp eax, esi
    DB 072h,002h ; 0000495B jb 0x495f
    DB 08Bh,0C6h ; 0000495D mov eax, esi
    DB 050h ; 0000495F push eax
    DB 057h ; 00004960 push edi
    DB 0FFh,075h,0E4h ; 00004961 push dword ptr [ebp - 0x1c]
    DB 0E8h,097h,0F6h,0FFh,0FFh ; 00004964 call 0x4000
    DB 057h ; 00004969 push edi
    DB 0E8h,03Eh,0E8h,0FFh,0FFh ; 0000496A call 0x31ad
    DB 089h,045h,0E0h ; 0000496F mov dword ptr [ebp - 0x20], eax
    DB 057h ; 00004972 push edi
    DB 050h ; 00004973 push eax
    DB 0E8h,05Fh,0E8h,0FFh,0FFh ; 00004974 call 0x31d8
    DB 083h,0C4h,018h ; 00004979 add esp, 0x18
    DB 039h,05Dh,0E4h ; 0000497C cmp dword ptr [ebp - 0x1c], ebx
    DB 075h,04Bh ; 0000497F jne 0x49cc
    DB 03Bh,0F3h ; 00004981 cmp esi, ebx
    DB 075h,006h ; 00004983 jne 0x498b
    DB 033h,0F6h ; 00004985 xor esi, esi
    DB 046h ; 00004987 inc esi
    DB 089h,075h,00Ch ; 00004988 mov dword ptr [ebp + 0xc], esi
    DB 083h,0C6h,00Fh ; 0000498B add esi, 0xf
    DB 083h,0E6h,0F0h ; 0000498E and esi, 0xfffffff0
    DB 089h,075h,00Ch ; 00004991 mov dword ptr [ebp + 0xc], esi
    DB 056h ; 00004994 push esi
    DB 053h ; 00004995 push ebx
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00004996 push dword ptr [0x1000a820]
    DB 0FFh,015h,05Ch,070h,000h,010h ; 0000499C call dword ptr [0x1000705c]
    DB 089h,045h,0E4h ; 000049A2 mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C3h ; 000049A5 cmp eax, ebx
    DB 074h,023h ; 000049A7 je 0x49cc
    DB 08Bh,047h,0FCh ; 000049A9 mov eax, dword ptr [edi - 4]
    DB 048h ; 000049AC dec eax
    DB 089h,045h,0DCh ; 000049AD mov dword ptr [ebp - 0x24], eax
    DB 03Bh,0C6h ; 000049B0 cmp eax, esi
    DB 072h,002h ; 000049B2 jb 0x49b6
    DB 08Bh,0C6h ; 000049B4 mov eax, esi
    DB 050h ; 000049B6 push eax
    DB 057h ; 000049B7 push edi
    DB 0FFh,075h,0E4h ; 000049B8 push dword ptr [ebp - 0x1c]
    DB 0E8h,040h,0F6h,0FFh,0FFh ; 000049BB call 0x4000
    DB 057h ; 000049C0 push edi
    DB 0FFh,075h,0E0h ; 000049C1 push dword ptr [ebp - 0x20]
    DB 0E8h,00Fh,0E8h,0FFh,0FFh ; 000049C4 call 0x31d8
    DB 083h,0C4h,014h ; 000049C9 add esp, 0x14
    DB 083h,04Dh,0FCh,0FFh ; 000049CC or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,04Fh,000h,000h,000h ; 000049D0 call 0x4a24
    DB 039h,05Dh,0E0h ; 000049D5 cmp dword ptr [ebp - 0x20], ebx
    DB 075h,022h ; 000049D8 jne 0x49fc
    DB 03Bh,0F3h ; 000049DA cmp esi, ebx
    DB 075h,003h ; 000049DC jne 0x49e1
    DB 033h,0F6h ; 000049DE xor esi, esi
    DB 046h ; 000049E0 inc esi
    DB 083h,0C6h,00Fh ; 000049E1 add esi, 0xf
    DB 083h,0E6h,0F0h ; 000049E4 and esi, 0xfffffff0
    DB 089h,075h,00Ch ; 000049E7 mov dword ptr [ebp + 0xc], esi
    DB 056h ; 000049EA push esi
    DB 057h ; 000049EB push edi
    DB 053h ; 000049EC push ebx
    DB 0FFh,035h,020h,0A8h,000h,010h ; 000049ED push dword ptr [0x1000a820]
    DB 0FFh,015h,0B4h,070h,000h,010h ; 000049F3 call dword ptr [0x100070b4]
    DB 089h,045h,0E4h ; 000049F9 mov dword ptr [ebp - 0x1c], eax
    DB 08Bh,045h,0E4h ; 000049FC mov eax, dword ptr [ebp - 0x1c]
    DB 03Bh,0C3h ; 000049FF cmp eax, ebx
    DB 075h,060h ; 00004A01 jne 0x4a63
    DB 039h,01Dh,004h,0A4h,000h,010h ; 00004A03 cmp dword ptr [0x1000a404], ebx
    DB 074h,058h ; 00004A09 je 0x4a63
    DB 056h ; 00004A0B push esi
    DB 0E8h,077h,0F2h,0FFh,0FFh ; 00004A0C call 0x3c88
    DB 059h ; 00004A11 pop ecx
    DB 085h,0C0h ; 00004A12 test eax, eax
    DB 00Fh,085h,0E5h,0FEh,0FFh,0FFh ; 00004A14 jne 0x48ff
    DB 0EBh,045h ; 00004A1A jmp 0x4a61
    DB 033h,0DBh ; 00004A1C xor ebx, ebx
    DB 08Bh,075h,00Ch ; 00004A1E mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,07Dh,008h ; 00004A21 mov edi, dword ptr [ebp + 8]
    DB 06Ah,004h ; 00004A24 push 4
    DB 0E8h,0B4h,0DEh,0FFh,0FFh ; 00004A26 call 0x28df
    DB 059h ; 00004A2B pop ecx
    DB 0C3h ; 00004A2C ret
    DB 033h,0C0h ; 00004A2D xor eax, eax
    DB 083h,0FEh,0E0h ; 00004A2F cmp esi, -0x20
    DB 077h,016h ; 00004A32 ja 0x4a4a
    DB 03Bh,0F3h ; 00004A34 cmp esi, ebx
    DB 075h,003h ; 00004A36 jne 0x4a3b
    DB 033h,0F6h ; 00004A38 xor esi, esi
    DB 046h ; 00004A3A inc esi
    DB 056h ; 00004A3B push esi
    DB 057h ; 00004A3C push edi
    DB 053h ; 00004A3D push ebx
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00004A3E push dword ptr [0x1000a820]
    DB 0FFh,015h,0B4h,070h,000h,010h ; 00004A44 call dword ptr [0x100070b4]
    DB 03Bh,0C3h ; 00004A4A cmp eax, ebx
    DB 075h,015h ; 00004A4C jne 0x4a63
    DB 039h,01Dh,004h,0A4h,000h,010h ; 00004A4E cmp dword ptr [0x1000a404], ebx
    DB 074h,00Dh ; 00004A54 je 0x4a63
    DB 056h ; 00004A56 push esi
    DB 0E8h,02Ch,0F2h,0FFh,0FFh ; 00004A57 call 0x3c88
    DB 059h ; 00004A5C pop ecx
    DB 085h,0C0h ; 00004A5D test eax, eax
    DB 075h,0CCh ; 00004A5F jne 0x4a2d
    DB 033h,0C0h ; 00004A61 xor eax, eax
    DB 0E8h,00Fh,0DBh,0FFh,0FFh ; 00004A63 call 0x2577
    DB 0C3h ; 00004A68 ret
    DB 06Ah,010h ; 00004A69 push 0x10
    DB 068h,030h,079h,000h,010h ; 00004A6B push 0x10007930
    DB 0E8h,0C7h,0DAh,0FFh,0FFh ; 00004A70 call 0x253c
    DB 083h,03Dh,024h,0A8h,000h,010h,003h ; 00004A75 cmp dword ptr [0x1000a824], 3
    DB 075h,03Ah ; 00004A7C jne 0x4ab8
    DB 06Ah,004h ; 00004A7E push 4
    DB 0E8h,00Fh,0DFh,0FFh,0FFh ; 00004A80 call 0x2994
    DB 059h ; 00004A85 pop ecx
    DB 083h,065h,0FCh,000h ; 00004A86 and dword ptr [ebp - 4], 0
    DB 08Bh,075h,008h ; 00004A8A mov esi, dword ptr [ebp + 8]
    DB 056h ; 00004A8D push esi
    DB 0E8h,01Ah,0E7h,0FFh,0FFh ; 00004A8E call 0x31ad
    DB 059h ; 00004A93 pop ecx
    DB 089h,045h,0E0h ; 00004A94 mov dword ptr [ebp - 0x20], eax
    DB 085h,0C0h ; 00004A97 test eax, eax
    DB 074h,00Bh ; 00004A99 je 0x4aa6
    DB 08Bh,076h,0FCh ; 00004A9B mov esi, dword ptr [esi - 4]
    DB 083h,0EEh,009h ; 00004A9E sub esi, 9
    DB 089h,075h,0E4h ; 00004AA1 mov dword ptr [ebp - 0x1c], esi
    DB 0EBh,003h ; 00004AA4 jmp 0x4aa9
    DB 08Bh,075h,0E4h ; 00004AA6 mov esi, dword ptr [ebp - 0x1c]
    DB 083h,04Dh,0FCh,0FFh ; 00004AA9 or dword ptr [ebp - 4], 0xffffffff
    DB 0E8h,024h,000h,000h,000h ; 00004AAD call 0x4ad6
    DB 083h,07Dh,0E0h,000h ; 00004AB2 cmp dword ptr [ebp - 0x20], 0
    DB 075h,013h ; 00004AB6 jne 0x4acb
    DB 0FFh,075h,008h ; 00004AB8 push dword ptr [ebp + 8]
    DB 06Ah,000h ; 00004ABB push 0
    DB 0FFh,035h,020h,0A8h,000h,010h ; 00004ABD push dword ptr [0x1000a820]
    DB 0FFh,015h,0CCh,070h,000h,010h ; 00004AC3 call dword ptr [0x100070cc]
    DB 08Bh,0F0h ; 00004AC9 mov esi, eax
    DB 08Bh,0C6h ; 00004ACB mov eax, esi
    DB 0E8h,0A5h,0DAh,0FFh,0FFh ; 00004ACD call 0x2577
    DB 0C3h ; 00004AD2 ret
    DB 08Bh,075h,0E4h ; 00004AD3 mov esi, dword ptr [ebp - 0x1c]
    DB 06Ah,004h ; 00004AD6 push 4
    DB 0E8h,002h,0DEh,0FFh,0FFh ; 00004AD8 call 0x28df
    DB 059h ; 00004ADD pop ecx
    DB 0C3h ; 00004ADE ret
    DB 056h ; 00004ADF push esi
    DB 08Bh,074h,024h,008h ; 00004AE0 mov esi, dword ptr [esp + 8]
    DB 085h,0F6h ; 00004AE4 test esi, esi
    DB 00Fh,084h,081h,001h,000h,000h ; 00004AE6 je 0x4c6d
    DB 0FFh,076h,004h ; 00004AEC push dword ptr [esi + 4]
    DB 0E8h,0A5h,0CFh,0FFh,0FFh ; 00004AEF call 0x1a99
    DB 0FFh,076h,008h ; 00004AF4 push dword ptr [esi + 8]
    DB 0E8h,09Dh,0CFh,0FFh,0FFh ; 00004AF7 call 0x1a99
    DB 0FFh,076h,00Ch ; 00004AFC push dword ptr [esi + 0xc]
    DB 0E8h,095h,0CFh,0FFh,0FFh ; 00004AFF call 0x1a99
    DB 0FFh,076h,010h ; 00004B04 push dword ptr [esi + 0x10]
    DB 0E8h,08Dh,0CFh,0FFh,0FFh ; 00004B07 call 0x1a99
    DB 0FFh,076h,014h ; 00004B0C push dword ptr [esi + 0x14]
    DB 0E8h,085h,0CFh,0FFh,0FFh ; 00004B0F call 0x1a99
    DB 0FFh,076h,018h ; 00004B14 push dword ptr [esi + 0x18]
    DB 0E8h,07Dh,0CFh,0FFh,0FFh ; 00004B17 call 0x1a99
    DB 0FFh,036h ; 00004B1C push dword ptr [esi]
    DB 0E8h,076h,0CFh,0FFh,0FFh ; 00004B1E call 0x1a99
    DB 0FFh,076h,020h ; 00004B23 push dword ptr [esi + 0x20]
    DB 0E8h,06Eh,0CFh,0FFh,0FFh ; 00004B26 call 0x1a99
    DB 0FFh,076h,024h ; 00004B2B push dword ptr [esi + 0x24]
    DB 0E8h,066h,0CFh,0FFh,0FFh ; 00004B2E call 0x1a99
    DB 0FFh,076h,028h ; 00004B33 push dword ptr [esi + 0x28]
    DB 0E8h,05Eh,0CFh,0FFh,0FFh ; 00004B36 call 0x1a99
    DB 0FFh,076h,02Ch ; 00004B3B push dword ptr [esi + 0x2c]
    DB 0E8h,056h,0CFh,0FFh,0FFh ; 00004B3E call 0x1a99
    DB 0FFh,076h,030h ; 00004B43 push dword ptr [esi + 0x30]
    DB 0E8h,04Eh,0CFh,0FFh,0FFh ; 00004B46 call 0x1a99
    DB 0FFh,076h,034h ; 00004B4B push dword ptr [esi + 0x34]
    DB 0E8h,046h,0CFh,0FFh,0FFh ; 00004B4E call 0x1a99
    DB 0FFh,076h,01Ch ; 00004B53 push dword ptr [esi + 0x1c]
    DB 0E8h,03Eh,0CFh,0FFh,0FFh ; 00004B56 call 0x1a99
    DB 0FFh,076h,038h ; 00004B5B push dword ptr [esi + 0x38]
    DB 0E8h,036h,0CFh,0FFh,0FFh ; 00004B5E call 0x1a99
    DB 0FFh,076h,03Ch ; 00004B63 push dword ptr [esi + 0x3c]
    DB 0E8h,02Eh,0CFh,0FFh,0FFh ; 00004B66 call 0x1a99
    DB 083h,0C4h,040h ; 00004B6B add esp, 0x40
    DB 0FFh,076h,040h ; 00004B6E push dword ptr [esi + 0x40]
    DB 0E8h,023h,0CFh,0FFh,0FFh ; 00004B71 call 0x1a99
    DB 0FFh,076h,044h ; 00004B76 push dword ptr [esi + 0x44]
    DB 0E8h,01Bh,0CFh,0FFh,0FFh ; 00004B79 call 0x1a99
    DB 0FFh,076h,048h ; 00004B7E push dword ptr [esi + 0x48]
    DB 0E8h,013h,0CFh,0FFh,0FFh ; 00004B81 call 0x1a99
    DB 0FFh,076h,04Ch ; 00004B86 push dword ptr [esi + 0x4c]
    DB 0E8h,00Bh,0CFh,0FFh,0FFh ; 00004B89 call 0x1a99
    DB 0FFh,076h,050h ; 00004B8E push dword ptr [esi + 0x50]
    DB 0E8h,003h,0CFh,0FFh,0FFh ; 00004B91 call 0x1a99
    DB 0FFh,076h,054h ; 00004B96 push dword ptr [esi + 0x54]
    DB 0E8h,0FBh,0CEh,0FFh,0FFh ; 00004B99 call 0x1a99
    DB 0FFh,076h,058h ; 00004B9E push dword ptr [esi + 0x58]
    DB 0E8h,0F3h,0CEh,0FFh,0FFh ; 00004BA1 call 0x1a99
    DB 0FFh,076h,05Ch ; 00004BA6 push dword ptr [esi + 0x5c]
    DB 0E8h,0EBh,0CEh,0FFh,0FFh ; 00004BA9 call 0x1a99
    DB 0FFh,076h,060h ; 00004BAE push dword ptr [esi + 0x60]
    DB 0E8h,0E3h,0CEh,0FFh,0FFh ; 00004BB1 call 0x1a99
    DB 0FFh,076h,064h ; 00004BB6 push dword ptr [esi + 0x64]
    DB 0E8h,0DBh,0CEh,0FFh,0FFh ; 00004BB9 call 0x1a99
    DB 0FFh,076h,068h ; 00004BBE push dword ptr [esi + 0x68]
    DB 0E8h,0D3h,0CEh,0FFh,0FFh ; 00004BC1 call 0x1a99
    DB 0FFh,076h,06Ch ; 00004BC6 push dword ptr [esi + 0x6c]
    DB 0E8h,0CBh,0CEh,0FFh,0FFh ; 00004BC9 call 0x1a99
    DB 0FFh,076h,070h ; 00004BCE push dword ptr [esi + 0x70]
    DB 0E8h,0C3h,0CEh,0FFh,0FFh ; 00004BD1 call 0x1a99
    DB 0FFh,076h,074h ; 00004BD6 push dword ptr [esi + 0x74]
    DB 0E8h,0BBh,0CEh,0FFh,0FFh ; 00004BD9 call 0x1a99
    DB 0FFh,076h,078h ; 00004BDE push dword ptr [esi + 0x78]
    DB 0E8h,0B3h,0CEh,0FFh,0FFh ; 00004BE1 call 0x1a99
    DB 0FFh,076h,07Ch ; 00004BE6 push dword ptr [esi + 0x7c]
    DB 0E8h,0ABh,0CEh,0FFh,0FFh ; 00004BE9 call 0x1a99
    DB 083h,0C4h,040h ; 00004BEE add esp, 0x40
    DB 0FFh,0B6h,080h,000h,000h,000h ; 00004BF1 push dword ptr [esi + 0x80]
    DB 0E8h,09Dh,0CEh,0FFh,0FFh ; 00004BF7 call 0x1a99
    DB 0FFh,0B6h,084h,000h,000h,000h ; 00004BFC push dword ptr [esi + 0x84]
    DB 0E8h,092h,0CEh,0FFh,0FFh ; 00004C02 call 0x1a99
    DB 0FFh,0B6h,088h,000h,000h,000h ; 00004C07 push dword ptr [esi + 0x88]
    DB 0E8h,087h,0CEh,0FFh,0FFh ; 00004C0D call 0x1a99
    DB 0FFh,0B6h,08Ch,000h,000h,000h ; 00004C12 push dword ptr [esi + 0x8c]
    DB 0E8h,07Ch,0CEh,0FFh,0FFh ; 00004C18 call 0x1a99
    DB 0FFh,0B6h,090h,000h,000h,000h ; 00004C1D push dword ptr [esi + 0x90]
    DB 0E8h,071h,0CEh,0FFh,0FFh ; 00004C23 call 0x1a99
    DB 0FFh,0B6h,094h,000h,000h,000h ; 00004C28 push dword ptr [esi + 0x94]
    DB 0E8h,066h,0CEh,0FFh,0FFh ; 00004C2E call 0x1a99
    DB 0FFh,0B6h,098h,000h,000h,000h ; 00004C33 push dword ptr [esi + 0x98]
    DB 0E8h,05Bh,0CEh,0FFh,0FFh ; 00004C39 call 0x1a99
    DB 0FFh,0B6h,09Ch,000h,000h,000h ; 00004C3E push dword ptr [esi + 0x9c]
    DB 0E8h,050h,0CEh,0FFh,0FFh ; 00004C44 call 0x1a99
    DB 0FFh,0B6h,0A0h,000h,000h,000h ; 00004C49 push dword ptr [esi + 0xa0]
    DB 0E8h,045h,0CEh,0FFh,0FFh ; 00004C4F call 0x1a99
    DB 0FFh,0B6h,0A4h,000h,000h,000h ; 00004C54 push dword ptr [esi + 0xa4]
    DB 0E8h,03Ah,0CEh,0FFh,0FFh ; 00004C5A call 0x1a99
    DB 0FFh,0B6h,0A8h,000h,000h,000h ; 00004C5F push dword ptr [esi + 0xa8]
    DB 0E8h,02Fh,0CEh,0FFh,0FFh ; 00004C65 call 0x1a99
    DB 083h,0C4h,02Ch ; 00004C6A add esp, 0x2c
    DB 05Eh ; 00004C6D pop esi
    DB 0C3h ; 00004C6E ret
    DB 056h ; 00004C6F push esi
    DB 08Bh,074h,024h,008h ; 00004C70 mov esi, dword ptr [esp + 8]
    DB 085h,0F6h ; 00004C74 test esi, esi
    DB 074h,054h ; 00004C76 je 0x4ccc
    DB 08Bh,006h ; 00004C78 mov eax, dword ptr [esi]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004C7A mov ecx, dword ptr [0x100097ec]
    DB 03Bh,001h ; 00004C80 cmp eax, dword ptr [ecx]
    DB 074h,00Fh ; 00004C82 je 0x4c93
    DB 03Bh,005h,0BCh,097h,000h,010h ; 00004C84 cmp eax, dword ptr [0x100097bc]
    DB 074h,007h ; 00004C8A je 0x4c93
    DB 050h ; 00004C8C push eax
    DB 0E8h,007h,0CEh,0FFh,0FFh ; 00004C8D call 0x1a99
    DB 059h ; 00004C92 pop ecx
    DB 08Bh,046h,004h ; 00004C93 mov eax, dword ptr [esi + 4]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004C96 mov ecx, dword ptr [0x100097ec]
    DB 03Bh,041h,004h ; 00004C9C cmp eax, dword ptr [ecx + 4]
    DB 074h,00Fh ; 00004C9F je 0x4cb0
    DB 03Bh,005h,0C0h,097h,000h,010h ; 00004CA1 cmp eax, dword ptr [0x100097c0]
    DB 074h,007h ; 00004CA7 je 0x4cb0
    DB 050h ; 00004CA9 push eax
    DB 0E8h,0EAh,0CDh,0FFh,0FFh ; 00004CAA call 0x1a99
    DB 059h ; 00004CAF pop ecx
    DB 08Bh,076h,008h ; 00004CB0 mov esi, dword ptr [esi + 8]
    DB 0A1h,0ECh,097h,000h,010h ; 00004CB3 mov eax, dword ptr [0x100097ec]
    DB 03Bh,070h,008h ; 00004CB8 cmp esi, dword ptr [eax + 8]
    DB 074h,00Fh ; 00004CBB je 0x4ccc
    DB 03Bh,035h,0C4h,097h,000h,010h ; 00004CBD cmp esi, dword ptr [0x100097c4]
    DB 074h,007h ; 00004CC3 je 0x4ccc
    DB 056h ; 00004CC5 push esi
    DB 0E8h,0CEh,0CDh,0FFh,0FFh ; 00004CC6 call 0x1a99
    DB 059h ; 00004CCB pop ecx
    DB 05Eh ; 00004CCC pop esi
    DB 0C3h ; 00004CCD ret
    DB 056h ; 00004CCE push esi
    DB 08Bh,074h,024h,008h ; 00004CCF mov esi, dword ptr [esp + 8]
    DB 085h,0F6h ; 00004CD3 test esi, esi
    DB 00Fh,084h,0CAh,000h,000h,000h ; 00004CD5 je 0x4da5
    DB 08Bh,046h,00Ch ; 00004CDB mov eax, dword ptr [esi + 0xc]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004CDE mov ecx, dword ptr [0x100097ec]
    DB 03Bh,041h,00Ch ; 00004CE4 cmp eax, dword ptr [ecx + 0xc]
    DB 074h,00Fh ; 00004CE7 je 0x4cf8
    DB 03Bh,005h,0C8h,097h,000h,010h ; 00004CE9 cmp eax, dword ptr [0x100097c8]
    DB 074h,007h ; 00004CEF je 0x4cf8
    DB 050h ; 00004CF1 push eax
    DB 0E8h,0A2h,0CDh,0FFh,0FFh ; 00004CF2 call 0x1a99
    DB 059h ; 00004CF7 pop ecx
    DB 08Bh,046h,010h ; 00004CF8 mov eax, dword ptr [esi + 0x10]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004CFB mov ecx, dword ptr [0x100097ec]
    DB 03Bh,041h,010h ; 00004D01 cmp eax, dword ptr [ecx + 0x10]
    DB 074h,00Fh ; 00004D04 je 0x4d15
    DB 03Bh,005h,0CCh,097h,000h,010h ; 00004D06 cmp eax, dword ptr [0x100097cc]
    DB 074h,007h ; 00004D0C je 0x4d15
    DB 050h ; 00004D0E push eax
    DB 0E8h,085h,0CDh,0FFh,0FFh ; 00004D0F call 0x1a99
    DB 059h ; 00004D14 pop ecx
    DB 08Bh,046h,014h ; 00004D15 mov eax, dword ptr [esi + 0x14]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004D18 mov ecx, dword ptr [0x100097ec]
    DB 03Bh,041h,014h ; 00004D1E cmp eax, dword ptr [ecx + 0x14]
    DB 074h,00Fh ; 00004D21 je 0x4d32
    DB 03Bh,005h,0D0h,097h,000h,010h ; 00004D23 cmp eax, dword ptr [0x100097d0]
    DB 074h,007h ; 00004D29 je 0x4d32
    DB 050h ; 00004D2B push eax
    DB 0E8h,068h,0CDh,0FFh,0FFh ; 00004D2C call 0x1a99
    DB 059h ; 00004D31 pop ecx
    DB 08Bh,046h,018h ; 00004D32 mov eax, dword ptr [esi + 0x18]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004D35 mov ecx, dword ptr [0x100097ec]
    DB 03Bh,041h,018h ; 00004D3B cmp eax, dword ptr [ecx + 0x18]
    DB 074h,00Fh ; 00004D3E je 0x4d4f
    DB 03Bh,005h,0D4h,097h,000h,010h ; 00004D40 cmp eax, dword ptr [0x100097d4]
    DB 074h,007h ; 00004D46 je 0x4d4f
    DB 050h ; 00004D48 push eax
    DB 0E8h,04Bh,0CDh,0FFh,0FFh ; 00004D49 call 0x1a99
    DB 059h ; 00004D4E pop ecx
    DB 08Bh,046h,01Ch ; 00004D4F mov eax, dword ptr [esi + 0x1c]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004D52 mov ecx, dword ptr [0x100097ec]
    DB 03Bh,041h,01Ch ; 00004D58 cmp eax, dword ptr [ecx + 0x1c]
    DB 074h,00Fh ; 00004D5B je 0x4d6c
    DB 03Bh,005h,0D8h,097h,000h,010h ; 00004D5D cmp eax, dword ptr [0x100097d8]
    DB 074h,007h ; 00004D63 je 0x4d6c
    DB 050h ; 00004D65 push eax
    DB 0E8h,02Eh,0CDh,0FFh,0FFh ; 00004D66 call 0x1a99
    DB 059h ; 00004D6B pop ecx
    DB 08Bh,046h,020h ; 00004D6C mov eax, dword ptr [esi + 0x20]
    DB 08Bh,00Dh,0ECh,097h,000h,010h ; 00004D6F mov ecx, dword ptr [0x100097ec]
    DB 03Bh,041h,020h ; 00004D75 cmp eax, dword ptr [ecx + 0x20]
    DB 074h,00Fh ; 00004D78 je 0x4d89
    DB 03Bh,005h,0DCh,097h,000h,010h ; 00004D7A cmp eax, dword ptr [0x100097dc]
    DB 074h,007h ; 00004D80 je 0x4d89
    DB 050h ; 00004D82 push eax
    DB 0E8h,011h,0CDh,0FFh,0FFh ; 00004D83 call 0x1a99
    DB 059h ; 00004D88 pop ecx
    DB 08Bh,076h,024h ; 00004D89 mov esi, dword ptr [esi + 0x24]
    DB 0A1h,0ECh,097h,000h,010h ; 00004D8C mov eax, dword ptr [0x100097ec]
    DB 03Bh,070h,024h ; 00004D91 cmp esi, dword ptr [eax + 0x24]
    DB 074h,00Fh ; 00004D94 je 0x4da5
    DB 03Bh,035h,0E0h,097h,000h,010h ; 00004D96 cmp esi, dword ptr [0x100097e0]
    DB 074h,007h ; 00004D9C je 0x4da5
    DB 056h ; 00004D9E push esi
    DB 0E8h,0F5h,0CCh,0FFh,0FFh ; 00004D9F call 0x1a99
    DB 059h ; 00004DA4 pop ecx
    DB 05Eh ; 00004DA5 pop esi
    DB 0C3h ; 00004DA6 ret
    DB 0CCh ; 00004DA7 int3
    DB 0CCh ; 00004DA8 int3
    DB 0CCh ; 00004DA9 int3
    DB 0CCh ; 00004DAA int3
    DB 0CCh ; 00004DAB int3
    DB 0CCh ; 00004DAC int3
    DB 0CCh ; 00004DAD int3
    DB 0CCh ; 00004DAE int3
    DB 0CCh ; 00004DAF int3
    DB 055h ; 00004DB0 push ebp
    DB 08Bh,0ECh ; 00004DB1 mov ebp, esp
    DB 056h ; 00004DB3 push esi
    DB 033h,0C0h ; 00004DB4 xor eax, eax
    DB 050h ; 00004DB6 push eax
    DB 050h ; 00004DB7 push eax
    DB 050h ; 00004DB8 push eax
    DB 050h ; 00004DB9 push eax
    DB 050h ; 00004DBA push eax
    DB 050h ; 00004DBB push eax
    DB 050h ; 00004DBC push eax
    DB 050h ; 00004DBD push eax
    DB 08Bh,055h,00Ch ; 00004DBE mov edx, dword ptr [ebp + 0xc]
    DB 08Dh,049h,000h ; 00004DC1 lea ecx, [ecx]
    DB 08Ah,002h ; 00004DC4 mov al, byte ptr [edx]
    DB 00Ah,0C0h ; 00004DC6 or al, al
    DB 074h,009h ; 00004DC8 je 0x4dd3
    DB 083h,0C2h,001h ; 00004DCA add edx, 1
    DB 00Fh,0ABh,004h,024h ; 00004DCD bts dword ptr [esp], eax
    DB 0EBh,0F1h ; 00004DD1 jmp 0x4dc4
    DB 08Bh,075h,008h ; 00004DD3 mov esi, dword ptr [ebp + 8]
    DB 083h,0C9h,0FFh ; 00004DD6 or ecx, 0xffffffff
    DB 08Dh,049h,000h ; 00004DD9 lea ecx, [ecx]
    DB 083h,0C1h,001h ; 00004DDC add ecx, 1
    DB 08Ah,006h ; 00004DDF mov al, byte ptr [esi]
    DB 00Ah,0C0h ; 00004DE1 or al, al
    DB 074h,009h ; 00004DE3 je 0x4dee
    DB 083h,0C6h,001h ; 00004DE5 add esi, 1
    DB 00Fh,0A3h,004h,024h ; 00004DE8 bt dword ptr [esp], eax
    DB 073h,0EEh ; 00004DEC jae 0x4ddc
    DB 08Bh,0C1h ; 00004DEE mov eax, ecx
    DB 083h,0C4h,020h ; 00004DF0 add esp, 0x20
    DB 05Eh ; 00004DF3 pop esi
    DB 0C9h ; 00004DF4 leave
    DB 0C3h ; 00004DF5 ret
    DB 0CCh ; 00004DF6 int3
    DB 0CCh ; 00004DF7 int3
    DB 0CCh ; 00004DF8 int3
    DB 0CCh ; 00004DF9 int3
    DB 0CCh ; 00004DFA int3
    DB 0CCh ; 00004DFB int3
    DB 0CCh ; 00004DFC int3
    DB 0CCh ; 00004DFD int3
    DB 0CCh ; 00004DFE int3
    DB 0CCh ; 00004DFF int3
    DB 08Bh,054h,024h,004h ; 00004E00 mov edx, dword ptr [esp + 4]
    DB 08Bh,04Ch,024h,008h ; 00004E04 mov ecx, dword ptr [esp + 8]
    DB 0F7h,0C2h,003h,000h,000h,000h ; 00004E08 test edx, 3
    DB 075h,03Ch ; 00004E0E jne 0x4e4c
    DB 08Bh,002h ; 00004E10 mov eax, dword ptr [edx]
    DB 03Ah,001h ; 00004E12 cmp al, byte ptr [ecx]
    DB 075h,02Eh ; 00004E14 jne 0x4e44
    DB 00Ah,0C0h ; 00004E16 or al, al
    DB 074h,026h ; 00004E18 je 0x4e40
    DB 03Ah,061h,001h ; 00004E1A cmp ah, byte ptr [ecx + 1]
    DB 075h,025h ; 00004E1D jne 0x4e44
    DB 00Ah,0E4h ; 00004E1F or ah, ah
    DB 074h,01Dh ; 00004E21 je 0x4e40
    DB 0C1h,0E8h,010h ; 00004E23 shr eax, 0x10
    DB 03Ah,041h,002h ; 00004E26 cmp al, byte ptr [ecx + 2]
    DB 075h,019h ; 00004E29 jne 0x4e44
    DB 00Ah,0C0h ; 00004E2B or al, al
    DB 074h,011h ; 00004E2D je 0x4e40
    DB 03Ah,061h,003h ; 00004E2F cmp ah, byte ptr [ecx + 3]
    DB 075h,010h ; 00004E32 jne 0x4e44
    DB 083h,0C1h,004h ; 00004E34 add ecx, 4
    DB 083h,0C2h,004h ; 00004E37 add edx, 4
    DB 00Ah,0E4h ; 00004E3A or ah, ah
    DB 075h,0D2h ; 00004E3C jne 0x4e10
    DB 08Bh,0FFh ; 00004E3E mov edi, edi
    DB 033h,0C0h ; 00004E40 xor eax, eax
    DB 0C3h ; 00004E42 ret
    DB 090h ; 00004E43 nop
    DB 01Bh,0C0h ; 00004E44 sbb eax, eax
    DB 0D1h,0E0h ; 00004E46 shl eax, 1
    DB 083h,0C0h,001h ; 00004E48 add eax, 1
    DB 0C3h ; 00004E4B ret
    DB 0F7h,0C2h,001h,000h,000h,000h ; 00004E4C test edx, 1
    DB 074h,018h ; 00004E52 je 0x4e6c
    DB 08Ah,002h ; 00004E54 mov al, byte ptr [edx]
    DB 083h,0C2h,001h ; 00004E56 add edx, 1
    DB 03Ah,001h ; 00004E59 cmp al, byte ptr [ecx]
    DB 075h,0E7h ; 00004E5B jne 0x4e44
    DB 083h,0C1h,001h ; 00004E5D add ecx, 1
    DB 00Ah,0C0h ; 00004E60 or al, al
    DB 074h,0DCh ; 00004E62 je 0x4e40
    DB 0F7h,0C2h,002h,000h,000h,000h ; 00004E64 test edx, 2
    DB 074h,0A4h ; 00004E6A je 0x4e10
    DB 066h,08Bh,002h ; 00004E6C mov ax, word ptr [edx]
    DB 083h,0C2h,002h ; 00004E6F add edx, 2
    DB 03Ah,001h ; 00004E72 cmp al, byte ptr [ecx]
    DB 075h,0CEh ; 00004E74 jne 0x4e44
    DB 00Ah,0C0h ; 00004E76 or al, al
    DB 074h,0C6h ; 00004E78 je 0x4e40
    DB 03Ah,061h,001h ; 00004E7A cmp ah, byte ptr [ecx + 1]
    DB 075h,0C5h ; 00004E7D jne 0x4e44
    DB 00Ah,0E4h ; 00004E7F or ah, ah
    DB 074h,0BDh ; 00004E81 je 0x4e40
    DB 083h,0C1h,002h ; 00004E83 add ecx, 2
    DB 0EBh,088h ; 00004E86 jmp 0x4e10
    DB 0CCh ; 00004E88 int3
    DB 0CCh ; 00004E89 int3
    DB 0CCh ; 00004E8A int3
    DB 0CCh ; 00004E8B int3
    DB 0CCh ; 00004E8C int3
    DB 0CCh ; 00004E8D int3
    DB 0CCh ; 00004E8E int3
    DB 0CCh ; 00004E8F int3
    DB 08Bh,044h,024h,00Ch ; 00004E90 mov eax, dword ptr [esp + 0xc]
    DB 085h,0C0h ; 00004E94 test eax, eax
    DB 074h,04Ah ; 00004E96 je 0x4ee2
    DB 08Bh,054h,024h,004h ; 00004E98 mov edx, dword ptr [esp + 4]
    DB 056h ; 00004E9C push esi
    DB 057h ; 00004E9D push edi
    DB 08Bh,0F2h ; 00004E9E mov esi, edx
    DB 08Bh,07Ch,024h,010h ; 00004EA0 mov edi, dword ptr [esp + 0x10]
    DB 00Bh,0D7h ; 00004EA4 or edx, edi
    DB 083h,0E2h,003h ; 00004EA6 and edx, 3
    DB 074h,038h ; 00004EA9 je 0x4ee3
    DB 0A9h,001h,000h,000h,000h ; 00004EAB test eax, 1
    DB 074h,011h ; 00004EB0 je 0x4ec3
    DB 08Ah,00Eh ; 00004EB2 mov cl, byte ptr [esi]
    DB 03Ah,00Fh ; 00004EB4 cmp cl, byte ptr [edi]
    DB 075h,058h ; 00004EB6 jne 0x4f10
    DB 083h,0C6h,001h ; 00004EB8 add esi, 1
    DB 083h,0C7h,001h ; 00004EBB add edi, 1
    DB 083h,0E8h,001h ; 00004EBE sub eax, 1
    DB 074h,01Dh ; 00004EC1 je 0x4ee0
    DB 08Ah,00Eh ; 00004EC3 mov cl, byte ptr [esi]
    DB 08Ah,017h ; 00004EC5 mov dl, byte ptr [edi]
    DB 038h,0D1h ; 00004EC7 cmp cl, dl
    DB 075h,045h ; 00004EC9 jne 0x4f10
    DB 08Ah,04Eh,001h ; 00004ECB mov cl, byte ptr [esi + 1]
    DB 08Ah,057h,001h ; 00004ECE mov dl, byte ptr [edi + 1]
    DB 038h,0D1h ; 00004ED1 cmp cl, dl
    DB 075h,03Bh ; 00004ED3 jne 0x4f10
    DB 083h,0C7h,002h ; 00004ED5 add edi, 2
    DB 083h,0C6h,002h ; 00004ED8 add esi, 2
    DB 083h,0E8h,002h ; 00004EDB sub eax, 2
    DB 075h,0E3h ; 00004EDE jne 0x4ec3
    DB 05Fh ; 00004EE0 pop edi
    DB 05Eh ; 00004EE1 pop esi
    DB 0C3h ; 00004EE2 ret
    DB 08Bh,0C8h ; 00004EE3 mov ecx, eax
    DB 083h,0E0h,003h ; 00004EE5 and eax, 3
    DB 0C1h,0E9h,002h ; 00004EE8 shr ecx, 2
    DB 074h,02Bh ; 00004EEB je 0x4f18
    DB 0F3h,0A7h ; 00004EED repe cmpsd dword ptr [esi], dword ptr es:[edi]
    DB 074h,027h ; 00004EEF je 0x4f18
    DB 08Bh,04Eh,0FCh ; 00004EF1 mov ecx, dword ptr [esi - 4]
    DB 08Bh,057h,0FCh ; 00004EF4 mov edx, dword ptr [edi - 4]
    DB 038h,0D1h ; 00004EF7 cmp cl, dl
    DB 075h,010h ; 00004EF9 jne 0x4f0b
    DB 038h,0F5h ; 00004EFB cmp ch, dh
    DB 075h,00Ch ; 00004EFD jne 0x4f0b
    DB 0C1h,0E9h,010h ; 00004EFF shr ecx, 0x10
    DB 0C1h,0EAh,010h ; 00004F02 shr edx, 0x10
    DB 038h,0D1h ; 00004F05 cmp cl, dl
    DB 075h,002h ; 00004F07 jne 0x4f0b
    DB 038h,0F5h ; 00004F09 cmp ch, dh
    DB 0B8h,000h,000h,000h,000h ; 00004F0B mov eax, 0
    DB 01Bh,0C0h ; 00004F10 sbb eax, eax
    DB 05Fh ; 00004F12 pop edi
    DB 083h,0D8h,0FFh ; 00004F13 sbb eax, -1
    DB 05Eh ; 00004F16 pop esi
    DB 0C3h ; 00004F17 ret
    DB 085h,0C0h ; 00004F18 test eax, eax
    DB 074h,0C4h ; 00004F1A je 0x4ee0
    DB 08Bh,016h ; 00004F1C mov edx, dword ptr [esi]
    DB 08Bh,00Fh ; 00004F1E mov ecx, dword ptr [edi]
    DB 038h,0CAh ; 00004F20 cmp dl, cl
    DB 075h,0E7h ; 00004F22 jne 0x4f0b
    DB 083h,0E8h,001h ; 00004F24 sub eax, 1
    DB 074h,01Ch ; 00004F27 je 0x4f45
    DB 038h,0EEh ; 00004F29 cmp dh, ch
    DB 075h,0DEh ; 00004F2B jne 0x4f0b
    DB 083h,0E8h,001h ; 00004F2D sub eax, 1
    DB 074h,013h ; 00004F30 je 0x4f45
    DB 081h,0E1h,000h,000h,0FFh,000h ; 00004F32 and ecx, 0xff0000
    DB 081h,0E2h,000h,000h,0FFh,000h ; 00004F38 and edx, 0xff0000
    DB 03Bh,0D1h ; 00004F3E cmp edx, ecx
    DB 075h,0C9h ; 00004F40 jne 0x4f0b
    DB 083h,0E8h,001h ; 00004F42 sub eax, 1
    DB 05Fh ; 00004F45 pop edi
    DB 05Eh ; 00004F46 pop esi
    DB 0C3h ; 00004F47 ret
    DB 06Ah,01Ch ; 00004F48 push 0x1c
    DB 068h,070h,07Fh,000h,010h ; 00004F4A push 0x10007f70
    DB 0E8h,0E8h,0D5h,0FFh,0FFh ; 00004F4F call 0x253c
    DB 033h,0F6h ; 00004F54 xor esi, esi
    DB 039h,035h,0C0h,0A4h,000h,010h ; 00004F56 cmp dword ptr [0x1000a4c0], esi
    DB 075h,035h ; 00004F5C jne 0x4f93
    DB 08Dh,045h,0E4h ; 00004F5E lea eax, [ebp - 0x1c]
    DB 050h ; 00004F61 push eax
    DB 033h,0FFh ; 00004F62 xor edi, edi
    DB 047h ; 00004F64 inc edi
    DB 057h ; 00004F65 push edi
    DB 068h,06Ch,07Fh,000h,010h ; 00004F66 push 0x10007f6c
    DB 057h ; 00004F6B push edi
    DB 0FFh,015h,0DCh,070h,000h,010h ; 00004F6C call dword ptr [0x100070dc]
    DB 085h,0C0h ; 00004F72 test eax, eax
    DB 074h,008h ; 00004F74 je 0x4f7e
    DB 089h,03Dh,0C0h,0A4h,000h,010h ; 00004F76 mov dword ptr [0x1000a4c0], edi
    DB 0EBh,015h ; 00004F7C jmp 0x4f93
    DB 0FFh,015h,048h,070h,000h,010h ; 00004F7E call dword ptr [0x10007048]
    DB 083h,0F8h,078h ; 00004F84 cmp eax, 0x78
    DB 075h,00Ah ; 00004F87 jne 0x4f93
    DB 0C7h,005h,0C0h,0A4h,000h,010h,002h,000h,000h,000h ; 00004F89 mov dword ptr [0x1000a4c0], 2
    DB 0A1h,0C0h,0A4h,000h,010h ; 00004F93 mov eax, dword ptr [0x1000a4c0]
    DB 083h,0F8h,002h ; 00004F98 cmp eax, 2
    DB 00Fh,084h,0EAh,000h,000h,000h ; 00004F9B je 0x508b
    DB 03Bh,0C6h ; 00004FA1 cmp eax, esi
    DB 00Fh,084h,0E2h,000h,000h,000h ; 00004FA3 je 0x508b
    DB 083h,0F8h,001h ; 00004FA9 cmp eax, 1
    DB 00Fh,085h,0FFh,000h,000h,000h ; 00004FAC jne 0x50b1
    DB 089h,075h,0DCh ; 00004FB2 mov dword ptr [ebp - 0x24], esi
    DB 089h,075h,0E0h ; 00004FB5 mov dword ptr [ebp - 0x20], esi
    DB 039h,075h,018h ; 00004FB8 cmp dword ptr [ebp + 0x18], esi
    DB 075h,008h ; 00004FBB jne 0x4fc5
    DB 0A1h,0B8h,0A4h,000h,010h ; 00004FBD mov eax, dword ptr [0x1000a4b8]
    DB 089h,045h,018h ; 00004FC2 mov dword ptr [ebp + 0x18], eax
    DB 056h ; 00004FC5 push esi
    DB 056h ; 00004FC6 push esi
    DB 0FFh,075h,010h ; 00004FC7 push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 00004FCA push dword ptr [ebp + 0xc]
    DB 033h,0C0h ; 00004FCD xor eax, eax
    DB 039h,075h,020h ; 00004FCF cmp dword ptr [ebp + 0x20], esi
    DB 00Fh,095h,0C0h ; 00004FD2 setne al
    DB 08Dh,004h,0C5h,001h,000h,000h,000h ; 00004FD5 lea eax, [eax*8 + 1]
    DB 050h ; 00004FDC push eax
    DB 0FFh,075h,018h ; 00004FDD push dword ptr [ebp + 0x18]
    DB 0FFh,015h,0D8h,070h,000h,010h ; 00004FE0 call dword ptr [0x100070d8]
    DB 08Bh,0F8h ; 00004FE6 mov edi, eax
    DB 089h,07Dh,0D8h ; 00004FE8 mov dword ptr [ebp - 0x28], edi
    DB 085h,0FFh ; 00004FEB test edi, edi
    DB 00Fh,084h,0BEh,000h,000h,000h ; 00004FED je 0x50b1
    DB 083h,065h,0FCh,000h ; 00004FF3 and dword ptr [ebp - 4], 0
    DB 08Dh,01Ch,03Fh ; 00004FF7 lea ebx, [edi + edi]
    DB 08Bh,0C3h ; 00004FFA mov eax, ebx
    DB 083h,0C0h,003h ; 00004FFC add eax, 3
    DB 083h,0E0h,0FCh ; 00004FFF and eax, 0xfffffffc
    DB 0E8h,079h,0D3h,0FFh,0FFh ; 00005002 call 0x2380
    DB 089h,065h,0E8h ; 00005007 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0F4h ; 0000500A mov esi, esp
    DB 089h,075h,0D4h ; 0000500C mov dword ptr [ebp - 0x2c], esi
    DB 053h ; 0000500F push ebx
    DB 06Ah,000h ; 00005010 push 0
    DB 056h ; 00005012 push esi
    DB 0E8h,098h,0ECh,0FFh,0FFh ; 00005013 call 0x3cb0
    DB 083h,0C4h,00Ch ; 00005018 add esp, 0xc
    DB 083h,04Dh,0FCh,0FFh ; 0000501B or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,015h ; 0000501F jmp 0x5036
    DB 033h,0C0h ; 00005021 xor eax, eax
    DB 040h ; 00005023 inc eax
    DB 0C3h ; 00005024 ret
    DB 08Bh,065h,0E8h ; 00005025 mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,061h,00Ah,000h,000h ; 00005028 call 0x5a8e
    DB 033h,0F6h ; 0000502D xor esi, esi
    DB 083h,04Dh,0FCh,0FFh ; 0000502F or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,07Dh,0D8h ; 00005033 mov edi, dword ptr [ebp - 0x28]
    DB 085h,0F6h ; 00005036 test esi, esi
    DB 075h,017h ; 00005038 jne 0x5051
    DB 057h ; 0000503A push edi
    DB 06Ah,002h ; 0000503B push 2
    DB 0E8h,0C8h,0CAh,0FFh,0FFh ; 0000503D call 0x1b0a
    DB 059h ; 00005042 pop ecx
    DB 059h ; 00005043 pop ecx
    DB 08Bh,0F0h ; 00005044 mov esi, eax
    DB 085h,0F6h ; 00005046 test esi, esi
    DB 074h,067h ; 00005048 je 0x50b1
    DB 0C7h,045h,0E0h,001h,000h,000h,000h ; 0000504A mov dword ptr [ebp - 0x20], 1
    DB 057h ; 00005051 push edi
    DB 056h ; 00005052 push esi
    DB 0FFh,075h,010h ; 00005053 push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 00005056 push dword ptr [ebp + 0xc]
    DB 06Ah,001h ; 00005059 push 1
    DB 0FFh,075h,018h ; 0000505B push dword ptr [ebp + 0x18]
    DB 0FFh,015h,0D8h,070h,000h,010h ; 0000505E call dword ptr [0x100070d8]
    DB 085h,0C0h ; 00005064 test eax, eax
    DB 074h,011h ; 00005066 je 0x5079
    DB 0FFh,075h,014h ; 00005068 push dword ptr [ebp + 0x14]
    DB 050h ; 0000506B push eax
    DB 056h ; 0000506C push esi
    DB 0FFh,075h,008h ; 0000506D push dword ptr [ebp + 8]
    DB 0FFh,015h,0DCh,070h,000h,010h ; 00005070 call dword ptr [0x100070dc]
    DB 089h,045h,0DCh ; 00005076 mov dword ptr [ebp - 0x24], eax
    DB 083h,07Dh,0E0h,000h ; 00005079 cmp dword ptr [ebp - 0x20], 0
    DB 074h,007h ; 0000507D je 0x5086
    DB 056h ; 0000507F push esi
    DB 0E8h,014h,0CAh,0FFh,0FFh ; 00005080 call 0x1a99
    DB 059h ; 00005085 pop ecx
    DB 08Bh,045h,0DCh ; 00005086 mov eax, dword ptr [ebp - 0x24]
    DB 0EBh,06Eh ; 00005089 jmp 0x50f9
    DB 08Bh,05Dh,01Ch ; 0000508B mov ebx, dword ptr [ebp + 0x1c]
    DB 03Bh,0DEh ; 0000508E cmp ebx, esi
    DB 075h,006h ; 00005090 jne 0x5098
    DB 08Bh,01Dh,0A8h,0A4h,000h,010h ; 00005092 mov ebx, dword ptr [0x1000a4a8]
    DB 08Bh,07Dh,018h ; 00005098 mov edi, dword ptr [ebp + 0x18]
    DB 085h,0FFh ; 0000509B test edi, edi
    DB 075h,006h ; 0000509D jne 0x50a5
    DB 08Bh,03Dh,0B8h,0A4h,000h,010h ; 0000509F mov edi, dword ptr [0x1000a4b8]
    DB 053h ; 000050A5 push ebx
    DB 0E8h,04Eh,00Bh,000h,000h ; 000050A6 call 0x5bf9
    DB 059h ; 000050AB pop ecx
    DB 083h,0F8h,0FFh ; 000050AC cmp eax, -1
    DB 075h,004h ; 000050AF jne 0x50b5
    DB 033h,0C0h ; 000050B1 xor eax, eax
    DB 0EBh,044h ; 000050B3 jmp 0x50f9
    DB 03Bh,0C7h ; 000050B5 cmp eax, edi
    DB 074h,01Eh ; 000050B7 je 0x50d7
    DB 06Ah,000h ; 000050B9 push 0
    DB 06Ah,000h ; 000050BB push 0
    DB 08Dh,04Dh,010h ; 000050BD lea ecx, [ebp + 0x10]
    DB 051h ; 000050C0 push ecx
    DB 0FFh,075h,00Ch ; 000050C1 push dword ptr [ebp + 0xc]
    DB 050h ; 000050C4 push eax
    DB 057h ; 000050C5 push edi
    DB 0E8h,071h,00Bh,000h,000h ; 000050C6 call 0x5c3c
    DB 083h,0C4h,018h ; 000050CB add esp, 0x18
    DB 08Bh,0F0h ; 000050CE mov esi, eax
    DB 085h,0F6h ; 000050D0 test esi, esi
    DB 074h,0DDh ; 000050D2 je 0x50b1
    DB 089h,075h,00Ch ; 000050D4 mov dword ptr [ebp + 0xc], esi
    DB 0FFh,075h,014h ; 000050D7 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 000050DA push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 000050DD push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 000050E0 push dword ptr [ebp + 8]
    DB 053h ; 000050E3 push ebx
    DB 0FFh,015h,0D4h,070h,000h,010h ; 000050E4 call dword ptr [0x100070d4]
    DB 08Bh,0F8h ; 000050EA mov edi, eax
    DB 085h,0F6h ; 000050EC test esi, esi
    DB 074h,007h ; 000050EE je 0x50f7
    DB 056h ; 000050F0 push esi
    DB 0E8h,0A3h,0C9h,0FFh,0FFh ; 000050F1 call 0x1a99
    DB 059h ; 000050F6 pop ecx
    DB 08Bh,0C7h ; 000050F7 mov eax, edi
    DB 08Dh,065h,0C8h ; 000050F9 lea esp, [ebp - 0x38]
    DB 0E8h,076h,0D4h,0FFh,0FFh ; 000050FC call 0x2577
    DB 0C3h ; 00005101 ret
    DB 0CCh ; 00005102 int3
    DB 0CCh ; 00005103 int3
    DB 0CCh ; 00005104 int3
    DB 0CCh ; 00005105 int3
    DB 0CCh ; 00005106 int3
    DB 0CCh ; 00005107 int3
    DB 0CCh ; 00005108 int3
    DB 0CCh ; 00005109 int3
    DB 0CCh ; 0000510A int3
    DB 0CCh ; 0000510B int3
    DB 0CCh ; 0000510C int3
    DB 0CCh ; 0000510D int3
    DB 0CCh ; 0000510E int3
    DB 0CCh ; 0000510F int3
    DB 055h ; 00005110 push ebp
    DB 08Bh,0ECh ; 00005111 mov ebp, esp
    DB 057h ; 00005113 push edi
    DB 056h ; 00005114 push esi
    DB 053h ; 00005115 push ebx
    DB 08Bh,04Dh,010h ; 00005116 mov ecx, dword ptr [ebp + 0x10]
    DB 0E3h,027h ; 00005119 jecxz 0x5142
    DB 08Bh,0D9h ; 0000511B mov ebx, ecx
    DB 08Bh,07Dh,008h ; 0000511D mov edi, dword ptr [ebp + 8]
    DB 08Bh,0F7h ; 00005120 mov esi, edi
    DB 033h,0C0h ; 00005122 xor eax, eax
    DB 0F2h,0AEh ; 00005124 repne scasb al, byte ptr es:[edi]
    DB 0F7h,0D9h ; 00005126 neg ecx
    DB 003h,0CBh ; 00005128 add ecx, ebx
    DB 08Bh,0FEh ; 0000512A mov edi, esi
    DB 08Bh,075h,00Ch ; 0000512C mov esi, dword ptr [ebp + 0xc]
    DB 0F3h,0A6h ; 0000512F repe cmpsb byte ptr [esi], byte ptr es:[edi]
    DB 08Ah,046h,0FFh ; 00005131 mov al, byte ptr [esi - 1]
    DB 033h,0C9h ; 00005134 xor ecx, ecx
    DB 03Ah,047h,0FFh ; 00005136 cmp al, byte ptr [edi - 1]
    DB 077h,005h ; 00005139 ja 0x5140
    DB 074h,005h ; 0000513B je 0x5142
    DB 083h,0E9h,002h ; 0000513D sub ecx, 2
    DB 0F7h,0D1h ; 00005140 not ecx
    DB 08Bh,0C1h ; 00005142 mov eax, ecx
    DB 05Bh ; 00005144 pop ebx
    DB 05Eh ; 00005145 pop esi
    DB 05Fh ; 00005146 pop edi
    DB 0C9h ; 00005147 leave
    DB 0C3h ; 00005148 ret
    DB 0CCh ; 00005149 int3
    DB 0CCh ; 0000514A int3
    DB 0CCh ; 0000514B int3
    DB 0CCh ; 0000514C int3
    DB 0CCh ; 0000514D int3
    DB 0CCh ; 0000514E int3
    DB 0CCh ; 0000514F int3
    DB 055h ; 00005150 push ebp
    DB 08Bh,0ECh ; 00005151 mov ebp, esp
    DB 056h ; 00005153 push esi
    DB 033h,0C0h ; 00005154 xor eax, eax
    DB 050h ; 00005156 push eax
    DB 050h ; 00005157 push eax
    DB 050h ; 00005158 push eax
    DB 050h ; 00005159 push eax
    DB 050h ; 0000515A push eax
    DB 050h ; 0000515B push eax
    DB 050h ; 0000515C push eax
    DB 050h ; 0000515D push eax
    DB 08Bh,055h,00Ch ; 0000515E mov edx, dword ptr [ebp + 0xc]
    DB 08Dh,049h,000h ; 00005161 lea ecx, [ecx]
    DB 08Ah,002h ; 00005164 mov al, byte ptr [edx]
    DB 00Ah,0C0h ; 00005166 or al, al
    DB 074h,009h ; 00005168 je 0x5173
    DB 083h,0C2h,001h ; 0000516A add edx, 1
    DB 00Fh,0ABh,004h,024h ; 0000516D bts dword ptr [esp], eax
    DB 0EBh,0F1h ; 00005171 jmp 0x5164
    DB 08Bh,075h,008h ; 00005173 mov esi, dword ptr [ebp + 8]
    DB 08Bh,0FFh ; 00005176 mov edi, edi
    DB 08Ah,006h ; 00005178 mov al, byte ptr [esi]
    DB 00Ah,0C0h ; 0000517A or al, al
    DB 074h,00Ch ; 0000517C je 0x518a
    DB 083h,0C6h,001h ; 0000517E add esi, 1
    DB 00Fh,0A3h,004h,024h ; 00005181 bt dword ptr [esp], eax
    DB 073h,0F1h ; 00005185 jae 0x5178
    DB 08Dh,046h,0FFh ; 00005187 lea eax, [esi - 1]
    DB 083h,0C4h,020h ; 0000518A add esp, 0x20
    DB 05Eh ; 0000518D pop esi
    DB 0C9h ; 0000518E leave
    DB 0C3h ; 0000518F ret
    DB 06Ah,038h ; 00005190 push 0x38
    DB 068h,080h,07Fh,000h,010h ; 00005192 push 0x10007f80
    DB 0E8h,0A0h,0D3h,0FFh,0FFh ; 00005197 call 0x253c
    DB 033h,0DBh ; 0000519C xor ebx, ebx
    DB 039h,01Dh,0E8h,0A4h,000h,010h ; 0000519E cmp dword ptr [0x1000a4e8], ebx
    DB 075h,038h ; 000051A4 jne 0x51de
    DB 053h ; 000051A6 push ebx
    DB 053h ; 000051A7 push ebx
    DB 033h,0F6h ; 000051A8 xor esi, esi
    DB 046h ; 000051AA inc esi
    DB 056h ; 000051AB push esi
    DB 068h,06Ch,07Fh,000h,010h ; 000051AC push 0x10007f6c
    DB 068h,000h,001h,000h,000h ; 000051B1 push 0x100
    DB 053h ; 000051B6 push ebx
    DB 0FFh,015h,0E4h,070h,000h,010h ; 000051B7 call dword ptr [0x100070e4]
    DB 085h,0C0h ; 000051BD test eax, eax
    DB 074h,008h ; 000051BF je 0x51c9
    DB 089h,035h,0E8h,0A4h,000h,010h ; 000051C1 mov dword ptr [0x1000a4e8], esi
    DB 0EBh,015h ; 000051C7 jmp 0x51de
    DB 0FFh,015h,048h,070h,000h,010h ; 000051C9 call dword ptr [0x10007048]
    DB 083h,0F8h,078h ; 000051CF cmp eax, 0x78
    DB 075h,00Ah ; 000051D2 jne 0x51de
    DB 0C7h,005h,0E8h,0A4h,000h,010h,002h,000h,000h,000h ; 000051D4 mov dword ptr [0x1000a4e8], 2
    DB 039h,05Dh,014h ; 000051DE cmp dword ptr [ebp + 0x14], ebx
    DB 07Eh,01Bh ; 000051E1 jle 0x51fe
    DB 08Bh,04Dh,014h ; 000051E3 mov ecx, dword ptr [ebp + 0x14]
    DB 08Bh,045h,010h ; 000051E6 mov eax, dword ptr [ebp + 0x10]
    DB 049h ; 000051E9 dec ecx
    DB 038h,018h ; 000051EA cmp byte ptr [eax], bl
    DB 074h,008h ; 000051EC je 0x51f6
    DB 040h ; 000051EE inc eax
    DB 03Bh,0CBh ; 000051EF cmp ecx, ebx
    DB 075h,0F6h ; 000051F1 jne 0x51e9
    DB 083h,0C9h,0FFh ; 000051F3 or ecx, 0xffffffff
    DB 083h,0C8h,0FFh ; 000051F6 or eax, 0xffffffff
    DB 02Bh,0C1h ; 000051F9 sub eax, ecx
    DB 001h,045h,014h ; 000051FB add dword ptr [ebp + 0x14], eax
    DB 0A1h,0E8h,0A4h,000h,010h ; 000051FE mov eax, dword ptr [0x1000a4e8]
    DB 083h,0F8h,002h ; 00005203 cmp eax, 2
    DB 00Fh,084h,0DCh,001h,000h,000h ; 00005206 je 0x53e8
    DB 03Bh,0C3h ; 0000520C cmp eax, ebx
    DB 00Fh,084h,0D4h,001h,000h,000h ; 0000520E je 0x53e8
    DB 083h,0F8h,001h ; 00005214 cmp eax, 1
    DB 00Fh,085h,0FEh,001h,000h,000h ; 00005217 jne 0x541b
    DB 033h,0FFh ; 0000521D xor edi, edi
    DB 089h,07Dh,0D4h ; 0000521F mov dword ptr [ebp - 0x2c], edi
    DB 089h,05Dh,0C8h ; 00005222 mov dword ptr [ebp - 0x38], ebx
    DB 089h,05Dh,0CCh ; 00005225 mov dword ptr [ebp - 0x34], ebx
    DB 039h,05Dh,020h ; 00005228 cmp dword ptr [ebp + 0x20], ebx
    DB 075h,008h ; 0000522B jne 0x5235
    DB 0A1h,0B8h,0A4h,000h,010h ; 0000522D mov eax, dword ptr [0x1000a4b8]
    DB 089h,045h,020h ; 00005232 mov dword ptr [ebp + 0x20], eax
    DB 053h ; 00005235 push ebx
    DB 053h ; 00005236 push ebx
    DB 0FFh,075h,014h ; 00005237 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 0000523A push dword ptr [ebp + 0x10]
    DB 033h,0C0h ; 0000523D xor eax, eax
    DB 039h,05Dh,024h ; 0000523F cmp dword ptr [ebp + 0x24], ebx
    DB 00Fh,095h,0C0h ; 00005242 setne al
    DB 08Dh,004h,0C5h,001h,000h,000h,000h ; 00005245 lea eax, [eax*8 + 1]
    DB 050h ; 0000524C push eax
    DB 0FFh,075h,020h ; 0000524D push dword ptr [ebp + 0x20]
    DB 0FFh,015h,0D8h,070h,000h,010h ; 00005250 call dword ptr [0x100070d8]
    DB 08Bh,0F0h ; 00005256 mov esi, eax
    DB 089h,075h,0D0h ; 00005258 mov dword ptr [ebp - 0x30], esi
    DB 03Bh,0F3h ; 0000525B cmp esi, ebx
    DB 00Fh,084h,0B8h,001h,000h,000h ; 0000525D je 0x541b
    DB 0C7h,045h,0FCh,001h,000h,000h,000h ; 00005263 mov dword ptr [ebp - 4], 1
    DB 08Dh,004h,036h ; 0000526A lea eax, [esi + esi]
    DB 083h,0C0h,003h ; 0000526D add eax, 3
    DB 083h,0E0h,0FCh ; 00005270 and eax, 0xfffffffc
    DB 0E8h,008h,0D1h,0FFh,0FFh ; 00005273 call 0x2380
    DB 089h,065h,0E8h ; 00005278 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0C4h ; 0000527B mov eax, esp
    DB 089h,045h,0E4h ; 0000527D mov dword ptr [ebp - 0x1c], eax
    DB 083h,04Dh,0FCh,0FFh ; 00005280 or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,01Bh ; 00005284 jmp 0x52a1
    DB 033h,0C0h ; 00005286 xor eax, eax
    DB 040h ; 00005288 inc eax
    DB 0C3h ; 00005289 ret
    DB 08Bh,065h,0E8h ; 0000528A mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,0FCh,007h,000h,000h ; 0000528D call 0x5a8e
    DB 033h,0DBh ; 00005292 xor ebx, ebx
    DB 089h,05Dh,0E4h ; 00005294 mov dword ptr [ebp - 0x1c], ebx
    DB 083h,04Dh,0FCh,0FFh ; 00005297 or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,07Dh,0D4h ; 0000529B mov edi, dword ptr [ebp - 0x2c]
    DB 08Bh,075h,0D0h ; 0000529E mov esi, dword ptr [ebp - 0x30]
    DB 039h,05Dh,0E4h ; 000052A1 cmp dword ptr [ebp - 0x1c], ebx
    DB 075h,01Ch ; 000052A4 jne 0x52c2
    DB 08Dh,004h,036h ; 000052A6 lea eax, [esi + esi]
    DB 050h ; 000052A9 push eax
    DB 0E8h,0A3h,0EBh,0FFh,0FFh ; 000052AA call 0x3e52
    DB 059h ; 000052AF pop ecx
    DB 089h,045h,0E4h ; 000052B0 mov dword ptr [ebp - 0x1c], eax
    DB 03Bh,0C3h ; 000052B3 cmp eax, ebx
    DB 00Fh,084h,060h,001h,000h,000h ; 000052B5 je 0x541b
    DB 0C7h,045h,0C8h,001h,000h,000h,000h ; 000052BB mov dword ptr [ebp - 0x38], 1
    DB 056h ; 000052C2 push esi
    DB 0FFh,075h,0E4h ; 000052C3 push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,014h ; 000052C6 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 000052C9 push dword ptr [ebp + 0x10]
    DB 06Ah,001h ; 000052CC push 1
    DB 0FFh,075h,020h ; 000052CE push dword ptr [ebp + 0x20]
    DB 0FFh,015h,0D8h,070h,000h,010h ; 000052D1 call dword ptr [0x100070d8]
    DB 085h,0C0h ; 000052D7 test eax, eax
    DB 00Fh,084h,0E6h,000h,000h,000h ; 000052D9 je 0x53c5
    DB 053h ; 000052DF push ebx
    DB 053h ; 000052E0 push ebx
    DB 056h ; 000052E1 push esi
    DB 0FFh,075h,0E4h ; 000052E2 push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,00Ch ; 000052E5 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 000052E8 push dword ptr [ebp + 8]
    DB 0FFh,015h,0E4h,070h,000h,010h ; 000052EB call dword ptr [0x100070e4]
    DB 08Bh,0F8h ; 000052F1 mov edi, eax
    DB 089h,07Dh,0D4h ; 000052F3 mov dword ptr [ebp - 0x2c], edi
    DB 03Bh,0FBh ; 000052F6 cmp edi, ebx
    DB 00Fh,084h,0C7h,000h,000h,000h ; 000052F8 je 0x53c5
    DB 0F6h,045h,00Dh,004h ; 000052FE test byte ptr [ebp + 0xd], 4
    DB 074h,02Dh ; 00005302 je 0x5331
    DB 039h,05Dh,01Ch ; 00005304 cmp dword ptr [ebp + 0x1c], ebx
    DB 00Fh,084h,0B8h,000h,000h,000h ; 00005307 je 0x53c5
    DB 03Bh,07Dh,01Ch ; 0000530D cmp edi, dword ptr [ebp + 0x1c]
    DB 00Fh,08Fh,0AFh,000h,000h,000h ; 00005310 jg 0x53c5
    DB 0FFh,075h,01Ch ; 00005316 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 00005319 push dword ptr [ebp + 0x18]
    DB 056h ; 0000531C push esi
    DB 0FFh,075h,0E4h ; 0000531D push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,00Ch ; 00005320 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005323 push dword ptr [ebp + 8]
    DB 0FFh,015h,0E4h,070h,000h,010h ; 00005326 call dword ptr [0x100070e4]
    DB 0E9h,094h,000h,000h,000h ; 0000532C jmp 0x53c5
    DB 0C7h,045h,0FCh,002h,000h,000h,000h ; 00005331 mov dword ptr [ebp - 4], 2
    DB 08Dh,004h,03Fh ; 00005338 lea eax, [edi + edi]
    DB 083h,0C0h,003h ; 0000533B add eax, 3
    DB 083h,0E0h,0FCh ; 0000533E and eax, 0xfffffffc
    DB 0E8h,03Ah,0D0h,0FFh,0FFh ; 00005341 call 0x2380
    DB 089h,065h,0E8h ; 00005346 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0C4h ; 00005349 mov eax, esp
    DB 089h,045h,0E0h ; 0000534B mov dword ptr [ebp - 0x20], eax
    DB 083h,04Dh,0FCh,0FFh ; 0000534E or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,01Bh ; 00005352 jmp 0x536f
    DB 033h,0C0h ; 00005354 xor eax, eax
    DB 040h ; 00005356 inc eax
    DB 0C3h ; 00005357 ret
    DB 08Bh,065h,0E8h ; 00005358 mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,02Eh,007h,000h,000h ; 0000535B call 0x5a8e
    DB 033h,0DBh ; 00005360 xor ebx, ebx
    DB 089h,05Dh,0E0h ; 00005362 mov dword ptr [ebp - 0x20], ebx
    DB 083h,04Dh,0FCh,0FFh ; 00005365 or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,07Dh,0D4h ; 00005369 mov edi, dword ptr [ebp - 0x2c]
    DB 08Bh,075h,0D0h ; 0000536C mov esi, dword ptr [ebp - 0x30]
    DB 039h,05Dh,0E0h ; 0000536F cmp dword ptr [ebp - 0x20], ebx
    DB 075h,018h ; 00005372 jne 0x538c
    DB 08Dh,004h,03Fh ; 00005374 lea eax, [edi + edi]
    DB 050h ; 00005377 push eax
    DB 0E8h,0D5h,0EAh,0FFh,0FFh ; 00005378 call 0x3e52
    DB 059h ; 0000537D pop ecx
    DB 089h,045h,0E0h ; 0000537E mov dword ptr [ebp - 0x20], eax
    DB 03Bh,0C3h ; 00005381 cmp eax, ebx
    DB 074h,040h ; 00005383 je 0x53c5
    DB 0C7h,045h,0CCh,001h,000h,000h,000h ; 00005385 mov dword ptr [ebp - 0x34], 1
    DB 057h ; 0000538C push edi
    DB 0FFh,075h,0E0h ; 0000538D push dword ptr [ebp - 0x20]
    DB 056h ; 00005390 push esi
    DB 0FFh,075h,0E4h ; 00005391 push dword ptr [ebp - 0x1c]
    DB 0FFh,075h,00Ch ; 00005394 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005397 push dword ptr [ebp + 8]
    DB 0FFh,015h,0E4h,070h,000h,010h ; 0000539A call dword ptr [0x100070e4]
    DB 085h,0C0h ; 000053A0 test eax, eax
    DB 074h,021h ; 000053A2 je 0x53c5
    DB 053h ; 000053A4 push ebx
    DB 053h ; 000053A5 push ebx
    DB 039h,05Dh,01Ch ; 000053A6 cmp dword ptr [ebp + 0x1c], ebx
    DB 075h,004h ; 000053A9 jne 0x53af
    DB 053h ; 000053AB push ebx
    DB 053h ; 000053AC push ebx
    DB 0EBh,006h ; 000053AD jmp 0x53b5
    DB 0FFh,075h,01Ch ; 000053AF push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 000053B2 push dword ptr [ebp + 0x18]
    DB 057h ; 000053B5 push edi
    DB 0FFh,075h,0E0h ; 000053B6 push dword ptr [ebp - 0x20]
    DB 053h ; 000053B9 push ebx
    DB 0FFh,075h,020h ; 000053BA push dword ptr [ebp + 0x20]
    DB 0FFh,015h,080h,070h,000h,010h ; 000053BD call dword ptr [0x10007080]
    DB 08Bh,0F8h ; 000053C3 mov edi, eax
    DB 039h,05Dh,0CCh ; 000053C5 cmp dword ptr [ebp - 0x34], ebx
    DB 074h,009h ; 000053C8 je 0x53d3
    DB 0FFh,075h,0E0h ; 000053CA push dword ptr [ebp - 0x20]
    DB 0E8h,0C7h,0C6h,0FFh,0FFh ; 000053CD call 0x1a99
    DB 059h ; 000053D2 pop ecx
    DB 039h,05Dh,0C8h ; 000053D3 cmp dword ptr [ebp - 0x38], ebx
    DB 074h,009h ; 000053D6 je 0x53e1
    DB 0FFh,075h,0E4h ; 000053D8 push dword ptr [ebp - 0x1c]
    DB 0E8h,0B9h,0C6h,0FFh,0FFh ; 000053DB call 0x1a99
    DB 059h ; 000053E0 pop ecx
    DB 08Bh,0C7h ; 000053E1 mov eax, edi
    DB 0E9h,05Bh,001h,000h,000h ; 000053E3 jmp 0x5543
    DB 089h,05Dh,0D8h ; 000053E8 mov dword ptr [ebp - 0x28], ebx
    DB 033h,0FFh ; 000053EB xor edi, edi
    DB 089h,05Dh,0C4h ; 000053ED mov dword ptr [ebp - 0x3c], ebx
    DB 039h,05Dh,008h ; 000053F0 cmp dword ptr [ebp + 8], ebx
    DB 075h,008h ; 000053F3 jne 0x53fd
    DB 0A1h,0A8h,0A4h,000h,010h ; 000053F5 mov eax, dword ptr [0x1000a4a8]
    DB 089h,045h,008h ; 000053FA mov dword ptr [ebp + 8], eax
    DB 039h,05Dh,020h ; 000053FD cmp dword ptr [ebp + 0x20], ebx
    DB 075h,008h ; 00005400 jne 0x540a
    DB 0A1h,0B8h,0A4h,000h,010h ; 00005402 mov eax, dword ptr [0x1000a4b8]
    DB 089h,045h,020h ; 00005407 mov dword ptr [ebp + 0x20], eax
    DB 0FFh,075h,008h ; 0000540A push dword ptr [ebp + 8]
    DB 0E8h,0E7h,007h,000h,000h ; 0000540D call 0x5bf9
    DB 059h ; 00005412 pop ecx
    DB 089h,045h,0C0h ; 00005413 mov dword ptr [ebp - 0x40], eax
    DB 083h,0F8h,0FFh ; 00005416 cmp eax, -1
    DB 075h,007h ; 00005419 jne 0x5422
    DB 033h,0C0h ; 0000541B xor eax, eax
    DB 0E9h,021h,001h,000h,000h ; 0000541D jmp 0x5543
    DB 03Bh,045h,020h ; 00005422 cmp eax, dword ptr [ebp + 0x20]
    DB 00Fh,084h,0EEh,000h,000h,000h ; 00005425 je 0x5519
    DB 053h ; 0000542B push ebx
    DB 053h ; 0000542C push ebx
    DB 08Dh,04Dh,014h ; 0000542D lea ecx, [ebp + 0x14]
    DB 051h ; 00005430 push ecx
    DB 0FFh,075h,010h ; 00005431 push dword ptr [ebp + 0x10]
    DB 050h ; 00005434 push eax
    DB 0FFh,075h,020h ; 00005435 push dword ptr [ebp + 0x20]
    DB 0E8h,0FFh,007h,000h,000h ; 00005438 call 0x5c3c
    DB 083h,0C4h,018h ; 0000543D add esp, 0x18
    DB 089h,045h,0D8h ; 00005440 mov dword ptr [ebp - 0x28], eax
    DB 03Bh,0C3h ; 00005443 cmp eax, ebx
    DB 074h,0D4h ; 00005445 je 0x541b
    DB 053h ; 00005447 push ebx
    DB 053h ; 00005448 push ebx
    DB 0FFh,075h,014h ; 00005449 push dword ptr [ebp + 0x14]
    DB 050h ; 0000544C push eax
    DB 0FFh,075h,00Ch ; 0000544D push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005450 push dword ptr [ebp + 8]
    DB 0FFh,015h,0E0h,070h,000h,010h ; 00005453 call dword ptr [0x100070e0]
    DB 08Bh,0F0h ; 00005459 mov esi, eax
    DB 089h,075h,0DCh ; 0000545B mov dword ptr [ebp - 0x24], esi
    DB 03Bh,0F3h ; 0000545E cmp esi, ebx
    DB 00Fh,084h,0A2h,000h,000h,000h ; 00005460 je 0x5508
    DB 089h,05Dh,0FCh ; 00005466 mov dword ptr [ebp - 4], ebx
    DB 083h,0C0h,003h ; 00005469 add eax, 3
    DB 083h,0E0h,0FCh ; 0000546C and eax, 0xfffffffc
    DB 0E8h,00Ch,0CFh,0FFh,0FFh ; 0000546F call 0x2380
    DB 089h,065h,0E8h ; 00005474 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0FCh ; 00005477 mov edi, esp
    DB 089h,07Dh,0BCh ; 00005479 mov dword ptr [ebp - 0x44], edi
    DB 056h ; 0000547C push esi
    DB 053h ; 0000547D push ebx
    DB 057h ; 0000547E push edi
    DB 0E8h,02Ch,0E8h,0FFh,0FFh ; 0000547F call 0x3cb0
    DB 083h,0C4h,00Ch ; 00005484 add esp, 0xc
    DB 0EBh,010h ; 00005487 jmp 0x5499
    DB 033h,0C0h ; 00005489 xor eax, eax
    DB 040h ; 0000548B inc eax
    DB 0C3h ; 0000548C ret
    DB 08Bh,065h,0E8h ; 0000548D mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,0F9h,005h,000h,000h ; 00005490 call 0x5a8e
    DB 033h,0DBh ; 00005495 xor ebx, ebx
    DB 033h,0FFh ; 00005497 xor edi, edi
    DB 083h,04Dh,0FCh,0FFh ; 00005499 or dword ptr [ebp - 4], 0xffffffff
    DB 03Bh,0FBh ; 0000549D cmp edi, ebx
    DB 075h,023h ; 0000549F jne 0x54c4
    DB 0FFh,075h,0DCh ; 000054A1 push dword ptr [ebp - 0x24]
    DB 0E8h,0A9h,0E9h,0FFh,0FFh ; 000054A4 call 0x3e52
    DB 059h ; 000054A9 pop ecx
    DB 08Bh,0F8h ; 000054AA mov edi, eax
    DB 03Bh,0FBh ; 000054AC cmp edi, ebx
    DB 074h,031h ; 000054AE je 0x54e1
    DB 0FFh,075h,0DCh ; 000054B0 push dword ptr [ebp - 0x24]
    DB 053h ; 000054B3 push ebx
    DB 057h ; 000054B4 push edi
    DB 0E8h,0F6h,0E7h,0FFh,0FFh ; 000054B5 call 0x3cb0
    DB 083h,0C4h,00Ch ; 000054BA add esp, 0xc
    DB 0C7h,045h,0C4h,001h,000h,000h,000h ; 000054BD mov dword ptr [ebp - 0x3c], 1
    DB 0FFh,075h,0DCh ; 000054C4 push dword ptr [ebp - 0x24]
    DB 057h ; 000054C7 push edi
    DB 0FFh,075h,014h ; 000054C8 push dword ptr [ebp + 0x14]
    DB 0FFh,075h,0D8h ; 000054CB push dword ptr [ebp - 0x28]
    DB 0FFh,075h,00Ch ; 000054CE push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 000054D1 push dword ptr [ebp + 8]
    DB 0FFh,015h,0E0h,070h,000h,010h ; 000054D4 call dword ptr [0x100070e0]
    DB 089h,045h,0DCh ; 000054DA mov dword ptr [ebp - 0x24], eax
    DB 03Bh,0C3h ; 000054DD cmp eax, ebx
    DB 075h,004h ; 000054DF jne 0x54e5
    DB 033h,0F6h ; 000054E1 xor esi, esi
    DB 0EBh,026h ; 000054E3 jmp 0x550b
    DB 0FFh,075h,01Ch ; 000054E5 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 000054E8 push dword ptr [ebp + 0x18]
    DB 08Dh,045h,0DCh ; 000054EB lea eax, [ebp - 0x24]
    DB 050h ; 000054EE push eax
    DB 057h ; 000054EF push edi
    DB 0FFh,075h,020h ; 000054F0 push dword ptr [ebp + 0x20]
    DB 0FFh,075h,0C0h ; 000054F3 push dword ptr [ebp - 0x40]
    DB 0E8h,041h,007h,000h,000h ; 000054F6 call 0x5c3c
    DB 083h,0C4h,018h ; 000054FB add esp, 0x18
    DB 08Bh,0F0h ; 000054FE mov esi, eax
    DB 0F7h,0DEh ; 00005500 neg esi
    DB 01Bh,0F6h ; 00005502 sbb esi, esi
    DB 0F7h,0DEh ; 00005504 neg esi
    DB 0EBh,003h ; 00005506 jmp 0x550b
    DB 08Bh,075h,0B8h ; 00005508 mov esi, dword ptr [ebp - 0x48]
    DB 039h,05Dh,0C4h ; 0000550B cmp dword ptr [ebp - 0x3c], ebx
    DB 074h,023h ; 0000550E je 0x5533
    DB 057h ; 00005510 push edi
    DB 0E8h,083h,0C5h,0FFh,0FFh ; 00005511 call 0x1a99
    DB 059h ; 00005516 pop ecx
    DB 0EBh,01Ah ; 00005517 jmp 0x5533
    DB 0FFh,075h,01Ch ; 00005519 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 0000551C push dword ptr [ebp + 0x18]
    DB 0FFh,075h,014h ; 0000551F push dword ptr [ebp + 0x14]
    DB 0FFh,075h,010h ; 00005522 push dword ptr [ebp + 0x10]
    DB 0FFh,075h,00Ch ; 00005525 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 00005528 push dword ptr [ebp + 8]
    DB 0FFh,015h,0E0h,070h,000h,010h ; 0000552B call dword ptr [0x100070e0]
    DB 08Bh,0F0h ; 00005531 mov esi, eax
    DB 039h,05Dh,0D8h ; 00005533 cmp dword ptr [ebp - 0x28], ebx
    DB 074h,009h ; 00005536 je 0x5541
    DB 0FFh,075h,0D8h ; 00005538 push dword ptr [ebp - 0x28]
    DB 0E8h,059h,0C5h,0FFh,0FFh ; 0000553B call 0x1a99
    DB 059h ; 00005540 pop ecx
    DB 08Bh,0C6h ; 00005541 mov eax, esi
    DB 08Dh,065h,0ACh ; 00005543 lea esp, [ebp - 0x54]
    DB 0E8h,02Ch,0D0h,0FFh,0FFh ; 00005546 call 0x2577
    DB 0C3h ; 0000554B ret
    DB 0CCh ; 0000554C int3
    DB 0CCh ; 0000554D int3
    DB 0CCh ; 0000554E int3
    DB 0CCh ; 0000554F int3
    DB 055h ; 00005550 push ebp
    DB 08Bh,0ECh ; 00005551 mov ebp, esp
    DB 057h ; 00005553 push edi
    DB 056h ; 00005554 push esi
    DB 08Bh,075h,00Ch ; 00005555 mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,04Dh,010h ; 00005558 mov ecx, dword ptr [ebp + 0x10]
    DB 08Bh,07Dh,008h ; 0000555B mov edi, dword ptr [ebp + 8]
    DB 08Bh,0C1h ; 0000555E mov eax, ecx
    DB 08Bh,0D1h ; 00005560 mov edx, ecx
    DB 003h,0C6h ; 00005562 add eax, esi
    DB 03Bh,0FEh ; 00005564 cmp edi, esi
    DB 076h,008h ; 00005566 jbe 0x5570
    DB 03Bh,0F8h ; 00005568 cmp edi, eax
    DB 00Fh,082h,07Ch,001h,000h,000h ; 0000556A jb 0x56ec
    DB 0F7h,0C7h,003h,000h,000h,000h ; 00005570 test edi, 3
    DB 075h,014h ; 00005576 jne 0x558c
    DB 0C1h,0E9h,002h ; 00005578 shr ecx, 2
    DB 083h,0E2h,003h ; 0000557B and edx, 3
    DB 083h,0F9h,008h ; 0000557E cmp ecx, 8
    DB 072h,029h ; 00005581 jb 0x55ac
    DB 0F3h,0A5h ; 00005583 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,09Ch,056h,000h,010h ; 00005585 jmp dword ptr [edx*4 + 0x1000569c]
    DB 08Bh,0C7h ; 0000558C mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 0000558E mov edx, 3
    DB 083h,0E9h,004h ; 00005593 sub ecx, 4
    DB 072h,00Ch ; 00005596 jb 0x55a4
    DB 083h,0E0h,003h ; 00005598 and eax, 3
    DB 003h,0C8h ; 0000559B add ecx, eax
    DB 0FFh,024h,085h,0B0h,055h,000h,010h ; 0000559D jmp dword ptr [eax*4 + 0x100055b0]
    DB 0FFh,024h,08Dh,0ACh,056h,000h,010h ; 000055A4 jmp dword ptr [ecx*4 + 0x100056ac]
    DB 090h ; 000055AB nop
    DB 0FFh,024h,08Dh,030h,056h,000h,010h ; 000055AC jmp dword ptr [ecx*4 + 0x10005630]
    DB 090h ; 000055B3 nop
    DB 0C0h,055h,000h,010h ; 000055B4 rcl byte ptr [ebp], 0x10
    DB 0ECh ; 000055B8 in al, dx
    DB 055h ; 000055B9 push ebp
    DB 000h,010h ; 000055BA add byte ptr [eax], dl
    DB 010h,056h,000h ; 000055BC adc byte ptr [esi], dl
    DB 010h,023h ; 000055BF adc byte ptr [ebx], ah
    DB 0D1h,08Ah,006h,088h,007h,08Ah ; 000055C1 ror dword ptr [edx - 0x75f877fa], 1
    DB 046h ; 000055C7 inc esi
    DB 001h,088h,047h,001h,08Ah,046h ; 000055C8 add dword ptr [eax + 0x468a0147], ecx
    DB 002h,0C1h ; 000055CE add al, cl
    DB 0E9h,002h,088h,047h,002h ; 000055D0 jmp 0x247ddd7
    DB 083h,0C6h,003h ; 000055D5 add esi, 3
    DB 083h,0C7h,003h ; 000055D8 add edi, 3
    DB 083h,0F9h,008h ; 000055DB cmp ecx, 8
    DB 072h,0CCh ; 000055DE jb 0x55ac
    DB 0F3h,0A5h ; 000055E0 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,09Ch,056h,000h,010h ; 000055E2 jmp dword ptr [edx*4 + 0x1000569c]
    DB 08Dh,049h,000h ; 000055E9 lea ecx, [ecx]
    DB 023h,0D1h ; 000055EC and edx, ecx
    DB 08Ah,006h ; 000055EE mov al, byte ptr [esi]
    DB 088h,007h ; 000055F0 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 000055F2 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 000055F5 shr ecx, 2
    DB 088h,047h,001h ; 000055F8 mov byte ptr [edi + 1], al
    DB 083h,0C6h,002h ; 000055FB add esi, 2
    DB 083h,0C7h,002h ; 000055FE add edi, 2
    DB 083h,0F9h,008h ; 00005601 cmp ecx, 8
    DB 072h,0A6h ; 00005604 jb 0x55ac
    DB 0F3h,0A5h ; 00005606 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,09Ch,056h,000h,010h ; 00005608 jmp dword ptr [edx*4 + 0x1000569c]
    DB 090h ; 0000560F nop
    DB 023h,0D1h ; 00005610 and edx, ecx
    DB 08Ah,006h ; 00005612 mov al, byte ptr [esi]
    DB 088h,007h ; 00005614 mov byte ptr [edi], al
    DB 083h,0C6h,001h ; 00005616 add esi, 1
    DB 0C1h,0E9h,002h ; 00005619 shr ecx, 2
    DB 083h,0C7h,001h ; 0000561C add edi, 1
    DB 083h,0F9h,008h ; 0000561F cmp ecx, 8
    DB 072h,088h ; 00005622 jb 0x55ac
    DB 0F3h,0A5h ; 00005624 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FFh,024h,095h,09Ch,056h,000h,010h ; 00005626 jmp dword ptr [edx*4 + 0x1000569c]
    DB 08Dh,049h,000h ; 0000562D lea ecx, [ecx]
    DB 093h ; 00005630 xchg ebx, eax
    DB 056h ; 00005631 push esi
    DB 000h,010h ; 00005632 add byte ptr [eax], dl
    DB 080h,056h,000h,010h ; 00005634 adc byte ptr [esi], 0x10
    DB 078h,056h ; 00005638 js 0x5690
    DB 000h,010h ; 0000563A add byte ptr [eax], dl
    DB 070h,056h ; 0000563C jo 0x5694
    DB 000h,010h ; 0000563E add byte ptr [eax], dl
    DB 068h,056h,000h,010h,060h ; 00005640 push 0x60100056
    DB 056h ; 00005645 push esi
    DB 000h,010h ; 00005646 add byte ptr [eax], dl
    DB 058h ; 00005648 pop eax
    DB 056h ; 00005649 push esi
    DB 000h,010h ; 0000564A add byte ptr [eax], dl
    DB 050h ; 0000564C push eax
    DB 056h ; 0000564D push esi
    DB 000h,010h ; 0000564E add byte ptr [eax], dl
    DB 08Bh,044h,08Eh,0E4h ; 00005650 mov eax, dword ptr [esi + ecx*4 - 0x1c]
    DB 089h,044h,08Fh,0E4h ; 00005654 mov dword ptr [edi + ecx*4 - 0x1c], eax
    DB 08Bh,044h,08Eh,0E8h ; 00005658 mov eax, dword ptr [esi + ecx*4 - 0x18]
    DB 089h,044h,08Fh,0E8h ; 0000565C mov dword ptr [edi + ecx*4 - 0x18], eax
    DB 08Bh,044h,08Eh,0ECh ; 00005660 mov eax, dword ptr [esi + ecx*4 - 0x14]
    DB 089h,044h,08Fh,0ECh ; 00005664 mov dword ptr [edi + ecx*4 - 0x14], eax
    DB 08Bh,044h,08Eh,0F0h ; 00005668 mov eax, dword ptr [esi + ecx*4 - 0x10]
    DB 089h,044h,08Fh,0F0h ; 0000566C mov dword ptr [edi + ecx*4 - 0x10], eax
    DB 08Bh,044h,08Eh,0F4h ; 00005670 mov eax, dword ptr [esi + ecx*4 - 0xc]
    DB 089h,044h,08Fh,0F4h ; 00005674 mov dword ptr [edi + ecx*4 - 0xc], eax
    DB 08Bh,044h,08Eh,0F8h ; 00005678 mov eax, dword ptr [esi + ecx*4 - 8]
    DB 089h,044h,08Fh,0F8h ; 0000567C mov dword ptr [edi + ecx*4 - 8], eax
    DB 08Bh,044h,08Eh,0FCh ; 00005680 mov eax, dword ptr [esi + ecx*4 - 4]
    DB 089h,044h,08Fh,0FCh ; 00005684 mov dword ptr [edi + ecx*4 - 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 00005688 lea eax, [ecx*4]
    DB 003h,0F0h ; 0000568F add esi, eax
    DB 003h,0F8h ; 00005691 add edi, eax
    DB 0FFh,024h,095h,09Ch,056h,000h,010h ; 00005693 jmp dword ptr [edx*4 + 0x1000569c]
    DB 08Bh,0FFh ; 0000569A mov edi, edi
    DB 0ACh ; 0000569C lodsb al, byte ptr [esi]
    DB 056h ; 0000569D push esi
    DB 000h,010h ; 0000569E add byte ptr [eax], dl
    DB 0B4h,056h ; 000056A0 mov ah, 0x56
    DB 000h,010h ; 000056A2 add byte ptr [eax], dl
    DB 0C0h,056h,000h,010h ; 000056A4 rcl byte ptr [esi], 0x10
    DB 0D4h,056h ; 000056A8 aam 0x56
    DB 000h,010h ; 000056AA add byte ptr [eax], dl
    DB 08Bh,045h,008h ; 000056AC mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000056AF pop esi
    DB 05Fh ; 000056B0 pop edi
    DB 0C9h ; 000056B1 leave
    DB 0C3h ; 000056B2 ret
    DB 090h ; 000056B3 nop
    DB 08Ah,006h ; 000056B4 mov al, byte ptr [esi]
    DB 088h,007h ; 000056B6 mov byte ptr [edi], al
    DB 08Bh,045h,008h ; 000056B8 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000056BB pop esi
    DB 05Fh ; 000056BC pop edi
    DB 0C9h ; 000056BD leave
    DB 0C3h ; 000056BE ret
    DB 090h ; 000056BF nop
    DB 08Ah,006h ; 000056C0 mov al, byte ptr [esi]
    DB 088h,007h ; 000056C2 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 000056C4 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 000056C7 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 000056CA mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000056CD pop esi
    DB 05Fh ; 000056CE pop edi
    DB 0C9h ; 000056CF leave
    DB 0C3h ; 000056D0 ret
    DB 08Dh,049h,000h ; 000056D1 lea ecx, [ecx]
    DB 08Ah,006h ; 000056D4 mov al, byte ptr [esi]
    DB 088h,007h ; 000056D6 mov byte ptr [edi], al
    DB 08Ah,046h,001h ; 000056D8 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 000056DB mov byte ptr [edi + 1], al
    DB 08Ah,046h,002h ; 000056DE mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 000056E1 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 000056E4 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 000056E7 pop esi
    DB 05Fh ; 000056E8 pop edi
    DB 0C9h ; 000056E9 leave
    DB 0C3h ; 000056EA ret
    DB 090h ; 000056EB nop
    DB 08Dh,074h,031h,0FCh ; 000056EC lea esi, [ecx + esi - 4]
    DB 08Dh,07Ch,039h,0FCh ; 000056F0 lea edi, [ecx + edi - 4]
    DB 0F7h,0C7h,003h,000h,000h,000h ; 000056F4 test edi, 3
    DB 075h,024h ; 000056FA jne 0x5720
    DB 0C1h,0E9h,002h ; 000056FC shr ecx, 2
    DB 083h,0E2h,003h ; 000056FF and edx, 3
    DB 083h,0F9h,008h ; 00005702 cmp ecx, 8
    DB 072h,00Dh ; 00005705 jb 0x5714
    DB 0FDh ; 00005707 std
    DB 0F3h,0A5h ; 00005708 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 0000570A cld
    DB 0FFh,024h,095h,038h,058h,000h,010h ; 0000570B jmp dword ptr [edx*4 + 0x10005838]
    DB 08Bh,0FFh ; 00005712 mov edi, edi
    DB 0F7h,0D9h ; 00005714 neg ecx
    DB 0FFh,024h,08Dh,0E8h,057h,000h,010h ; 00005716 jmp dword ptr [ecx*4 + 0x100057e8]
    DB 08Dh,049h,000h ; 0000571D lea ecx, [ecx]
    DB 08Bh,0C7h ; 00005720 mov eax, edi
    DB 0BAh,003h,000h,000h,000h ; 00005722 mov edx, 3
    DB 083h,0F9h,004h ; 00005727 cmp ecx, 4
    DB 072h,00Ch ; 0000572A jb 0x5738
    DB 083h,0E0h,003h ; 0000572C and eax, 3
    DB 02Bh,0C8h ; 0000572F sub ecx, eax
    DB 0FFh,024h,085h,03Ch,057h,000h,010h ; 00005731 jmp dword ptr [eax*4 + 0x1000573c]
    DB 0FFh,024h,08Dh,038h,058h,000h,010h ; 00005738 jmp dword ptr [ecx*4 + 0x10005838]
    DB 090h ; 0000573F nop
    DB 04Ch ; 00005740 dec esp
    DB 057h ; 00005741 push edi
    DB 000h,010h ; 00005742 add byte ptr [eax], dl
    DB 070h,057h ; 00005744 jo 0x579d
    DB 000h,010h ; 00005746 add byte ptr [eax], dl
    DB 098h ; 00005748 cwde
    DB 057h ; 00005749 push edi
    DB 000h,010h ; 0000574A add byte ptr [eax], dl
    DB 08Ah,046h,003h ; 0000574C mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 0000574F and edx, ecx
    DB 088h,047h,003h ; 00005751 mov byte ptr [edi + 3], al
    DB 083h,0EEh,001h ; 00005754 sub esi, 1
    DB 0C1h,0E9h,002h ; 00005757 shr ecx, 2
    DB 083h,0EFh,001h ; 0000575A sub edi, 1
    DB 083h,0F9h,008h ; 0000575D cmp ecx, 8
    DB 072h,0B2h ; 00005760 jb 0x5714
    DB 0FDh ; 00005762 std
    DB 0F3h,0A5h ; 00005763 rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 00005765 cld
    DB 0FFh,024h,095h,038h,058h,000h,010h ; 00005766 jmp dword ptr [edx*4 + 0x10005838]
    DB 08Dh,049h,000h ; 0000576D lea ecx, [ecx]
    DB 08Ah,046h,003h ; 00005770 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 00005773 and edx, ecx
    DB 088h,047h,003h ; 00005775 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00005778 mov al, byte ptr [esi + 2]
    DB 0C1h,0E9h,002h ; 0000577B shr ecx, 2
    DB 088h,047h,002h ; 0000577E mov byte ptr [edi + 2], al
    DB 083h,0EEh,002h ; 00005781 sub esi, 2
    DB 083h,0EFh,002h ; 00005784 sub edi, 2
    DB 083h,0F9h,008h ; 00005787 cmp ecx, 8
    DB 072h,088h ; 0000578A jb 0x5714
    DB 0FDh ; 0000578C std
    DB 0F3h,0A5h ; 0000578D rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 0000578F cld
    DB 0FFh,024h,095h,038h,058h,000h,010h ; 00005790 jmp dword ptr [edx*4 + 0x10005838]
    DB 090h ; 00005797 nop
    DB 08Ah,046h,003h ; 00005798 mov al, byte ptr [esi + 3]
    DB 023h,0D1h ; 0000579B and edx, ecx
    DB 088h,047h,003h ; 0000579D mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 000057A0 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 000057A3 mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 000057A6 mov al, byte ptr [esi + 1]
    DB 0C1h,0E9h,002h ; 000057A9 shr ecx, 2
    DB 088h,047h,001h ; 000057AC mov byte ptr [edi + 1], al
    DB 083h,0EEh,003h ; 000057AF sub esi, 3
    DB 083h,0EFh,003h ; 000057B2 sub edi, 3
    DB 083h,0F9h,008h ; 000057B5 cmp ecx, 8
    DB 00Fh,082h,056h,0FFh,0FFh,0FFh ; 000057B8 jb 0x5714
    DB 0FDh ; 000057BE std
    DB 0F3h,0A5h ; 000057BF rep movsd dword ptr es:[edi], dword ptr [esi]
    DB 0FCh ; 000057C1 cld
    DB 0FFh,024h,095h,038h,058h,000h,010h ; 000057C2 jmp dword ptr [edx*4 + 0x10005838]
    DB 08Dh,049h,000h ; 000057C9 lea ecx, [ecx]
    DB 0ECh ; 000057CC in al, dx
    DB 057h ; 000057CD push edi
    DB 000h,010h ; 000057CE add byte ptr [eax], dl
    DB 0F4h ; 000057D0 hlt
    DB 057h ; 000057D1 push edi
    DB 000h,010h ; 000057D2 add byte ptr [eax], dl
    DB 0FCh ; 000057D4 cld
    DB 057h ; 000057D5 push edi
    DB 000h,010h ; 000057D6 add byte ptr [eax], dl
    DB 004h,058h ; 000057D8 add al, 0x58
    DB 000h,010h ; 000057DA add byte ptr [eax], dl
    DB 00Ch,058h ; 000057DC or al, 0x58
    DB 000h,010h ; 000057DE add byte ptr [eax], dl
    DB 014h,058h ; 000057E0 adc al, 0x58
    DB 000h,010h ; 000057E2 add byte ptr [eax], dl
    DB 01Ch,058h ; 000057E4 sbb al, 0x58
    DB 000h,010h ; 000057E6 add byte ptr [eax], dl
    DB 02Fh ; 000057E8 das
    DB 058h ; 000057E9 pop eax
    DB 000h,010h ; 000057EA add byte ptr [eax], dl
    DB 08Bh,044h,08Eh,01Ch ; 000057EC mov eax, dword ptr [esi + ecx*4 + 0x1c]
    DB 089h,044h,08Fh,01Ch ; 000057F0 mov dword ptr [edi + ecx*4 + 0x1c], eax
    DB 08Bh,044h,08Eh,018h ; 000057F4 mov eax, dword ptr [esi + ecx*4 + 0x18]
    DB 089h,044h,08Fh,018h ; 000057F8 mov dword ptr [edi + ecx*4 + 0x18], eax
    DB 08Bh,044h,08Eh,014h ; 000057FC mov eax, dword ptr [esi + ecx*4 + 0x14]
    DB 089h,044h,08Fh,014h ; 00005800 mov dword ptr [edi + ecx*4 + 0x14], eax
    DB 08Bh,044h,08Eh,010h ; 00005804 mov eax, dword ptr [esi + ecx*4 + 0x10]
    DB 089h,044h,08Fh,010h ; 00005808 mov dword ptr [edi + ecx*4 + 0x10], eax
    DB 08Bh,044h,08Eh,00Ch ; 0000580C mov eax, dword ptr [esi + ecx*4 + 0xc]
    DB 089h,044h,08Fh,00Ch ; 00005810 mov dword ptr [edi + ecx*4 + 0xc], eax
    DB 08Bh,044h,08Eh,008h ; 00005814 mov eax, dword ptr [esi + ecx*4 + 8]
    DB 089h,044h,08Fh,008h ; 00005818 mov dword ptr [edi + ecx*4 + 8], eax
    DB 08Bh,044h,08Eh,004h ; 0000581C mov eax, dword ptr [esi + ecx*4 + 4]
    DB 089h,044h,08Fh,004h ; 00005820 mov dword ptr [edi + ecx*4 + 4], eax
    DB 08Dh,004h,08Dh,000h,000h,000h,000h ; 00005824 lea eax, [ecx*4]
    DB 003h,0F0h ; 0000582B add esi, eax
    DB 003h,0F8h ; 0000582D add edi, eax
    DB 0FFh,024h,095h,038h,058h,000h,010h ; 0000582F jmp dword ptr [edx*4 + 0x10005838]
    DB 08Bh,0FFh ; 00005836 mov edi, edi
    DB 048h ; 00005838 dec eax
    DB 058h ; 00005839 pop eax
    DB 000h,010h ; 0000583A add byte ptr [eax], dl
    DB 050h ; 0000583C push eax
    DB 058h ; 0000583D pop eax
    DB 000h,010h ; 0000583E add byte ptr [eax], dl
    DB 060h ; 00005840 pushal
    DB 058h ; 00005841 pop eax
    DB 000h,010h ; 00005842 add byte ptr [eax], dl
    DB 074h,058h ; 00005844 je 0x589e
    DB 000h,010h ; 00005846 add byte ptr [eax], dl
    DB 08Bh,045h,008h ; 00005848 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000584B pop esi
    DB 05Fh ; 0000584C pop edi
    DB 0C9h ; 0000584D leave
    DB 0C3h ; 0000584E ret
    DB 090h ; 0000584F nop
    DB 08Ah,046h,003h ; 00005850 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00005853 mov byte ptr [edi + 3], al
    DB 08Bh,045h,008h ; 00005856 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00005859 pop esi
    DB 05Fh ; 0000585A pop edi
    DB 0C9h ; 0000585B leave
    DB 0C3h ; 0000585C ret
    DB 08Dh,049h,000h ; 0000585D lea ecx, [ecx]
    DB 08Ah,046h,003h ; 00005860 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00005863 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 00005866 mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 00005869 mov byte ptr [edi + 2], al
    DB 08Bh,045h,008h ; 0000586C mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 0000586F pop esi
    DB 05Fh ; 00005870 pop edi
    DB 0C9h ; 00005871 leave
    DB 0C3h ; 00005872 ret
    DB 090h ; 00005873 nop
    DB 08Ah,046h,003h ; 00005874 mov al, byte ptr [esi + 3]
    DB 088h,047h,003h ; 00005877 mov byte ptr [edi + 3], al
    DB 08Ah,046h,002h ; 0000587A mov al, byte ptr [esi + 2]
    DB 088h,047h,002h ; 0000587D mov byte ptr [edi + 2], al
    DB 08Ah,046h,001h ; 00005880 mov al, byte ptr [esi + 1]
    DB 088h,047h,001h ; 00005883 mov byte ptr [edi + 1], al
    DB 08Bh,045h,008h ; 00005886 mov eax, dword ptr [ebp + 8]
    DB 05Eh ; 00005889 pop esi
    DB 05Fh ; 0000588A pop edi
    DB 0C9h ; 0000588B leave
    DB 0C3h ; 0000588C ret
    DB 055h ; 0000588D push ebp
    DB 08Bh,0ECh ; 0000588E mov ebp, esp
    DB 083h,0ECh,010h ; 00005890 sub esp, 0x10
    DB 0A1h,080h,095h,000h,010h ; 00005893 mov eax, dword ptr [0x10009580]
    DB 085h,0C0h ; 00005898 test eax, eax
    DB 074h,007h ; 0000589A je 0x58a3
    DB 03Dh,04Eh,0E6h,040h,0BBh ; 0000589C cmp eax, 0xbb40e64e
    DB 075h,04Eh ; 000058A1 jne 0x58f1
    DB 056h ; 000058A3 push esi
    DB 08Dh,045h,0F8h ; 000058A4 lea eax, [ebp - 8]
    DB 050h ; 000058A7 push eax
    DB 0FFh,015h,0F4h,070h,000h,010h ; 000058A8 call dword ptr [0x100070f4]
    DB 08Bh,075h,0FCh ; 000058AE mov esi, dword ptr [ebp - 4]
    DB 033h,075h,0F8h ; 000058B1 xor esi, dword ptr [ebp - 8]
    DB 0FFh,015h,0F0h,070h,000h,010h ; 000058B4 call dword ptr [0x100070f0]
    DB 033h,0F0h ; 000058BA xor esi, eax
    DB 0FFh,015h,018h,070h,000h,010h ; 000058BC call dword ptr [0x10007018]
    DB 033h,0F0h ; 000058C2 xor esi, eax
    DB 0FFh,015h,0ECh,070h,000h,010h ; 000058C4 call dword ptr [0x100070ec]
    DB 033h,0F0h ; 000058CA xor esi, eax
    DB 08Dh,045h,0F0h ; 000058CC lea eax, [ebp - 0x10]
    DB 050h ; 000058CF push eax
    DB 0FFh,015h,0E8h,070h,000h,010h ; 000058D0 call dword ptr [0x100070e8]
    DB 08Bh,045h,0F4h ; 000058D6 mov eax, dword ptr [ebp - 0xc]
    DB 033h,045h,0F0h ; 000058D9 xor eax, dword ptr [ebp - 0x10]
    DB 033h,0F0h ; 000058DC xor esi, eax
    DB 089h,035h,080h,095h,000h,010h ; 000058DE mov dword ptr [0x10009580], esi
    DB 075h,00Ah ; 000058E4 jne 0x58f0
    DB 0C7h,005h,080h,095h,000h,010h,04Eh,0E6h,040h,0BBh ; 000058E6 mov dword ptr [0x10009580], 0xbb40e64e
    DB 05Eh ; 000058F0 pop esi
    DB 0C9h ; 000058F1 leave
    DB 0C3h ; 000058F2 ret
    DB 068h,018h,001h,000h,000h ; 000058F3 push 0x118
    DB 068h,048h,081h,000h,010h ; 000058F8 push 0x10008148
    DB 0E8h,03Ah,0CCh,0FFh,0FFh ; 000058FD call 0x253c
    DB 0A1h,080h,095h,000h,010h ; 00005902 mov eax, dword ptr [0x10009580]
    DB 089h,045h,0E4h ; 00005907 mov dword ptr [ebp - 0x1c], eax
    DB 0A1h,0ECh,0A4h,000h,010h ; 0000590A mov eax, dword ptr [0x1000a4ec]
    DB 033h,0C9h ; 0000590F xor ecx, ecx
    DB 03Bh,0C1h ; 00005911 cmp eax, ecx
    DB 074h,01Fh ; 00005913 je 0x5934
    DB 089h,04Dh,0FCh ; 00005915 mov dword ptr [ebp - 4], ecx
    DB 0FFh,075h,00Ch ; 00005918 push dword ptr [ebp + 0xc]
    DB 0FFh,075h,008h ; 0000591B push dword ptr [ebp + 8]
    DB 0FFh,0D0h ; 0000591E call eax
    DB 059h ; 00005920 pop ecx
    DB 059h ; 00005921 pop ecx
    DB 083h,04Dh,0FCh,0FFh ; 00005922 or dword ptr [ebp - 4], 0xffffffff
    DB 0E9h,008h,001h,000h,000h ; 00005926 jmp 0x5a33
    DB 033h,0C0h ; 0000592B xor eax, eax
    DB 040h ; 0000592D inc eax
    DB 0C3h ; 0000592E ret
    DB 08Bh,065h,0E8h ; 0000592F mov esp, dword ptr [ebp - 0x18]
    DB 0EBh,0EEh ; 00005932 jmp 0x5922
    DB 08Bh,045h,008h ; 00005934 mov eax, dword ptr [ebp + 8]
    DB 048h ; 00005937 dec eax
    DB 074h,016h ; 00005938 je 0x5950
    DB 0BFh,024h,081h,000h,010h ; 0000593A mov edi, 0x10008124
    DB 0C7h,085h,0D8h,0FEh,0FFh,0FFh,070h,080h,000h,010h ; 0000593F mov dword ptr [ebp - 0x128], 0x10008070
    DB 0BEh,0D4h,000h,000h,000h ; 00005949 mov esi, 0xd4
    DB 0EBh,014h ; 0000594E jmp 0x5964
    DB 0BFh,050h,080h,000h,010h ; 00005950 mov edi, 0x10008050
    DB 0C7h,085h,0D8h,0FEh,0FFh,0FFh,0B0h,07Fh,000h,010h ; 00005955 mov dword ptr [ebp - 0x128], 0x10007fb0
    DB 0BEh,0B9h,000h,000h,000h ; 0000595F mov esi, 0xb9
    DB 088h,04Dh,0E0h ; 00005964 mov byte ptr [ebp - 0x20], cl
    DB 068h,004h,001h,000h,000h ; 00005967 push 0x104
    DB 08Dh,085h,0DCh,0FEh,0FFh,0FFh ; 0000596C lea eax, [ebp - 0x124]
    DB 050h ; 00005972 push eax
    DB 051h ; 00005973 push ecx
    DB 0FFh,015h,004h,070h,000h,010h ; 00005974 call dword ptr [0x10007004]
    DB 085h,0C0h ; 0000597A test eax, eax
    DB 075h,013h ; 0000597C jne 0x5991
    DB 068h,07Ch,076h,000h,010h ; 0000597E push 0x1000767c
    DB 08Dh,085h,0DCh,0FEh,0FFh,0FFh ; 00005983 lea eax, [ebp - 0x124]
    DB 050h ; 00005989 push eax
    DB 0E8h,0E1h,0E4h,0FFh,0FFh ; 0000598A call 0x3e70
    DB 059h ; 0000598F pop ecx
    DB 059h ; 00005990 pop ecx
    DB 08Dh,09Dh,0DCh,0FEh,0FFh,0FFh ; 00005991 lea ebx, [ebp - 0x124]
    DB 08Bh,0C3h ; 00005997 mov eax, ebx
    DB 050h ; 00005999 push eax
    DB 0E8h,0D1h,0E5h,0FFh,0FFh ; 0000599A call 0x3f70
    DB 059h ; 0000599F pop ecx
    DB 083h,0C0h,00Bh ; 000059A0 add eax, 0xb
    DB 083h,0F8h,03Ch ; 000059A3 cmp eax, 0x3c
    DB 076h,025h ; 000059A6 jbe 0x59cd
    DB 08Bh,0C3h ; 000059A8 mov eax, ebx
    DB 050h ; 000059AA push eax
    DB 0E8h,0C0h,0E5h,0FFh,0FFh ; 000059AB call 0x3f70
    DB 08Bh,0D8h ; 000059B0 mov ebx, eax
    DB 08Dh,085h,0DCh,0FEh,0FFh,0FFh ; 000059B2 lea eax, [ebp - 0x124]
    DB 083h,0E8h,031h ; 000059B8 sub eax, 0x31
    DB 003h,0D8h ; 000059BB add ebx, eax
    DB 06Ah,003h ; 000059BD push 3
    DB 068h,078h,076h,000h,010h ; 000059BF push 0x10007678
    DB 053h ; 000059C4 push ebx
    DB 0E8h,086h,0EDh,0FFh,0FFh ; 000059C5 call 0x4750
    DB 083h,0C4h,010h ; 000059CA add esp, 0x10
    DB 053h ; 000059CD push ebx
    DB 0E8h,09Dh,0E5h,0FFh,0FFh ; 000059CE call 0x3f70
    DB 059h ; 000059D3 pop ecx
    DB 08Dh,044h,030h,00Ch ; 000059D4 lea eax, [eax + esi + 0xc]
    DB 083h,0C0h,003h ; 000059D8 add eax, 3
    DB 083h,0E0h,0FCh ; 000059DB and eax, 0xfffffffc
    DB 0E8h,09Dh,0C9h,0FFh,0FFh ; 000059DE call 0x2380
    DB 089h,065h,0E8h ; 000059E3 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0F4h ; 000059E6 mov esi, esp
    DB 057h ; 000059E8 push edi
    DB 056h ; 000059E9 push esi
    DB 0E8h,081h,0E4h,0FFh,0FFh ; 000059EA call 0x3e70
    DB 0BFh,058h,076h,000h,010h ; 000059EF mov edi, 0x10007658
    DB 057h ; 000059F4 push edi
    DB 056h ; 000059F5 push esi
    DB 0E8h,085h,0E4h,0FFh,0FFh ; 000059F6 call 0x3e80
    DB 068h,0A4h,07Fh,000h,010h ; 000059FB push 0x10007fa4
    DB 056h ; 00005A00 push esi
    DB 0E8h,07Ah,0E4h,0FFh,0FFh ; 00005A01 call 0x3e80
    DB 053h ; 00005A06 push ebx
    DB 056h ; 00005A07 push esi
    DB 0E8h,073h,0E4h,0FFh,0FFh ; 00005A08 call 0x3e80
    DB 057h ; 00005A0D push edi
    DB 056h ; 00005A0E push esi
    DB 0E8h,06Ch,0E4h,0FFh,0FFh ; 00005A0F call 0x3e80
    DB 0FFh,0B5h,0D8h,0FEh,0FFh,0FFh ; 00005A14 push dword ptr [ebp - 0x128]
    DB 056h ; 00005A1A push esi
    DB 0E8h,060h,0E4h,0FFh,0FFh ; 00005A1B call 0x3e80
    DB 068h,010h,020h,001h,000h ; 00005A20 push 0x12010
    DB 068h,030h,076h,000h,010h ; 00005A25 push 0x10007630
    DB 056h ; 00005A2A push esi
    DB 0E8h,027h,0ECh,0FFh,0FFh ; 00005A2B call 0x4657
    DB 083h,0C4h,03Ch ; 00005A30 add esp, 0x3c
    DB 06Ah,003h ; 00005A33 push 3
    DB 0E8h,030h,0BDh,0FFh,0FFh ; 00005A35 call 0x176a
    DB 0CCh ; 00005A3A int3
    DB 0CCh ; 00005A3B int3
    DB 0CCh ; 00005A3C int3
    DB 0CCh ; 00005A3D int3
    DB 0CCh ; 00005A3E int3
    DB 0CCh ; 00005A3F int3
    DB 055h ; 00005A40 push ebp
    DB 08Bh,0ECh ; 00005A41 mov ebp, esp
    DB 057h ; 00005A43 push edi
    DB 056h ; 00005A44 push esi
    DB 053h ; 00005A45 push ebx
    DB 08Bh,075h,00Ch ; 00005A46 mov esi, dword ptr [ebp + 0xc]
    DB 08Bh,07Dh,008h ; 00005A49 mov edi, dword ptr [ebp + 8]
    DB 0B0h,0FFh ; 00005A4C mov al, 0xff
    DB 08Bh,0FFh ; 00005A4E mov edi, edi
    DB 00Ah,0C0h ; 00005A50 or al, al
    DB 074h,032h ; 00005A52 je 0x5a86
    DB 08Ah,006h ; 00005A54 mov al, byte ptr [esi]
    DB 083h,0C6h,001h ; 00005A56 add esi, 1
    DB 08Ah,027h ; 00005A59 mov ah, byte ptr [edi]
    DB 083h,0C7h,001h ; 00005A5B add edi, 1
    DB 038h,0C4h ; 00005A5E cmp ah, al
    DB 074h,0EEh ; 00005A60 je 0x5a50
    DB 02Ch,041h ; 00005A62 sub al, 0x41
    DB 03Ch,01Ah ; 00005A64 cmp al, 0x1a
    DB 01Ah,0C9h ; 00005A66 sbb cl, cl
    DB 080h,0E1h,020h ; 00005A68 and cl, 0x20
    DB 002h,0C1h ; 00005A6B add al, cl
    DB 004h,041h ; 00005A6D add al, 0x41
    DB 086h,0E0h ; 00005A6F xchg al, ah
    DB 02Ch,041h ; 00005A71 sub al, 0x41
    DB 03Ch,01Ah ; 00005A73 cmp al, 0x1a
    DB 01Ah,0C9h ; 00005A75 sbb cl, cl
    DB 080h,0E1h,020h ; 00005A77 and cl, 0x20
    DB 002h,0C1h ; 00005A7A add al, cl
    DB 004h,041h ; 00005A7C add al, 0x41
    DB 038h,0E0h ; 00005A7E cmp al, ah
    DB 074h,0CEh ; 00005A80 je 0x5a50
    DB 01Ah,0C0h ; 00005A82 sbb al, al
    DB 01Ch,0FFh ; 00005A84 sbb al, 0xff
    DB 00Fh,0BEh,0C0h ; 00005A86 movsx eax, al
    DB 05Bh ; 00005A89 pop ebx
    DB 05Eh ; 00005A8A pop esi
    DB 05Fh ; 00005A8B pop edi
    DB 0C9h ; 00005A8C leave
    DB 0C3h ; 00005A8D ret
    DB 055h ; 00005A8E push ebp
    DB 08Bh,0ECh ; 00005A8F mov ebp, esp
    DB 083h,0ECh,04Ch ; 00005A91 sub esp, 0x4c
    DB 053h ; 00005A94 push ebx
    DB 056h ; 00005A95 push esi
    DB 057h ; 00005A96 push edi
    DB 06Ah,004h ; 00005A97 push 4
    DB 058h ; 00005A99 pop eax
    DB 0E8h,0E1h,0C8h,0FFh,0FFh ; 00005A9A call 0x2380
    DB 08Bh,0F4h ; 00005A9F mov esi, esp
    DB 06Ah,01Ch ; 00005AA1 push 0x1c
    DB 08Dh,045h,0D8h ; 00005AA3 lea eax, [ebp - 0x28]
    DB 050h ; 00005AA6 push eax
    DB 056h ; 00005AA7 push esi
    DB 0FFh,015h,0C4h,070h,000h,010h ; 00005AA8 call dword ptr [0x100070c4]
    DB 085h,0C0h ; 00005AAE test eax, eax
    DB 074h,077h ; 00005AB0 je 0x5b29
    DB 08Bh,05Dh,0DCh ; 00005AB2 mov ebx, dword ptr [ebp - 0x24]
    DB 08Dh,045h,0B4h ; 00005AB5 lea eax, [ebp - 0x4c]
    DB 050h ; 00005AB8 push eax
    DB 0FFh,015h,01Ch,070h,000h,010h ; 00005AB9 call dword ptr [0x1000701c]
    DB 08Bh,04Dh,0B8h ; 00005ABF mov ecx, dword ptr [ebp - 0x48]
    DB 0A1h,038h,0A1h,000h,010h ; 00005AC2 mov eax, dword ptr [0x1000a138]
    DB 08Dh,079h,0FFh ; 00005AC7 lea edi, [ecx - 1]
    DB 0F7h,0D7h ; 00005ACA not edi
    DB 023h,0FEh ; 00005ACC and edi, esi
    DB 02Bh,0F9h ; 00005ACE sub edi, ecx
    DB 08Bh,0F0h ; 00005AD0 mov esi, eax
    DB 04Eh ; 00005AD2 dec esi
    DB 0F7h,0DEh ; 00005AD3 neg esi
    DB 01Bh,0F6h ; 00005AD5 sbb esi, esi
    DB 083h,0E6h,0F1h ; 00005AD7 and esi, 0xfffffff1
    DB 083h,0C6h,011h ; 00005ADA add esi, 0x11
    DB 00Fh,0AFh,0F1h ; 00005ADD imul esi, ecx
    DB 003h,0F3h ; 00005AE0 add esi, ebx
    DB 03Bh,0FEh ; 00005AE2 cmp edi, esi
    DB 089h,04Dh,0F8h ; 00005AE4 mov dword ptr [ebp - 8], ecx
    DB 072h,040h ; 00005AE7 jb 0x5b29
    DB 083h,0F8h,001h ; 00005AE9 cmp eax, 1
    DB 074h,05Ch ; 00005AEC je 0x5b4a
    DB 089h,05Dh,0FCh ; 00005AEE mov dword ptr [ebp - 4], ebx
    DB 0BBh,000h,010h,000h,000h ; 00005AF1 mov ebx, 0x1000
    DB 06Ah,01Ch ; 00005AF6 push 0x1c
    DB 08Dh,045h,0D8h ; 00005AF8 lea eax, [ebp - 0x28]
    DB 050h ; 00005AFB push eax
    DB 0FFh,075h,0FCh ; 00005AFC push dword ptr [ebp - 4]
    DB 0FFh,015h,0C4h,070h,000h,010h ; 00005AFF call dword ptr [0x100070c4]
    DB 085h,0C0h ; 00005B05 test eax, eax
    DB 074h,020h ; 00005B07 je 0x5b29
    DB 08Bh,045h,0E4h ; 00005B09 mov eax, dword ptr [ebp - 0x1c]
    DB 001h,045h,0FCh ; 00005B0C add dword ptr [ebp - 4], eax
    DB 085h,05Dh,0E8h ; 00005B0F test dword ptr [ebp - 0x18], ebx
    DB 074h,0E2h ; 00005B12 je 0x5af6
    DB 0F6h,045h,0EDh,001h ; 00005B14 test byte ptr [ebp - 0x13], 1
    DB 08Bh,045h,0D8h ; 00005B18 mov eax, dword ptr [ebp - 0x28]
    DB 089h,045h,0FCh ; 00005B1B mov dword ptr [ebp - 4], eax
    DB 074h,005h ; 00005B1E je 0x5b25
    DB 033h,0C0h ; 00005B20 xor eax, eax
    DB 040h ; 00005B22 inc eax
    DB 0EBh,044h ; 00005B23 jmp 0x5b69
    DB 03Bh,0F8h ; 00005B25 cmp edi, eax
    DB 073h,004h ; 00005B27 jae 0x5b2d
    DB 033h,0C0h ; 00005B29 xor eax, eax
    DB 0EBh,03Ch ; 00005B2B jmp 0x5b69
    DB 03Bh,0C6h ; 00005B2D cmp eax, esi
    DB 073h,003h ; 00005B2F jae 0x5b34
    DB 089h,075h,0FCh ; 00005B31 mov dword ptr [ebp - 4], esi
    DB 06Ah,004h ; 00005B34 push 4
    DB 053h ; 00005B36 push ebx
    DB 0FFh,075h,0F8h ; 00005B37 push dword ptr [ebp - 8]
    DB 0FFh,075h,0FCh ; 00005B3A push dword ptr [ebp - 4]
    DB 0FFh,015h,0B0h,070h,000h,010h ; 00005B3D call dword ptr [0x100070b0]
    DB 0A1h,038h,0A1h,000h,010h ; 00005B43 mov eax, dword ptr [0x1000a138]
    DB 0EBh,003h ; 00005B48 jmp 0x5b4d
    DB 089h,07Dh,0FCh ; 00005B4A mov dword ptr [ebp - 4], edi
    DB 048h ; 00005B4D dec eax
    DB 0F7h,0D8h ; 00005B4E neg eax
    DB 01Bh,0C0h ; 00005B50 sbb eax, eax
    DB 025h,003h,001h,000h,000h ; 00005B52 and eax, 0x103
    DB 08Dh,04Dh,0F4h ; 00005B57 lea ecx, [ebp - 0xc]
    DB 051h ; 00005B5A push ecx
    DB 040h ; 00005B5B inc eax
    DB 050h ; 00005B5C push eax
    DB 0FFh,075h,0F8h ; 00005B5D push dword ptr [ebp - 8]
    DB 0FFh,075h,0FCh ; 00005B60 push dword ptr [ebp - 4]
    DB 0FFh,015h,020h,070h,000h,010h ; 00005B63 call dword ptr [0x10007020]
    DB 08Dh,065h,0A8h ; 00005B69 lea esp, [ebp - 0x58]
    DB 05Fh ; 00005B6C pop edi
    DB 05Eh ; 00005B6D pop esi
    DB 05Bh ; 00005B6E pop ebx
    DB 0C9h ; 00005B6F leave
    DB 0C3h ; 00005B70 ret
    DB 056h ; 00005B71 push esi
    DB 057h ; 00005B72 push edi
    DB 0E8h,04Bh,0BCh,0FFh,0FFh ; 00005B73 call 0x17c3
    DB 08Bh,078h,064h ; 00005B78 mov edi, dword ptr [eax + 0x64]
    DB 03Bh,03Dh,03Ch,093h,000h,010h ; 00005B7B cmp edi, dword ptr [0x1000933c]
    DB 074h,007h ; 00005B81 je 0x5b8a
    DB 0E8h,0C0h,0D0h,0FFh,0FFh ; 00005B83 call 0x2c48
    DB 08Bh,0F8h ; 00005B88 mov edi, eax
    DB 08Bh,074h,024h,00Ch ; 00005B8A mov esi, dword ptr [esp + 0xc]
    DB 083h,07Fh,028h,001h ; 00005B8E cmp dword ptr [edi + 0x28], 1
    DB 00Fh,0B6h,006h ; 00005B92 movzx eax, byte ptr [esi]
    DB 07Eh,00Eh ; 00005B95 jle 0x5ba5
    DB 06Ah,008h ; 00005B97 push 8
    DB 050h ; 00005B99 push eax
    DB 057h ; 00005B9A push edi
    DB 0E8h,065h,002h,000h,000h ; 00005B9B call 0x5e05
    DB 083h,0C4h,00Ch ; 00005BA0 add esp, 0xc
    DB 0EBh,00Ah ; 00005BA3 jmp 0x5baf
    DB 08Bh,04Fh,048h ; 00005BA5 mov ecx, dword ptr [edi + 0x48]
    DB 00Fh,0B6h,004h,041h ; 00005BA8 movzx eax, byte ptr [ecx + eax*2]
    DB 083h,0E0h,008h ; 00005BAC and eax, 8
    DB 085h,0C0h ; 00005BAF test eax, eax
    DB 074h,003h ; 00005BB1 je 0x5bb6
    DB 046h ; 00005BB3 inc esi
    DB 0EBh,0D8h ; 00005BB4 jmp 0x5b8e
    DB 00Fh,0B6h,00Eh ; 00005BB6 movzx ecx, byte ptr [esi]
    DB 046h ; 00005BB9 inc esi
    DB 083h,0F9h,02Dh ; 00005BBA cmp ecx, 0x2d
    DB 08Bh,0D1h ; 00005BBD mov edx, ecx
    DB 074h,005h ; 00005BBF je 0x5bc6
    DB 083h,0F9h,02Bh ; 00005BC1 cmp ecx, 0x2b
    DB 075h,004h ; 00005BC4 jne 0x5bca
    DB 00Fh,0B6h,00Eh ; 00005BC6 movzx ecx, byte ptr [esi]
    DB 046h ; 00005BC9 inc esi
    DB 033h,0C0h ; 00005BCA xor eax, eax
    DB 083h,0F9h,030h ; 00005BCC cmp ecx, 0x30
    DB 07Ch,00Ah ; 00005BCF jl 0x5bdb
    DB 083h,0F9h,039h ; 00005BD1 cmp ecx, 0x39
    DB 07Fh,005h ; 00005BD4 jg 0x5bdb
    DB 083h,0E9h,030h ; 00005BD6 sub ecx, 0x30
    DB 0EBh,003h ; 00005BD9 jmp 0x5bde
    DB 083h,0C9h,0FFh ; 00005BDB or ecx, 0xffffffff
    DB 083h,0F9h,0FFh ; 00005BDE cmp ecx, -1
    DB 074h,00Ch ; 00005BE1 je 0x5bef
    DB 08Dh,004h,080h ; 00005BE3 lea eax, [eax + eax*4]
    DB 08Dh,004h,041h ; 00005BE6 lea eax, [ecx + eax*2]
    DB 00Fh,0B6h,00Eh ; 00005BE9 movzx ecx, byte ptr [esi]
    DB 046h ; 00005BEC inc esi
    DB 0EBh,0DDh ; 00005BED jmp 0x5bcc
    DB 083h,0FAh,02Dh ; 00005BEF cmp edx, 0x2d
    DB 05Fh ; 00005BF2 pop edi
    DB 05Eh ; 00005BF3 pop esi
    DB 075h,002h ; 00005BF4 jne 0x5bf8
    DB 0F7h,0D8h ; 00005BF6 neg eax
    DB 0C3h ; 00005BF8 ret
    DB 055h ; 00005BF9 push ebp
    DB 08Bh,0ECh ; 00005BFA mov ebp, esp
    DB 083h,0ECh,00Ch ; 00005BFC sub esp, 0xc
    DB 0A1h,080h,095h,000h,010h ; 00005BFF mov eax, dword ptr [0x10009580]
    DB 06Ah,006h ; 00005C04 push 6
    DB 089h,045h,0FCh ; 00005C06 mov dword ptr [ebp - 4], eax
    DB 08Dh,045h,0F4h ; 00005C09 lea eax, [ebp - 0xc]
    DB 050h ; 00005C0C push eax
    DB 068h,004h,010h,000h,000h ; 00005C0D push 0x1004
    DB 0FFh,075h,008h ; 00005C12 push dword ptr [ebp + 8]
    DB 0C6h,045h,0FAh,000h ; 00005C15 mov byte ptr [ebp - 6], 0
    DB 0FFh,015h,0D0h,070h,000h,010h ; 00005C19 call dword ptr [0x100070d0]
    DB 085h,0C0h ; 00005C1F test eax, eax
    DB 075h,005h ; 00005C21 jne 0x5c28
    DB 083h,0C8h,0FFh ; 00005C23 or eax, 0xffffffff
    DB 0EBh,00Ah ; 00005C26 jmp 0x5c32
    DB 08Dh,045h,0F4h ; 00005C28 lea eax, [ebp - 0xc]
    DB 050h ; 00005C2B push eax
    DB 0E8h,040h,0FFh,0FFh,0FFh ; 00005C2C call 0x5b71
    DB 059h ; 00005C31 pop ecx
    DB 08Bh,04Dh,0FCh ; 00005C32 mov ecx, dword ptr [ebp - 4]
    DB 0E8h,06Bh,0ECh,0FFh,0FFh ; 00005C35 call 0x48a5
    DB 0C9h ; 00005C3A leave
    DB 0C3h ; 00005C3B ret
    DB 06Ah,038h ; 00005C3C push 0x38
    DB 068h,098h,081h,000h,010h ; 00005C3E push 0x10008198
    DB 0E8h,0F4h,0C8h,0FFh,0FFh ; 00005C43 call 0x253c
    DB 0A1h,080h,095h,000h,010h ; 00005C48 mov eax, dword ptr [0x10009580]
    DB 089h,045h,0E4h ; 00005C4D mov dword ptr [ebp - 0x1c], eax
    DB 033h,0FFh ; 00005C50 xor edi, edi
    DB 089h,07Dh,0CCh ; 00005C52 mov dword ptr [ebp - 0x34], edi
    DB 089h,07Dh,0BCh ; 00005C55 mov dword ptr [ebp - 0x44], edi
    DB 08Bh,045h,014h ; 00005C58 mov eax, dword ptr [ebp + 0x14]
    DB 08Bh,018h ; 00005C5B mov ebx, dword ptr [eax]
    DB 089h,05Dh,0C0h ; 00005C5D mov dword ptr [ebp - 0x40], ebx
    DB 089h,07Dh,0C4h ; 00005C60 mov dword ptr [ebp - 0x3c], edi
    DB 08Bh,045h,008h ; 00005C63 mov eax, dword ptr [ebp + 8]
    DB 03Bh,045h,00Ch ; 00005C66 cmp eax, dword ptr [ebp + 0xc]
    DB 00Fh,084h,073h,001h,000h,000h ; 00005C69 je 0x5de2
    DB 08Dh,04Dh,0D0h ; 00005C6F lea ecx, [ebp - 0x30]
    DB 051h ; 00005C72 push ecx
    DB 050h ; 00005C73 push eax
    DB 08Bh,035h,0ACh,070h,000h,010h ; 00005C74 mov esi, dword ptr [0x100070ac]
    DB 0FFh,0D6h ; 00005C7A call esi
    DB 085h,0C0h ; 00005C7C test eax, eax
    DB 074h,020h ; 00005C7E je 0x5ca0
    DB 083h,07Dh,0D0h,001h ; 00005C80 cmp dword ptr [ebp - 0x30], 1
    DB 075h,01Ah ; 00005C84 jne 0x5ca0
    DB 08Dh,045h,0D0h ; 00005C86 lea eax, [ebp - 0x30]
    DB 050h ; 00005C89 push eax
    DB 0FFh,075h,00Ch ; 00005C8A push dword ptr [ebp + 0xc]
    DB 0FFh,0D6h ; 00005C8D call esi
    DB 085h,0C0h ; 00005C8F test eax, eax
    DB 074h,00Dh ; 00005C91 je 0x5ca0
    DB 083h,07Dh,0D0h,001h ; 00005C93 cmp dword ptr [ebp - 0x30], 1
    DB 075h,007h ; 00005C97 jne 0x5ca0
    DB 0C7h,045h,0C4h,001h,000h,000h,000h ; 00005C99 mov dword ptr [ebp - 0x3c], 1
    DB 039h,07Dh,0C4h ; 00005CA0 cmp dword ptr [ebp - 0x3c], edi
    DB 074h,01Ah ; 00005CA3 je 0x5cbf
    DB 083h,0FBh,0FFh ; 00005CA5 cmp ebx, -1
    DB 074h,004h ; 00005CA8 je 0x5cae
    DB 08Bh,0F3h ; 00005CAA mov esi, ebx
    DB 0EBh,00Ch ; 00005CAC jmp 0x5cba
    DB 0FFh,075h,010h ; 00005CAE push dword ptr [ebp + 0x10]
    DB 0E8h,0BAh,0E2h,0FFh,0FFh ; 00005CB1 call 0x3f70
    DB 059h ; 00005CB6 pop ecx
    DB 08Bh,0F0h ; 00005CB7 mov esi, eax
    DB 046h ; 00005CB9 inc esi
    DB 089h,075h,0C8h ; 00005CBA mov dword ptr [ebp - 0x38], esi
    DB 0EBh,003h ; 00005CBD jmp 0x5cc2
    DB 08Bh,075h,0C8h ; 00005CBF mov esi, dword ptr [ebp - 0x38]
    DB 039h,07Dh,0C4h ; 00005CC2 cmp dword ptr [ebp - 0x3c], edi
    DB 075h,01Ah ; 00005CC5 jne 0x5ce1
    DB 057h ; 00005CC7 push edi
    DB 057h ; 00005CC8 push edi
    DB 053h ; 00005CC9 push ebx
    DB 0FFh,075h,010h ; 00005CCA push dword ptr [ebp + 0x10]
    DB 06Ah,001h ; 00005CCD push 1
    DB 0FFh,075h,008h ; 00005CCF push dword ptr [ebp + 8]
    DB 0FFh,015h,0D8h,070h,000h,010h ; 00005CD2 call dword ptr [0x100070d8]
    DB 08Bh,0F0h ; 00005CD8 mov esi, eax
    DB 089h,075h,0C8h ; 00005CDA mov dword ptr [ebp - 0x38], esi
    DB 03Bh,0F7h ; 00005CDD cmp esi, edi
    DB 074h,058h ; 00005CDF je 0x5d39
    DB 089h,07Dh,0FCh ; 00005CE1 mov dword ptr [ebp - 4], edi
    DB 08Dh,004h,036h ; 00005CE4 lea eax, [esi + esi]
    DB 083h,0C0h,003h ; 00005CE7 add eax, 3
    DB 083h,0E0h,0FCh ; 00005CEA and eax, 0xfffffffc
    DB 0E8h,08Eh,0C6h,0FFh,0FFh ; 00005CED call 0x2380
    DB 089h,065h,0E8h ; 00005CF2 mov dword ptr [ebp - 0x18], esp
    DB 08Bh,0DCh ; 00005CF5 mov ebx, esp
    DB 089h,05Dh,0B8h ; 00005CF7 mov dword ptr [ebp - 0x48], ebx
    DB 08Dh,004h,036h ; 00005CFA lea eax, [esi + esi]
    DB 050h ; 00005CFD push eax
    DB 057h ; 00005CFE push edi
    DB 053h ; 00005CFF push ebx
    DB 0E8h,0ABh,0DFh,0FFh,0FFh ; 00005D00 call 0x3cb0
    DB 083h,0C4h,00Ch ; 00005D05 add esp, 0xc
    DB 083h,04Dh,0FCh,0FFh ; 00005D08 or dword ptr [ebp - 4], 0xffffffff
    DB 0EBh,017h ; 00005D0C jmp 0x5d25
    DB 033h,0C0h ; 00005D0E xor eax, eax
    DB 040h ; 00005D10 inc eax
    DB 0C3h ; 00005D11 ret
    DB 08Bh,065h,0E8h ; 00005D12 mov esp, dword ptr [ebp - 0x18]
    DB 0E8h,074h,0FDh,0FFh,0FFh ; 00005D15 call 0x5a8e
    DB 033h,0FFh ; 00005D1A xor edi, edi
    DB 033h,0DBh ; 00005D1C xor ebx, ebx
    DB 083h,04Dh,0FCh,0FFh ; 00005D1E or dword ptr [ebp - 4], 0xffffffff
    DB 08Bh,075h,0C8h ; 00005D22 mov esi, dword ptr [ebp - 0x38]
    DB 03Bh,0DFh ; 00005D25 cmp ebx, edi
    DB 075h,01Eh ; 00005D27 jne 0x5d47
    DB 056h ; 00005D29 push esi
    DB 06Ah,002h ; 00005D2A push 2
    DB 0E8h,0D9h,0BDh,0FFh,0FFh ; 00005D2C call 0x1b0a
    DB 059h ; 00005D31 pop ecx
    DB 059h ; 00005D32 pop ecx
    DB 08Bh,0D8h ; 00005D33 mov ebx, eax
    DB 03Bh,0DFh ; 00005D35 cmp ebx, edi
    DB 075h,007h ; 00005D37 jne 0x5d40
    DB 033h,0C0h ; 00005D39 xor eax, eax
    DB 0E9h,0B4h,000h,000h,000h ; 00005D3B jmp 0x5df4
    DB 0C7h,045h,0BCh,001h,000h,000h,000h ; 00005D40 mov dword ptr [ebp - 0x44], 1
    DB 056h ; 00005D47 push esi
    DB 053h ; 00005D48 push ebx
    DB 0FFh,075h,0C0h ; 00005D49 push dword ptr [ebp - 0x40]
    DB 0FFh,075h,010h ; 00005D4C push dword ptr [ebp + 0x10]
    DB 06Ah,001h ; 00005D4F push 1
    DB 0FFh,075h,008h ; 00005D51 push dword ptr [ebp + 8]
    DB 0FFh,015h,0D8h,070h,000h,010h ; 00005D54 call dword ptr [0x100070d8]
    DB 085h,0C0h ; 00005D5A test eax, eax
    DB 00Fh,084h,083h,000h,000h,000h ; 00005D5C je 0x5de5
    DB 039h,07Dh,018h ; 00005D62 cmp dword ptr [ebp + 0x18], edi
    DB 074h,020h ; 00005D65 je 0x5d87
    DB 057h ; 00005D67 push edi
    DB 057h ; 00005D68 push edi
    DB 0FFh,075h,01Ch ; 00005D69 push dword ptr [ebp + 0x1c]
    DB 0FFh,075h,018h ; 00005D6C push dword ptr [ebp + 0x18]
    DB 056h ; 00005D6F push esi
    DB 053h ; 00005D70 push ebx
    DB 057h ; 00005D71 push edi
    DB 0FFh,075h,00Ch ; 00005D72 push dword ptr [ebp + 0xc]
    DB 0FFh,015h,080h,070h,000h,010h ; 00005D75 call dword ptr [0x10007080]
    DB 085h,0C0h ; 00005D7B test eax, eax
    DB 074h,066h ; 00005D7D je 0x5de5
    DB 08Bh,045h,018h ; 00005D7F mov eax, dword ptr [ebp + 0x18]
    DB 089h,045h,0CCh ; 00005D82 mov dword ptr [ebp - 0x34], eax
    DB 0EBh,05Eh ; 00005D85 jmp 0x5de5
    DB 039h,07Dh,0C4h ; 00005D87 cmp dword ptr [ebp - 0x3c], edi
    DB 075h,016h ; 00005D8A jne 0x5da2
    DB 057h ; 00005D8C push edi
    DB 057h ; 00005D8D push edi
    DB 057h ; 00005D8E push edi
    DB 057h ; 00005D8F push edi
    DB 056h ; 00005D90 push esi
    DB 053h ; 00005D91 push ebx
    DB 057h ; 00005D92 push edi
    DB 0FFh,075h,00Ch ; 00005D93 push dword ptr [ebp + 0xc]
    DB 0FFh,015h,080h,070h,000h,010h ; 00005D96 call dword ptr [0x10007080]
    DB 08Bh,0F0h ; 00005D9C mov esi, eax
    DB 03Bh,0F7h ; 00005D9E cmp esi, edi
    DB 074h,043h ; 00005DA0 je 0x5de5
    DB 056h ; 00005DA2 push esi
    DB 06Ah,001h ; 00005DA3 push 1
    DB 0E8h,060h,0BDh,0FFh,0FFh ; 00005DA5 call 0x1b0a
    DB 059h ; 00005DAA pop ecx
    DB 059h ; 00005DAB pop ecx
    DB 089h,045h,0CCh ; 00005DAC mov dword ptr [ebp - 0x34], eax
    DB 03Bh,0C7h ; 00005DAF cmp eax, edi
    DB 074h,032h ; 00005DB1 je 0x5de5
    DB 057h ; 00005DB3 push edi
    DB 057h ; 00005DB4 push edi
    DB 056h ; 00005DB5 push esi
    DB 050h ; 00005DB6 push eax
    DB 056h ; 00005DB7 push esi
    DB 053h ; 00005DB8 push ebx
    DB 057h ; 00005DB9 push edi
    DB 0FFh,075h,00Ch ; 00005DBA push dword ptr [ebp + 0xc]
    DB 0FFh,015h,080h,070h,000h,010h ; 00005DBD call dword ptr [0x10007080]
    DB 03Bh,0C7h ; 00005DC3 cmp eax, edi
    DB 075h,00Eh ; 00005DC5 jne 0x5dd5
    DB 0FFh,075h,0CCh ; 00005DC7 push dword ptr [ebp - 0x34]
    DB 0E8h,0CAh,0BCh,0FFh,0FFh ; 00005DCA call 0x1a99
    DB 059h ; 00005DCF pop ecx
    DB 089h,07Dh,0CCh ; 00005DD0 mov dword ptr [ebp - 0x34], edi
    DB 0EBh,010h ; 00005DD3 jmp 0x5de5
    DB 083h,07Dh,0C0h,0FFh ; 00005DD5 cmp dword ptr [ebp - 0x40], -1
    DB 074h,00Ah ; 00005DD9 je 0x5de5
    DB 08Bh,04Dh,014h ; 00005DDB mov ecx, dword ptr [ebp + 0x14]
    DB 089h,001h ; 00005DDE mov dword ptr [ecx], eax
    DB 0EBh,003h ; 00005DE0 jmp 0x5de5
    DB 08Bh,05Dh,0B8h ; 00005DE2 mov ebx, dword ptr [ebp - 0x48]
    DB 039h,07Dh,0BCh ; 00005DE5 cmp dword ptr [ebp - 0x44], edi
    DB 074h,007h ; 00005DE8 je 0x5df1
    DB 053h ; 00005DEA push ebx
    DB 0E8h,0A9h,0BCh,0FFh,0FFh ; 00005DEB call 0x1a99
    DB 059h ; 00005DF0 pop ecx
    DB 08Bh,045h,0CCh ; 00005DF1 mov eax, dword ptr [ebp - 0x34]
    DB 08Dh,065h,0ACh ; 00005DF4 lea esp, [ebp - 0x54]
    DB 08Bh,04Dh,0E4h ; 00005DF7 mov ecx, dword ptr [ebp - 0x1c]
    DB 0E8h,0A6h,0EAh,0FFh,0FFh ; 00005DFA call 0x48a5
    DB 0E8h,073h,0C7h,0FFh,0FFh ; 00005DFF call 0x2577
    DB 0C3h ; 00005E04 ret
    DB 055h ; 00005E05 push ebp
    DB 08Bh,0ECh ; 00005E06 mov ebp, esp
    DB 051h ; 00005E08 push ecx
    DB 08Bh,045h,00Ch ; 00005E09 mov eax, dword ptr [ebp + 0xc]
    DB 08Dh,048h,001h ; 00005E0C lea ecx, [eax + 1]
    DB 081h,0F9h,000h,001h,000h,000h ; 00005E0F cmp ecx, 0x100
    DB 08Bh,04Dh,008h ; 00005E15 mov ecx, dword ptr [ebp + 8]
    DB 077h,009h ; 00005E18 ja 0x5e23
    DB 08Bh,049h,048h ; 00005E1A mov ecx, dword ptr [ecx + 0x48]
    DB 00Fh,0B7h,004h,041h ; 00005E1D movzx eax, word ptr [ecx + eax*2]
    DB 0EBh,054h ; 00005E21 jmp 0x5e77
    DB 056h ; 00005E23 push esi
    DB 08Bh,0D0h ; 00005E24 mov edx, eax
    DB 0C1h,0FAh,008h ; 00005E26 sar edx, 8
    DB 057h ; 00005E29 push edi
    DB 08Bh,079h,048h ; 00005E2A mov edi, dword ptr [ecx + 0x48]
    DB 00Fh,0B6h,0F2h ; 00005E2D movzx esi, dl
    DB 0F6h,044h,077h,001h,080h ; 00005E30 test byte ptr [edi + esi*2 + 1], 0x80
    DB 05Fh ; 00005E35 pop edi
    DB 05Eh ; 00005E36 pop esi
    DB 074h,00Fh ; 00005E37 je 0x5e48
    DB 06Ah,002h ; 00005E39 push 2
    DB 088h,045h,0FDh ; 00005E3B mov byte ptr [ebp - 3], al
    DB 088h,055h,0FCh ; 00005E3E mov byte ptr [ebp - 4], dl
    DB 0C6h,045h,0FEh,000h ; 00005E41 mov byte ptr [ebp - 2], 0
    DB 058h ; 00005E45 pop eax
    DB 0EBh,00Ah ; 00005E46 jmp 0x5e52
    DB 088h,045h,0FCh ; 00005E48 mov byte ptr [ebp - 4], al
    DB 033h,0C0h ; 00005E4B xor eax, eax
    DB 0C6h,045h,0FDh,000h ; 00005E4D mov byte ptr [ebp - 3], 0
    DB 040h ; 00005E51 inc eax
    DB 06Ah,001h ; 00005E52 push 1
    DB 0FFh,071h,014h ; 00005E54 push dword ptr [ecx + 0x14]
    DB 0FFh,071h,004h ; 00005E57 push dword ptr [ecx + 4]
    DB 08Dh,04Dh,00Eh ; 00005E5A lea ecx, [ebp + 0xe]
    DB 051h ; 00005E5D push ecx
    DB 050h ; 00005E5E push eax
    DB 08Dh,045h,0FCh ; 00005E5F lea eax, [ebp - 4]
    DB 050h ; 00005E62 push eax
    DB 06Ah,001h ; 00005E63 push 1
    DB 0E8h,0DEh,0F0h,0FFh,0FFh ; 00005E65 call 0x4f48
    DB 083h,0C4h,01Ch ; 00005E6A add esp, 0x1c
    DB 085h,0C0h ; 00005E6D test eax, eax
    DB 075h,002h ; 00005E6F jne 0x5e73
    DB 0C9h ; 00005E71 leave
    DB 0C3h ; 00005E72 ret
    DB 00Fh,0B7h,045h,00Eh ; 00005E73 movzx eax, word ptr [ebp + 0xe]
    DB 023h,045h,010h ; 00005E77 and eax, dword ptr [ebp + 0x10]
    DB 0C9h ; 00005E7A leave
    DB 0C3h ; 00005E7B ret
    DB 0CCh ; 00005E7C int3
    DB 0CCh ; 00005E7D int3
    DB 0CCh ; 00005E7E int3
    DB 0CCh ; 00005E7F int3
    DB 08Bh,044h,024h,008h ; 00005E80 mov eax, dword ptr [esp + 8]
    DB 08Bh,04Ch,024h,010h ; 00005E84 mov ecx, dword ptr [esp + 0x10]
    DB 00Bh,0C8h ; 00005E88 or ecx, eax
    DB 08Bh,04Ch,024h,00Ch ; 00005E8A mov ecx, dword ptr [esp + 0xc]
    DB 075h,009h ; 00005E8E jne 0x5e99
    DB 08Bh,044h,024h,004h ; 00005E90 mov eax, dword ptr [esp + 4]
    DB 0F7h,0E1h ; 00005E94 mul ecx
    DB 0C2h,010h,000h ; 00005E96 ret 0x10
    DB 053h ; 00005E99 push ebx
    DB 0F7h,0E1h ; 00005E9A mul ecx
    DB 08Bh,0D8h ; 00005E9C mov ebx, eax
    DB 08Bh,044h,024h,008h ; 00005E9E mov eax, dword ptr [esp + 8]
    DB 0F7h,064h,024h,014h ; 00005EA2 mul dword ptr [esp + 0x14]
    DB 003h,0D8h ; 00005EA6 add ebx, eax
    DB 08Bh,044h,024h,008h ; 00005EA8 mov eax, dword ptr [esp + 8]
    DB 0F7h,0E1h ; 00005EAC mul ecx
    DB 003h,0D3h ; 00005EAE add edx, ebx
    DB 05Bh ; 00005EB0 pop ebx
    DB 0C2h,010h,000h ; 00005EB1 ret 0x10
    DB 0CCh ; 00005EB4 int3
    DB 0CCh ; 00005EB5 int3
    DB 0CCh ; 00005EB6 int3
    DB 0CCh ; 00005EB7 int3
    DB 0CCh ; 00005EB8 int3
    DB 0CCh ; 00005EB9 int3
    DB 0CCh ; 00005EBA int3
    DB 0CCh ; 00005EBB int3
    DB 0CCh ; 00005EBC int3
    DB 0CCh ; 00005EBD int3
    DB 0CCh ; 00005EBE int3
    DB 0CCh ; 00005EBF int3
    DB 055h ; 00005EC0 push ebp
    DB 08Bh,0ECh ; 00005EC1 mov ebp, esp
    DB 057h ; 00005EC3 push edi
    DB 056h ; 00005EC4 push esi
    DB 053h ; 00005EC5 push ebx
    DB 08Bh,04Dh,010h ; 00005EC6 mov ecx, dword ptr [ebp + 0x10]
    DB 00Bh,0C9h ; 00005EC9 or ecx, ecx
    DB 074h,04Dh ; 00005ECB je 0x5f1a
    DB 08Bh,075h,008h ; 00005ECD mov esi, dword ptr [ebp + 8]
    DB 08Bh,07Dh,00Ch ; 00005ED0 mov edi, dword ptr [ebp + 0xc]
    DB 0B7h,041h ; 00005ED3 mov bh, 0x41
    DB 0B3h,05Ah ; 00005ED5 mov bl, 0x5a
    DB 0B6h,020h ; 00005ED7 mov dh, 0x20
    DB 08Dh,049h,000h ; 00005ED9 lea ecx, [ecx]
    DB 08Ah,026h ; 00005EDC mov ah, byte ptr [esi]
    DB 00Ah,0E4h ; 00005EDE or ah, ah
    DB 08Ah,007h ; 00005EE0 mov al, byte ptr [edi]
    DB 074h,027h ; 00005EE2 je 0x5f0b
    DB 00Ah,0C0h ; 00005EE4 or al, al
    DB 074h,023h ; 00005EE6 je 0x5f0b
    DB 083h,0C6h,001h ; 00005EE8 add esi, 1
    DB 083h,0C7h,001h ; 00005EEB add edi, 1
    DB 038h,0FCh ; 00005EEE cmp ah, bh
    DB 072h,006h ; 00005EF0 jb 0x5ef8
    DB 038h,0DCh ; 00005EF2 cmp ah, bl
    DB 077h,002h ; 00005EF4 ja 0x5ef8
    DB 002h,0E6h ; 00005EF6 add ah, dh
    DB 038h,0F8h ; 00005EF8 cmp al, bh
    DB 072h,006h ; 00005EFA jb 0x5f02
    DB 038h,0D8h ; 00005EFC cmp al, bl
    DB 077h,002h ; 00005EFE ja 0x5f02
    DB 002h,0C6h ; 00005F00 add al, dh
    DB 038h,0C4h ; 00005F02 cmp ah, al
    DB 075h,00Bh ; 00005F04 jne 0x5f11
    DB 083h,0E9h,001h ; 00005F06 sub ecx, 1
    DB 075h,0D1h ; 00005F09 jne 0x5edc
    DB 033h,0C9h ; 00005F0B xor ecx, ecx
    DB 038h,0C4h ; 00005F0D cmp ah, al
    DB 074h,009h ; 00005F0F je 0x5f1a
    DB 0B9h,0FFh,0FFh,0FFh,0FFh ; 00005F11 mov ecx, 0xffffffff
    DB 072h,002h ; 00005F16 jb 0x5f1a
    DB 0F7h,0D9h ; 00005F18 neg ecx
    DB 08Bh,0C1h ; 00005F1A mov eax, ecx
    DB 05Bh ; 00005F1C pop ebx
    DB 05Eh ; 00005F1D pop esi
    DB 05Fh ; 00005F1E pop edi
    DB 0C9h ; 00005F1F leave
    DB 0C3h ; 00005F20 ret
    DB 0CCh ; 00005F21 int3
    DB 0CCh ; 00005F22 int3
    DB 0CCh ; 00005F23 int3
    DB 0CCh ; 00005F24 int3
    DB 0CCh ; 00005F25 int3
    DB 0CCh ; 00005F26 int3
    DB 0CCh ; 00005F27 int3
    DB 0CCh ; 00005F28 int3
    DB 0CCh ; 00005F29 int3
    DB 0CCh ; 00005F2A int3
    DB 0CCh ; 00005F2B int3
    DB 0CCh ; 00005F2C int3
    DB 0CCh ; 00005F2D int3
    DB 0CCh ; 00005F2E int3
    DB 0CCh ; 00005F2F int3
    DB 056h ; 00005F30 push esi
    DB 08Bh,044h,024h,014h ; 00005F31 mov eax, dword ptr [esp + 0x14]
    DB 00Bh,0C0h ; 00005F35 or eax, eax
    DB 075h,028h ; 00005F37 jne 0x5f61
    DB 08Bh,04Ch,024h,010h ; 00005F39 mov ecx, dword ptr [esp + 0x10]
    DB 08Bh,044h,024h,00Ch ; 00005F3D mov eax, dword ptr [esp + 0xc]
    DB 033h,0D2h ; 00005F41 xor edx, edx
    DB 0F7h,0F1h ; 00005F43 div ecx
    DB 08Bh,0D8h ; 00005F45 mov ebx, eax
    DB 08Bh,044h,024h,008h ; 00005F47 mov eax, dword ptr [esp + 8]
    DB 0F7h,0F1h ; 00005F4B div ecx
    DB 08Bh,0F0h ; 00005F4D mov esi, eax
    DB 08Bh,0C3h ; 00005F4F mov eax, ebx
    DB 0F7h,064h,024h,010h ; 00005F51 mul dword ptr [esp + 0x10]
    DB 08Bh,0C8h ; 00005F55 mov ecx, eax
    DB 08Bh,0C6h ; 00005F57 mov eax, esi
    DB 0F7h,064h,024h,010h ; 00005F59 mul dword ptr [esp + 0x10]
    DB 003h,0D1h ; 00005F5D add edx, ecx
    DB 0EBh,047h ; 00005F5F jmp 0x5fa8
    DB 08Bh,0C8h ; 00005F61 mov ecx, eax
    DB 08Bh,05Ch,024h,010h ; 00005F63 mov ebx, dword ptr [esp + 0x10]
    DB 08Bh,054h,024h,00Ch ; 00005F67 mov edx, dword ptr [esp + 0xc]
    DB 08Bh,044h,024h,008h ; 00005F6B mov eax, dword ptr [esp + 8]
    DB 0D1h,0E9h ; 00005F6F shr ecx, 1
    DB 0D1h,0DBh ; 00005F71 rcr ebx, 1
    DB 0D1h,0EAh ; 00005F73 shr edx, 1
    DB 0D1h,0D8h ; 00005F75 rcr eax, 1
    DB 00Bh,0C9h ; 00005F77 or ecx, ecx
    DB 075h,0F4h ; 00005F79 jne 0x5f6f
    DB 0F7h,0F3h ; 00005F7B div ebx
    DB 08Bh,0F0h ; 00005F7D mov esi, eax
    DB 0F7h,064h,024h,014h ; 00005F7F mul dword ptr [esp + 0x14]
    DB 08Bh,0C8h ; 00005F83 mov ecx, eax
    DB 08Bh,044h,024h,010h ; 00005F85 mov eax, dword ptr [esp + 0x10]
    DB 0F7h,0E6h ; 00005F89 mul esi
    DB 003h,0D1h ; 00005F8B add edx, ecx
    DB 072h,00Eh ; 00005F8D jb 0x5f9d
    DB 03Bh,054h,024h,00Ch ; 00005F8F cmp edx, dword ptr [esp + 0xc]
    DB 077h,008h ; 00005F93 ja 0x5f9d
    DB 072h,00Fh ; 00005F95 jb 0x5fa6
    DB 03Bh,044h,024h,008h ; 00005F97 cmp eax, dword ptr [esp + 8]
    DB 076h,009h ; 00005F9B jbe 0x5fa6
    DB 04Eh ; 00005F9D dec esi
    DB 02Bh,044h,024h,010h ; 00005F9E sub eax, dword ptr [esp + 0x10]
    DB 01Bh,054h,024h,014h ; 00005FA2 sbb edx, dword ptr [esp + 0x14]
    DB 033h,0DBh ; 00005FA6 xor ebx, ebx
    DB 02Bh,044h,024h,008h ; 00005FA8 sub eax, dword ptr [esp + 8]
    DB 01Bh,054h,024h,00Ch ; 00005FAC sbb edx, dword ptr [esp + 0xc]
    DB 0F7h,0DAh ; 00005FB0 neg edx
    DB 0F7h,0D8h ; 00005FB2 neg eax
    DB 083h,0DAh,000h ; 00005FB4 sbb edx, 0
    DB 08Bh,0CAh ; 00005FB7 mov ecx, edx
    DB 08Bh,0D3h ; 00005FB9 mov edx, ebx
    DB 08Bh,0D9h ; 00005FBB mov ebx, ecx
    DB 08Bh,0C8h ; 00005FBD mov ecx, eax
    DB 08Bh,0C6h ; 00005FBF mov eax, esi
    DB 05Eh ; 00005FC1 pop esi
    DB 0C2h,010h,000h ; 00005FC2 ret 0x10
    DB 0CCh ; 00005FC5 int3
    DB 0CCh ; 00005FC6 int3
    DB 0CCh ; 00005FC7 int3
    DB 0CCh ; 00005FC8 int3
    DB 0CCh ; 00005FC9 int3
    DB 0CCh ; 00005FCA int3
    DB 0CCh ; 00005FCB int3
    DB 0CCh ; 00005FCC int3
    DB 0CCh ; 00005FCD int3
    DB 0CCh ; 00005FCE int3
    DB 0CCh ; 00005FCF int3
    DB 08Dh,042h,0FFh ; 00005FD0 lea eax, [edx - 1]
    DB 05Bh ; 00005FD3 pop ebx
    DB 0C3h ; 00005FD4 ret
    DB 08Dh,0A4h,024h,000h,000h,000h,000h ; 00005FD5 lea esp, [esp]
    DB 08Dh,064h,024h,000h ; 00005FDC lea esp, [esp]
    DB 033h,0C0h ; 00005FE0 xor eax, eax
    DB 08Ah,044h,024h,008h ; 00005FE2 mov al, byte ptr [esp + 8]
    DB 053h ; 00005FE6 push ebx
    DB 08Bh,0D8h ; 00005FE7 mov ebx, eax
    DB 0C1h,0E0h,008h ; 00005FE9 shl eax, 8
    DB 08Bh,054h,024h,008h ; 00005FEC mov edx, dword ptr [esp + 8]
    DB 0F7h,0C2h,003h,000h,000h,000h ; 00005FF0 test edx, 3
    DB 074h,015h ; 00005FF6 je 0x600d
    DB 08Ah,00Ah ; 00005FF8 mov cl, byte ptr [edx]
    DB 083h,0C2h,001h ; 00005FFA add edx, 1
    DB 038h,0D9h ; 00005FFD cmp cl, bl
    DB 074h,0CFh ; 00005FFF je 0x5fd0
    DB 084h,0C9h ; 00006001 test cl, cl
    DB 074h,051h ; 00006003 je 0x6056
    DB 0F7h,0C2h,003h,000h,000h,000h ; 00006005 test edx, 3
    DB 075h,0EBh ; 0000600B jne 0x5ff8
    DB 00Bh,0D8h ; 0000600D or ebx, eax
    DB 057h ; 0000600F push edi
    DB 08Bh,0C3h ; 00006010 mov eax, ebx
    DB 0C1h,0E3h,010h ; 00006012 shl ebx, 0x10
    DB 056h ; 00006015 push esi
    DB 00Bh,0D8h ; 00006016 or ebx, eax
    DB 08Bh,00Ah ; 00006018 mov ecx, dword ptr [edx]
    DB 0BFh,0FFh,0FEh,0FEh,07Eh ; 0000601A mov edi, 0x7efefeff
    DB 08Bh,0C1h ; 0000601F mov eax, ecx
    DB 08Bh,0F7h ; 00006021 mov esi, edi
    DB 033h,0CBh ; 00006023 xor ecx, ebx
    DB 003h,0F0h ; 00006025 add esi, eax
    DB 003h,0F9h ; 00006027 add edi, ecx
    DB 083h,0F1h,0FFh ; 00006029 xor ecx, 0xffffffff
    DB 083h,0F0h,0FFh ; 0000602C xor eax, 0xffffffff
    DB 033h,0CFh ; 0000602F xor ecx, edi
    DB 033h,0C6h ; 00006031 xor eax, esi
    DB 083h,0C2h,004h ; 00006033 add edx, 4
    DB 081h,0E1h,000h,001h,001h,081h ; 00006036 and ecx, 0x81010100
    DB 075h,01Ch ; 0000603C jne 0x605a
    DB 025h,000h,001h,001h,081h ; 0000603E and eax, 0x81010100
    DB 074h,0D3h ; 00006043 je 0x6018
    DB 025h,000h,001h,001h,001h ; 00006045 and eax, 0x1010100
    DB 075h,008h ; 0000604A jne 0x6054
    DB 081h,0E6h,000h,000h,000h,080h ; 0000604C and esi, 0x80000000
    DB 075h,0C4h ; 00006052 jne 0x6018
    DB 05Eh ; 00006054 pop esi
    DB 05Fh ; 00006055 pop edi
    DB 05Bh ; 00006056 pop ebx
    DB 033h,0C0h ; 00006057 xor eax, eax
    DB 0C3h ; 00006059 ret
    DB 08Bh,042h,0FCh ; 0000605A mov eax, dword ptr [edx - 4]
    DB 038h,0D8h ; 0000605D cmp al, bl
    DB 074h,036h ; 0000605F je 0x6097
    DB 084h,0C0h ; 00006061 test al, al
    DB 074h,0EFh ; 00006063 je 0x6054
    DB 038h,0DCh ; 00006065 cmp ah, bl
    DB 074h,027h ; 00006067 je 0x6090
    DB 084h,0E4h ; 00006069 test ah, ah
    DB 074h,0E7h ; 0000606B je 0x6054
    DB 0C1h,0E8h,010h ; 0000606D shr eax, 0x10
    DB 038h,0D8h ; 00006070 cmp al, bl
    DB 074h,015h ; 00006072 je 0x6089
    DB 084h,0C0h ; 00006074 test al, al
    DB 074h,0DCh ; 00006076 je 0x6054
    DB 038h,0DCh ; 00006078 cmp ah, bl
    DB 074h,006h ; 0000607A je 0x6082
    DB 084h,0E4h ; 0000607C test ah, ah
    DB 074h,0D4h ; 0000607E je 0x6054
    DB 0EBh,096h ; 00006080 jmp 0x6018
    DB 05Eh ; 00006082 pop esi
    DB 05Fh ; 00006083 pop edi
    DB 08Dh,042h,0FFh ; 00006084 lea eax, [edx - 1]
    DB 05Bh ; 00006087 pop ebx
    DB 0C3h ; 00006088 ret
    DB 08Dh,042h,0FEh ; 00006089 lea eax, [edx - 2]
    DB 05Eh ; 0000608C pop esi
    DB 05Fh ; 0000608D pop edi
    DB 05Bh ; 0000608E pop ebx
    DB 0C3h ; 0000608F ret
    DB 08Dh,042h,0FDh ; 00006090 lea eax, [edx - 3]
    DB 05Eh ; 00006093 pop esi
    DB 05Fh ; 00006094 pop edi
    DB 05Bh ; 00006095 pop ebx
    DB 0C3h ; 00006096 ret
    DB 08Dh,042h,0FCh ; 00006097 lea eax, [edx - 4]
    DB 05Eh ; 0000609A pop esi
    DB 05Fh ; 0000609B pop edi
    DB 05Bh ; 0000609C pop ebx
    DB 0C3h ; 0000609D ret
    DB 0FFh,025h,0BCh,070h,000h,010h ; 0000609E jmp dword ptr [0x100070bc]
    DB 000h,000h ; 000060A4 add byte ptr [eax], al
    DB 000h,000h ; 000060A6 add byte ptr [eax], al
    DB 000h,000h ; 000060A8 add byte ptr [eax], al
    DB 000h,000h ; 000060AA add byte ptr [eax], al
    DB 000h,000h ; 000060AC add byte ptr [eax], al
    DB 000h,000h ; 000060AE add byte ptr [eax], al
    DB 000h,000h ; 000060B0 add byte ptr [eax], al
    DB 000h,000h ; 000060B2 add byte ptr [eax], al
    DB 000h,000h ; 000060B4 add byte ptr [eax], al
    DB 000h,000h ; 000060B6 add byte ptr [eax], al
    DB 000h,000h ; 000060B8 add byte ptr [eax], al
    DB 000h,000h ; 000060BA add byte ptr [eax], al
    DB 000h,000h ; 000060BC add byte ptr [eax], al
    DB 000h,000h ; 000060BE add byte ptr [eax], al
    DB 000h,000h ; 000060C0 add byte ptr [eax], al
    DB 000h,000h ; 000060C2 add byte ptr [eax], al
    DB 000h,000h ; 000060C4 add byte ptr [eax], al
    DB 000h,000h ; 000060C6 add byte ptr [eax], al
    DB 000h,000h ; 000060C8 add byte ptr [eax], al
    DB 000h,000h ; 000060CA add byte ptr [eax], al
    DB 000h,000h ; 000060CC add byte ptr [eax], al
    DB 000h,000h ; 000060CE add byte ptr [eax], al
    DB 000h,000h ; 000060D0 add byte ptr [eax], al
    DB 000h,000h ; 000060D2 add byte ptr [eax], al
    DB 000h,000h ; 000060D4 add byte ptr [eax], al
    DB 000h,000h ; 000060D6 add byte ptr [eax], al
    DB 000h,000h ; 000060D8 add byte ptr [eax], al
    DB 000h,000h ; 000060DA add byte ptr [eax], al
    DB 000h,000h ; 000060DC add byte ptr [eax], al
    DB 000h,000h ; 000060DE add byte ptr [eax], al
    DB 000h,000h ; 000060E0 add byte ptr [eax], al
    DB 000h,000h ; 000060E2 add byte ptr [eax], al
    DB 000h,000h ; 000060E4 add byte ptr [eax], al
    DB 000h,000h ; 000060E6 add byte ptr [eax], al
    DB 000h,000h ; 000060E8 add byte ptr [eax], al
    DB 000h,000h ; 000060EA add byte ptr [eax], al
    DB 000h,000h ; 000060EC add byte ptr [eax], al
    DB 000h,000h ; 000060EE add byte ptr [eax], al
    DB 000h,000h ; 000060F0 add byte ptr [eax], al
    DB 000h,000h ; 000060F2 add byte ptr [eax], al
    DB 000h,000h ; 000060F4 add byte ptr [eax], al
    DB 000h,000h ; 000060F6 add byte ptr [eax], al
    DB 000h,000h ; 000060F8 add byte ptr [eax], al
    DB 000h,000h ; 000060FA add byte ptr [eax], al
    DB 000h,000h ; 000060FC add byte ptr [eax], al
    DB 000h,000h ; 000060FE add byte ptr [eax], al
    DB 000h,000h ; 00006100 add byte ptr [eax], al
    DB 000h,000h ; 00006102 add byte ptr [eax], al
    DB 000h,000h ; 00006104 add byte ptr [eax], al
    DB 000h,000h ; 00006106 add byte ptr [eax], al
    DB 000h,000h ; 00006108 add byte ptr [eax], al
    DB 000h,000h ; 0000610A add byte ptr [eax], al
    DB 000h,000h ; 0000610C add byte ptr [eax], al
    DB 000h,000h ; 0000610E add byte ptr [eax], al
    DB 000h,000h ; 00006110 add byte ptr [eax], al
    DB 000h,000h ; 00006112 add byte ptr [eax], al
    DB 000h,000h ; 00006114 add byte ptr [eax], al
    DB 000h,000h ; 00006116 add byte ptr [eax], al
    DB 000h,000h ; 00006118 add byte ptr [eax], al
    DB 000h,000h ; 0000611A add byte ptr [eax], al
    DB 000h,000h ; 0000611C add byte ptr [eax], al
    DB 000h,000h ; 0000611E add byte ptr [eax], al
    DB 000h,000h ; 00006120 add byte ptr [eax], al
    DB 000h,000h ; 00006122 add byte ptr [eax], al
    DB 000h,000h ; 00006124 add byte ptr [eax], al
    DB 000h,000h ; 00006126 add byte ptr [eax], al
    DB 000h,000h ; 00006128 add byte ptr [eax], al
    DB 000h,000h ; 0000612A add byte ptr [eax], al
    DB 000h,000h ; 0000612C add byte ptr [eax], al
    DB 000h,000h ; 0000612E add byte ptr [eax], al
    DB 000h,000h ; 00006130 add byte ptr [eax], al
    DB 000h,000h ; 00006132 add byte ptr [eax], al
    DB 000h,000h ; 00006134 add byte ptr [eax], al
    DB 000h,000h ; 00006136 add byte ptr [eax], al
    DB 000h,000h ; 00006138 add byte ptr [eax], al
    DB 000h,000h ; 0000613A add byte ptr [eax], al
    DB 000h,000h ; 0000613C add byte ptr [eax], al
    DB 000h,000h ; 0000613E add byte ptr [eax], al
    DB 000h,000h ; 00006140 add byte ptr [eax], al
    DB 000h,000h ; 00006142 add byte ptr [eax], al
    DB 000h,000h ; 00006144 add byte ptr [eax], al
    DB 000h,000h ; 00006146 add byte ptr [eax], al
    DB 000h,000h ; 00006148 add byte ptr [eax], al
    DB 000h,000h ; 0000614A add byte ptr [eax], al
    DB 000h,000h ; 0000614C add byte ptr [eax], al
    DB 000h,000h ; 0000614E add byte ptr [eax], al
    DB 000h,000h ; 00006150 add byte ptr [eax], al
    DB 000h,000h ; 00006152 add byte ptr [eax], al
    DB 000h,000h ; 00006154 add byte ptr [eax], al
    DB 000h,000h ; 00006156 add byte ptr [eax], al
    DB 000h,000h ; 00006158 add byte ptr [eax], al
    DB 000h,000h ; 0000615A add byte ptr [eax], al
    DB 000h,000h ; 0000615C add byte ptr [eax], al
    DB 000h,000h ; 0000615E add byte ptr [eax], al
    DB 000h,000h ; 00006160 add byte ptr [eax], al
    DB 000h,000h ; 00006162 add byte ptr [eax], al
    DB 000h,000h ; 00006164 add byte ptr [eax], al
    DB 000h,000h ; 00006166 add byte ptr [eax], al
    DB 000h,000h ; 00006168 add byte ptr [eax], al
    DB 000h,000h ; 0000616A add byte ptr [eax], al
    DB 000h,000h ; 0000616C add byte ptr [eax], al
    DB 000h,000h ; 0000616E add byte ptr [eax], al
    DB 000h,000h ; 00006170 add byte ptr [eax], al
    DB 000h,000h ; 00006172 add byte ptr [eax], al
    DB 000h,000h ; 00006174 add byte ptr [eax], al
    DB 000h,000h ; 00006176 add byte ptr [eax], al
    DB 000h,000h ; 00006178 add byte ptr [eax], al
    DB 000h,000h ; 0000617A add byte ptr [eax], al
    DB 000h,000h ; 0000617C add byte ptr [eax], al
    DB 000h,000h ; 0000617E add byte ptr [eax], al
    DB 000h,000h ; 00006180 add byte ptr [eax], al
    DB 000h,000h ; 00006182 add byte ptr [eax], al
    DB 000h,000h ; 00006184 add byte ptr [eax], al
    DB 000h,000h ; 00006186 add byte ptr [eax], al
    DB 000h,000h ; 00006188 add byte ptr [eax], al
    DB 000h,000h ; 0000618A add byte ptr [eax], al
    DB 000h,000h ; 0000618C add byte ptr [eax], al
    DB 000h,000h ; 0000618E add byte ptr [eax], al
    DB 000h,000h ; 00006190 add byte ptr [eax], al
    DB 000h,000h ; 00006192 add byte ptr [eax], al
    DB 000h,000h ; 00006194 add byte ptr [eax], al
    DB 000h,000h ; 00006196 add byte ptr [eax], al
    DB 000h,000h ; 00006198 add byte ptr [eax], al
    DB 000h,000h ; 0000619A add byte ptr [eax], al
    DB 000h,000h ; 0000619C add byte ptr [eax], al
    DB 000h,000h ; 0000619E add byte ptr [eax], al
    DB 000h,000h ; 000061A0 add byte ptr [eax], al
    DB 000h,000h ; 000061A2 add byte ptr [eax], al
    DB 000h,000h ; 000061A4 add byte ptr [eax], al
    DB 000h,000h ; 000061A6 add byte ptr [eax], al
    DB 000h,000h ; 000061A8 add byte ptr [eax], al
    DB 000h,000h ; 000061AA add byte ptr [eax], al
    DB 000h,000h ; 000061AC add byte ptr [eax], al
    DB 000h,000h ; 000061AE add byte ptr [eax], al
    DB 000h,000h ; 000061B0 add byte ptr [eax], al
    DB 000h,000h ; 000061B2 add byte ptr [eax], al
    DB 000h,000h ; 000061B4 add byte ptr [eax], al
    DB 000h,000h ; 000061B6 add byte ptr [eax], al
    DB 000h,000h ; 000061B8 add byte ptr [eax], al
    DB 000h,000h ; 000061BA add byte ptr [eax], al
    DB 000h,000h ; 000061BC add byte ptr [eax], al
    DB 000h,000h ; 000061BE add byte ptr [eax], al
    DB 000h,000h ; 000061C0 add byte ptr [eax], al
    DB 000h,000h ; 000061C2 add byte ptr [eax], al
    DB 000h,000h ; 000061C4 add byte ptr [eax], al
    DB 000h,000h ; 000061C6 add byte ptr [eax], al
    DB 000h,000h ; 000061C8 add byte ptr [eax], al
    DB 000h,000h ; 000061CA add byte ptr [eax], al
    DB 000h,000h ; 000061CC add byte ptr [eax], al
    DB 000h,000h ; 000061CE add byte ptr [eax], al
    DB 000h,000h ; 000061D0 add byte ptr [eax], al
    DB 000h,000h ; 000061D2 add byte ptr [eax], al
    DB 000h,000h ; 000061D4 add byte ptr [eax], al
    DB 000h,000h ; 000061D6 add byte ptr [eax], al
    DB 000h,000h ; 000061D8 add byte ptr [eax], al
    DB 000h,000h ; 000061DA add byte ptr [eax], al
    DB 000h,000h ; 000061DC add byte ptr [eax], al
    DB 000h,000h ; 000061DE add byte ptr [eax], al
    DB 000h,000h ; 000061E0 add byte ptr [eax], al
    DB 000h,000h ; 000061E2 add byte ptr [eax], al
    DB 000h,000h ; 000061E4 add byte ptr [eax], al
    DB 000h,000h ; 000061E6 add byte ptr [eax], al
    DB 000h,000h ; 000061E8 add byte ptr [eax], al
    DB 000h,000h ; 000061EA add byte ptr [eax], al
    DB 000h,000h ; 000061EC add byte ptr [eax], al
    DB 000h,000h ; 000061EE add byte ptr [eax], al
    DB 000h,000h ; 000061F0 add byte ptr [eax], al
    DB 000h,000h ; 000061F2 add byte ptr [eax], al
    DB 000h,000h ; 000061F4 add byte ptr [eax], al
    DB 000h,000h ; 000061F6 add byte ptr [eax], al
    DB 000h,000h ; 000061F8 add byte ptr [eax], al
    DB 000h,000h ; 000061FA add byte ptr [eax], al
    DB 000h,000h ; 000061FC add byte ptr [eax], al
    DB 000h,000h ; 000061FE add byte ptr [eax], al
    DB 000h,000h ; 00006200 add byte ptr [eax], al
    DB 000h,000h ; 00006202 add byte ptr [eax], al
    DB 000h,000h ; 00006204 add byte ptr [eax], al
    DB 000h,000h ; 00006206 add byte ptr [eax], al
    DB 000h,000h ; 00006208 add byte ptr [eax], al
    DB 000h,000h ; 0000620A add byte ptr [eax], al
    DB 000h,000h ; 0000620C add byte ptr [eax], al
    DB 000h,000h ; 0000620E add byte ptr [eax], al
    DB 000h,000h ; 00006210 add byte ptr [eax], al
    DB 000h,000h ; 00006212 add byte ptr [eax], al
    DB 000h,000h ; 00006214 add byte ptr [eax], al
    DB 000h,000h ; 00006216 add byte ptr [eax], al
    DB 000h,000h ; 00006218 add byte ptr [eax], al
    DB 000h,000h ; 0000621A add byte ptr [eax], al
    DB 000h,000h ; 0000621C add byte ptr [eax], al
    DB 000h,000h ; 0000621E add byte ptr [eax], al
    DB 000h,000h ; 00006220 add byte ptr [eax], al
    DB 000h,000h ; 00006222 add byte ptr [eax], al
    DB 000h,000h ; 00006224 add byte ptr [eax], al
    DB 000h,000h ; 00006226 add byte ptr [eax], al
    DB 000h,000h ; 00006228 add byte ptr [eax], al
    DB 000h,000h ; 0000622A add byte ptr [eax], al
    DB 000h,000h ; 0000622C add byte ptr [eax], al
    DB 000h,000h ; 0000622E add byte ptr [eax], al
    DB 000h,000h ; 00006230 add byte ptr [eax], al
    DB 000h,000h ; 00006232 add byte ptr [eax], al
    DB 000h,000h ; 00006234 add byte ptr [eax], al
    DB 000h,000h ; 00006236 add byte ptr [eax], al
    DB 000h,000h ; 00006238 add byte ptr [eax], al
    DB 000h,000h ; 0000623A add byte ptr [eax], al
    DB 000h,000h ; 0000623C add byte ptr [eax], al
    DB 000h,000h ; 0000623E add byte ptr [eax], al
    DB 000h,000h ; 00006240 add byte ptr [eax], al
    DB 000h,000h ; 00006242 add byte ptr [eax], al
    DB 000h,000h ; 00006244 add byte ptr [eax], al
    DB 000h,000h ; 00006246 add byte ptr [eax], al
    DB 000h,000h ; 00006248 add byte ptr [eax], al
    DB 000h,000h ; 0000624A add byte ptr [eax], al
    DB 000h,000h ; 0000624C add byte ptr [eax], al
    DB 000h,000h ; 0000624E add byte ptr [eax], al
    DB 000h,000h ; 00006250 add byte ptr [eax], al
    DB 000h,000h ; 00006252 add byte ptr [eax], al
    DB 000h,000h ; 00006254 add byte ptr [eax], al
    DB 000h,000h ; 00006256 add byte ptr [eax], al
    DB 000h,000h ; 00006258 add byte ptr [eax], al
    DB 000h,000h ; 0000625A add byte ptr [eax], al
    DB 000h,000h ; 0000625C add byte ptr [eax], al
    DB 000h,000h ; 0000625E add byte ptr [eax], al
    DB 000h,000h ; 00006260 add byte ptr [eax], al
    DB 000h,000h ; 00006262 add byte ptr [eax], al
    DB 000h,000h ; 00006264 add byte ptr [eax], al
    DB 000h,000h ; 00006266 add byte ptr [eax], al
    DB 000h,000h ; 00006268 add byte ptr [eax], al
    DB 000h,000h ; 0000626A add byte ptr [eax], al
    DB 000h,000h ; 0000626C add byte ptr [eax], al
    DB 000h,000h ; 0000626E add byte ptr [eax], al
    DB 000h,000h ; 00006270 add byte ptr [eax], al
    DB 000h,000h ; 00006272 add byte ptr [eax], al
    DB 000h,000h ; 00006274 add byte ptr [eax], al
    DB 000h,000h ; 00006276 add byte ptr [eax], al
    DB 000h,000h ; 00006278 add byte ptr [eax], al
    DB 000h,000h ; 0000627A add byte ptr [eax], al
    DB 000h,000h ; 0000627C add byte ptr [eax], al
    DB 000h,000h ; 0000627E add byte ptr [eax], al
    DB 000h,000h ; 00006280 add byte ptr [eax], al
    DB 000h,000h ; 00006282 add byte ptr [eax], al
    DB 000h,000h ; 00006284 add byte ptr [eax], al
    DB 000h,000h ; 00006286 add byte ptr [eax], al
    DB 000h,000h ; 00006288 add byte ptr [eax], al
    DB 000h,000h ; 0000628A add byte ptr [eax], al
    DB 000h,000h ; 0000628C add byte ptr [eax], al
    DB 000h,000h ; 0000628E add byte ptr [eax], al
    DB 000h,000h ; 00006290 add byte ptr [eax], al
    DB 000h,000h ; 00006292 add byte ptr [eax], al
    DB 000h,000h ; 00006294 add byte ptr [eax], al
    DB 000h,000h ; 00006296 add byte ptr [eax], al
    DB 000h,000h ; 00006298 add byte ptr [eax], al
    DB 000h,000h ; 0000629A add byte ptr [eax], al
    DB 000h,000h ; 0000629C add byte ptr [eax], al
    DB 000h,000h ; 0000629E add byte ptr [eax], al
    DB 000h,000h ; 000062A0 add byte ptr [eax], al
    DB 000h,000h ; 000062A2 add byte ptr [eax], al
    DB 000h,000h ; 000062A4 add byte ptr [eax], al
    DB 000h,000h ; 000062A6 add byte ptr [eax], al
    DB 000h,000h ; 000062A8 add byte ptr [eax], al
    DB 000h,000h ; 000062AA add byte ptr [eax], al
    DB 000h,000h ; 000062AC add byte ptr [eax], al
    DB 000h,000h ; 000062AE add byte ptr [eax], al
    DB 000h,000h ; 000062B0 add byte ptr [eax], al
    DB 000h,000h ; 000062B2 add byte ptr [eax], al
    DB 000h,000h ; 000062B4 add byte ptr [eax], al
    DB 000h,000h ; 000062B6 add byte ptr [eax], al
    DB 000h,000h ; 000062B8 add byte ptr [eax], al
    DB 000h,000h ; 000062BA add byte ptr [eax], al
    DB 000h,000h ; 000062BC add byte ptr [eax], al
    DB 000h,000h ; 000062BE add byte ptr [eax], al
    DB 000h,000h ; 000062C0 add byte ptr [eax], al
    DB 000h,000h ; 000062C2 add byte ptr [eax], al
    DB 000h,000h ; 000062C4 add byte ptr [eax], al
    DB 000h,000h ; 000062C6 add byte ptr [eax], al
    DB 000h,000h ; 000062C8 add byte ptr [eax], al
    DB 000h,000h ; 000062CA add byte ptr [eax], al
    DB 000h,000h ; 000062CC add byte ptr [eax], al
    DB 000h,000h ; 000062CE add byte ptr [eax], al
    DB 000h,000h ; 000062D0 add byte ptr [eax], al
    DB 000h,000h ; 000062D2 add byte ptr [eax], al
    DB 000h,000h ; 000062D4 add byte ptr [eax], al
    DB 000h,000h ; 000062D6 add byte ptr [eax], al
    DB 000h,000h ; 000062D8 add byte ptr [eax], al
    DB 000h,000h ; 000062DA add byte ptr [eax], al
    DB 000h,000h ; 000062DC add byte ptr [eax], al
    DB 000h,000h ; 000062DE add byte ptr [eax], al
    DB 000h,000h ; 000062E0 add byte ptr [eax], al
    DB 000h,000h ; 000062E2 add byte ptr [eax], al
    DB 000h,000h ; 000062E4 add byte ptr [eax], al
    DB 000h,000h ; 000062E6 add byte ptr [eax], al
    DB 000h,000h ; 000062E8 add byte ptr [eax], al
    DB 000h,000h ; 000062EA add byte ptr [eax], al
    DB 000h,000h ; 000062EC add byte ptr [eax], al
    DB 000h,000h ; 000062EE add byte ptr [eax], al
    DB 000h,000h ; 000062F0 add byte ptr [eax], al
    DB 000h,000h ; 000062F2 add byte ptr [eax], al
    DB 000h,000h ; 000062F4 add byte ptr [eax], al
    DB 000h,000h ; 000062F6 add byte ptr [eax], al
    DB 000h,000h ; 000062F8 add byte ptr [eax], al
    DB 000h,000h ; 000062FA add byte ptr [eax], al
    DB 000h,000h ; 000062FC add byte ptr [eax], al
    DB 000h,000h ; 000062FE add byte ptr [eax], al
    DB 000h,000h ; 00006300 add byte ptr [eax], al
    DB 000h,000h ; 00006302 add byte ptr [eax], al
    DB 000h,000h ; 00006304 add byte ptr [eax], al
    DB 000h,000h ; 00006306 add byte ptr [eax], al
    DB 000h,000h ; 00006308 add byte ptr [eax], al
    DB 000h,000h ; 0000630A add byte ptr [eax], al
    DB 000h,000h ; 0000630C add byte ptr [eax], al
    DB 000h,000h ; 0000630E add byte ptr [eax], al
    DB 000h,000h ; 00006310 add byte ptr [eax], al
    DB 000h,000h ; 00006312 add byte ptr [eax], al
    DB 000h,000h ; 00006314 add byte ptr [eax], al
    DB 000h,000h ; 00006316 add byte ptr [eax], al
    DB 000h,000h ; 00006318 add byte ptr [eax], al
    DB 000h,000h ; 0000631A add byte ptr [eax], al
    DB 000h,000h ; 0000631C add byte ptr [eax], al
    DB 000h,000h ; 0000631E add byte ptr [eax], al
    DB 000h,000h ; 00006320 add byte ptr [eax], al
    DB 000h,000h ; 00006322 add byte ptr [eax], al
    DB 000h,000h ; 00006324 add byte ptr [eax], al
    DB 000h,000h ; 00006326 add byte ptr [eax], al
    DB 000h,000h ; 00006328 add byte ptr [eax], al
    DB 000h,000h ; 0000632A add byte ptr [eax], al
    DB 000h,000h ; 0000632C add byte ptr [eax], al
    DB 000h,000h ; 0000632E add byte ptr [eax], al
    DB 000h,000h ; 00006330 add byte ptr [eax], al
    DB 000h,000h ; 00006332 add byte ptr [eax], al
    DB 000h,000h ; 00006334 add byte ptr [eax], al
    DB 000h,000h ; 00006336 add byte ptr [eax], al
    DB 000h,000h ; 00006338 add byte ptr [eax], al
    DB 000h,000h ; 0000633A add byte ptr [eax], al
    DB 000h,000h ; 0000633C add byte ptr [eax], al
    DB 000h,000h ; 0000633E add byte ptr [eax], al
    DB 000h,000h ; 00006340 add byte ptr [eax], al
    DB 000h,000h ; 00006342 add byte ptr [eax], al
    DB 000h,000h ; 00006344 add byte ptr [eax], al
    DB 000h,000h ; 00006346 add byte ptr [eax], al
    DB 000h,000h ; 00006348 add byte ptr [eax], al
    DB 000h,000h ; 0000634A add byte ptr [eax], al
    DB 000h,000h ; 0000634C add byte ptr [eax], al
    DB 000h,000h ; 0000634E add byte ptr [eax], al
    DB 000h,000h ; 00006350 add byte ptr [eax], al
    DB 000h,000h ; 00006352 add byte ptr [eax], al
    DB 000h,000h ; 00006354 add byte ptr [eax], al
    DB 000h,000h ; 00006356 add byte ptr [eax], al
    DB 000h,000h ; 00006358 add byte ptr [eax], al
    DB 000h,000h ; 0000635A add byte ptr [eax], al
    DB 000h,000h ; 0000635C add byte ptr [eax], al
    DB 000h,000h ; 0000635E add byte ptr [eax], al
    DB 000h,000h ; 00006360 add byte ptr [eax], al
    DB 000h,000h ; 00006362 add byte ptr [eax], al
    DB 000h,000h ; 00006364 add byte ptr [eax], al
    DB 000h,000h ; 00006366 add byte ptr [eax], al
    DB 000h,000h ; 00006368 add byte ptr [eax], al
    DB 000h,000h ; 0000636A add byte ptr [eax], al
    DB 000h,000h ; 0000636C add byte ptr [eax], al
    DB 000h,000h ; 0000636E add byte ptr [eax], al
    DB 000h,000h ; 00006370 add byte ptr [eax], al
    DB 000h,000h ; 00006372 add byte ptr [eax], al
    DB 000h,000h ; 00006374 add byte ptr [eax], al
    DB 000h,000h ; 00006376 add byte ptr [eax], al
    DB 000h,000h ; 00006378 add byte ptr [eax], al
    DB 000h,000h ; 0000637A add byte ptr [eax], al
    DB 000h,000h ; 0000637C add byte ptr [eax], al
    DB 000h,000h ; 0000637E add byte ptr [eax], al
    DB 000h,000h ; 00006380 add byte ptr [eax], al
    DB 000h,000h ; 00006382 add byte ptr [eax], al
    DB 000h,000h ; 00006384 add byte ptr [eax], al
    DB 000h,000h ; 00006386 add byte ptr [eax], al
    DB 000h,000h ; 00006388 add byte ptr [eax], al
    DB 000h,000h ; 0000638A add byte ptr [eax], al
    DB 000h,000h ; 0000638C add byte ptr [eax], al
    DB 000h,000h ; 0000638E add byte ptr [eax], al
    DB 000h,000h ; 00006390 add byte ptr [eax], al
    DB 000h,000h ; 00006392 add byte ptr [eax], al
    DB 000h,000h ; 00006394 add byte ptr [eax], al
    DB 000h,000h ; 00006396 add byte ptr [eax], al
    DB 000h,000h ; 00006398 add byte ptr [eax], al
    DB 000h,000h ; 0000639A add byte ptr [eax], al
    DB 000h,000h ; 0000639C add byte ptr [eax], al
    DB 000h,000h ; 0000639E add byte ptr [eax], al
    DB 000h,000h ; 000063A0 add byte ptr [eax], al
    DB 000h,000h ; 000063A2 add byte ptr [eax], al
    DB 000h,000h ; 000063A4 add byte ptr [eax], al
    DB 000h,000h ; 000063A6 add byte ptr [eax], al
    DB 000h,000h ; 000063A8 add byte ptr [eax], al
    DB 000h,000h ; 000063AA add byte ptr [eax], al
    DB 000h,000h ; 000063AC add byte ptr [eax], al
    DB 000h,000h ; 000063AE add byte ptr [eax], al
    DB 000h,000h ; 000063B0 add byte ptr [eax], al
    DB 000h,000h ; 000063B2 add byte ptr [eax], al
    DB 000h,000h ; 000063B4 add byte ptr [eax], al
    DB 000h,000h ; 000063B6 add byte ptr [eax], al
    DB 000h,000h ; 000063B8 add byte ptr [eax], al
    DB 000h,000h ; 000063BA add byte ptr [eax], al
    DB 000h,000h ; 000063BC add byte ptr [eax], al
    DB 000h,000h ; 000063BE add byte ptr [eax], al
    DB 000h,000h ; 000063C0 add byte ptr [eax], al
    DB 000h,000h ; 000063C2 add byte ptr [eax], al
    DB 000h,000h ; 000063C4 add byte ptr [eax], al
    DB 000h,000h ; 000063C6 add byte ptr [eax], al
    DB 000h,000h ; 000063C8 add byte ptr [eax], al
    DB 000h,000h ; 000063CA add byte ptr [eax], al
    DB 000h,000h ; 000063CC add byte ptr [eax], al
    DB 000h,000h ; 000063CE add byte ptr [eax], al
    DB 000h,000h ; 000063D0 add byte ptr [eax], al
    DB 000h,000h ; 000063D2 add byte ptr [eax], al
    DB 000h,000h ; 000063D4 add byte ptr [eax], al
    DB 000h,000h ; 000063D6 add byte ptr [eax], al
    DB 000h,000h ; 000063D8 add byte ptr [eax], al
    DB 000h,000h ; 000063DA add byte ptr [eax], al
    DB 000h,000h ; 000063DC add byte ptr [eax], al
    DB 000h,000h ; 000063DE add byte ptr [eax], al
    DB 000h,000h ; 000063E0 add byte ptr [eax], al
    DB 000h,000h ; 000063E2 add byte ptr [eax], al
    DB 000h,000h ; 000063E4 add byte ptr [eax], al
    DB 000h,000h ; 000063E6 add byte ptr [eax], al
    DB 000h,000h ; 000063E8 add byte ptr [eax], al
    DB 000h,000h ; 000063EA add byte ptr [eax], al
    DB 000h,000h ; 000063EC add byte ptr [eax], al
    DB 000h,000h ; 000063EE add byte ptr [eax], al
    DB 000h,000h ; 000063F0 add byte ptr [eax], al
    DB 000h,000h ; 000063F2 add byte ptr [eax], al
    DB 000h,000h ; 000063F4 add byte ptr [eax], al
    DB 000h,000h ; 000063F6 add byte ptr [eax], al
    DB 000h,000h ; 000063F8 add byte ptr [eax], al
    DB 000h,000h ; 000063FA add byte ptr [eax], al
    DB 000h,000h ; 000063FC add byte ptr [eax], al
    DB 000h,000h ; 000063FE add byte ptr [eax], al
    DB 000h,000h ; 00006400 add byte ptr [eax], al
    DB 000h,000h ; 00006402 add byte ptr [eax], al
    DB 000h,000h ; 00006404 add byte ptr [eax], al
    DB 000h,000h ; 00006406 add byte ptr [eax], al
    DB 000h,000h ; 00006408 add byte ptr [eax], al
    DB 000h,000h ; 0000640A add byte ptr [eax], al
    DB 000h,000h ; 0000640C add byte ptr [eax], al
    DB 000h,000h ; 0000640E add byte ptr [eax], al
    DB 000h,000h ; 00006410 add byte ptr [eax], al
    DB 000h,000h ; 00006412 add byte ptr [eax], al
    DB 000h,000h ; 00006414 add byte ptr [eax], al
    DB 000h,000h ; 00006416 add byte ptr [eax], al
    DB 000h,000h ; 00006418 add byte ptr [eax], al
    DB 000h,000h ; 0000641A add byte ptr [eax], al
    DB 000h,000h ; 0000641C add byte ptr [eax], al
    DB 000h,000h ; 0000641E add byte ptr [eax], al
    DB 000h,000h ; 00006420 add byte ptr [eax], al
    DB 000h,000h ; 00006422 add byte ptr [eax], al
    DB 000h,000h ; 00006424 add byte ptr [eax], al
    DB 000h,000h ; 00006426 add byte ptr [eax], al
    DB 000h,000h ; 00006428 add byte ptr [eax], al
    DB 000h,000h ; 0000642A add byte ptr [eax], al
    DB 000h,000h ; 0000642C add byte ptr [eax], al
    DB 000h,000h ; 0000642E add byte ptr [eax], al
    DB 000h,000h ; 00006430 add byte ptr [eax], al
    DB 000h,000h ; 00006432 add byte ptr [eax], al
    DB 000h,000h ; 00006434 add byte ptr [eax], al
    DB 000h,000h ; 00006436 add byte ptr [eax], al
    DB 000h,000h ; 00006438 add byte ptr [eax], al
    DB 000h,000h ; 0000643A add byte ptr [eax], al
    DB 000h,000h ; 0000643C add byte ptr [eax], al
    DB 000h,000h ; 0000643E add byte ptr [eax], al
    DB 000h,000h ; 00006440 add byte ptr [eax], al
    DB 000h,000h ; 00006442 add byte ptr [eax], al
    DB 000h,000h ; 00006444 add byte ptr [eax], al
    DB 000h,000h ; 00006446 add byte ptr [eax], al
    DB 000h,000h ; 00006448 add byte ptr [eax], al
    DB 000h,000h ; 0000644A add byte ptr [eax], al
    DB 000h,000h ; 0000644C add byte ptr [eax], al
    DB 000h,000h ; 0000644E add byte ptr [eax], al
    DB 000h,000h ; 00006450 add byte ptr [eax], al
    DB 000h,000h ; 00006452 add byte ptr [eax], al
    DB 000h,000h ; 00006454 add byte ptr [eax], al
    DB 000h,000h ; 00006456 add byte ptr [eax], al
    DB 000h,000h ; 00006458 add byte ptr [eax], al
    DB 000h,000h ; 0000645A add byte ptr [eax], al
    DB 000h,000h ; 0000645C add byte ptr [eax], al
    DB 000h,000h ; 0000645E add byte ptr [eax], al
    DB 000h,000h ; 00006460 add byte ptr [eax], al
    DB 000h,000h ; 00006462 add byte ptr [eax], al
    DB 000h,000h ; 00006464 add byte ptr [eax], al
    DB 000h,000h ; 00006466 add byte ptr [eax], al
    DB 000h,000h ; 00006468 add byte ptr [eax], al
    DB 000h,000h ; 0000646A add byte ptr [eax], al
    DB 000h,000h ; 0000646C add byte ptr [eax], al
    DB 000h,000h ; 0000646E add byte ptr [eax], al
    DB 000h,000h ; 00006470 add byte ptr [eax], al
    DB 000h,000h ; 00006472 add byte ptr [eax], al
    DB 000h,000h ; 00006474 add byte ptr [eax], al
    DB 000h,000h ; 00006476 add byte ptr [eax], al
    DB 000h,000h ; 00006478 add byte ptr [eax], al
    DB 000h,000h ; 0000647A add byte ptr [eax], al
    DB 000h,000h ; 0000647C add byte ptr [eax], al
    DB 000h,000h ; 0000647E add byte ptr [eax], al
    DB 000h,000h ; 00006480 add byte ptr [eax], al
    DB 000h,000h ; 00006482 add byte ptr [eax], al
    DB 000h,000h ; 00006484 add byte ptr [eax], al
    DB 000h,000h ; 00006486 add byte ptr [eax], al
    DB 000h,000h ; 00006488 add byte ptr [eax], al
    DB 000h,000h ; 0000648A add byte ptr [eax], al
    DB 000h,000h ; 0000648C add byte ptr [eax], al
    DB 000h,000h ; 0000648E add byte ptr [eax], al
    DB 000h,000h ; 00006490 add byte ptr [eax], al
    DB 000h,000h ; 00006492 add byte ptr [eax], al
    DB 000h,000h ; 00006494 add byte ptr [eax], al
    DB 000h,000h ; 00006496 add byte ptr [eax], al
    DB 000h,000h ; 00006498 add byte ptr [eax], al
    DB 000h,000h ; 0000649A add byte ptr [eax], al
    DB 000h,000h ; 0000649C add byte ptr [eax], al
    DB 000h,000h ; 0000649E add byte ptr [eax], al
    DB 000h,000h ; 000064A0 add byte ptr [eax], al
    DB 000h,000h ; 000064A2 add byte ptr [eax], al
    DB 000h,000h ; 000064A4 add byte ptr [eax], al
    DB 000h,000h ; 000064A6 add byte ptr [eax], al
    DB 000h,000h ; 000064A8 add byte ptr [eax], al
    DB 000h,000h ; 000064AA add byte ptr [eax], al
    DB 000h,000h ; 000064AC add byte ptr [eax], al
    DB 000h,000h ; 000064AE add byte ptr [eax], al
    DB 000h,000h ; 000064B0 add byte ptr [eax], al
    DB 000h,000h ; 000064B2 add byte ptr [eax], al
    DB 000h,000h ; 000064B4 add byte ptr [eax], al
    DB 000h,000h ; 000064B6 add byte ptr [eax], al
    DB 000h,000h ; 000064B8 add byte ptr [eax], al
    DB 000h,000h ; 000064BA add byte ptr [eax], al
    DB 000h,000h ; 000064BC add byte ptr [eax], al
    DB 000h,000h ; 000064BE add byte ptr [eax], al
    DB 000h,000h ; 000064C0 add byte ptr [eax], al
    DB 000h,000h ; 000064C2 add byte ptr [eax], al
    DB 000h,000h ; 000064C4 add byte ptr [eax], al
    DB 000h,000h ; 000064C6 add byte ptr [eax], al
    DB 000h,000h ; 000064C8 add byte ptr [eax], al
    DB 000h,000h ; 000064CA add byte ptr [eax], al
    DB 000h,000h ; 000064CC add byte ptr [eax], al
    DB 000h,000h ; 000064CE add byte ptr [eax], al
    DB 000h,000h ; 000064D0 add byte ptr [eax], al
    DB 000h,000h ; 000064D2 add byte ptr [eax], al
    DB 000h,000h ; 000064D4 add byte ptr [eax], al
    DB 000h,000h ; 000064D6 add byte ptr [eax], al
    DB 000h,000h ; 000064D8 add byte ptr [eax], al
    DB 000h,000h ; 000064DA add byte ptr [eax], al
    DB 000h,000h ; 000064DC add byte ptr [eax], al
    DB 000h,000h ; 000064DE add byte ptr [eax], al
    DB 000h,000h ; 000064E0 add byte ptr [eax], al
    DB 000h,000h ; 000064E2 add byte ptr [eax], al
    DB 000h,000h ; 000064E4 add byte ptr [eax], al
    DB 000h,000h ; 000064E6 add byte ptr [eax], al
    DB 000h,000h ; 000064E8 add byte ptr [eax], al
    DB 000h,000h ; 000064EA add byte ptr [eax], al
    DB 000h,000h ; 000064EC add byte ptr [eax], al
    DB 000h,000h ; 000064EE add byte ptr [eax], al
    DB 000h,000h ; 000064F0 add byte ptr [eax], al
    DB 000h,000h ; 000064F2 add byte ptr [eax], al
    DB 000h,000h ; 000064F4 add byte ptr [eax], al
    DB 000h,000h ; 000064F6 add byte ptr [eax], al
    DB 000h,000h ; 000064F8 add byte ptr [eax], al
    DB 000h,000h ; 000064FA add byte ptr [eax], al
    DB 000h,000h ; 000064FC add byte ptr [eax], al
    DB 000h,000h ; 000064FE add byte ptr [eax], al
    DB 000h,000h ; 00006500 add byte ptr [eax], al
    DB 000h,000h ; 00006502 add byte ptr [eax], al
    DB 000h,000h ; 00006504 add byte ptr [eax], al
    DB 000h,000h ; 00006506 add byte ptr [eax], al
    DB 000h,000h ; 00006508 add byte ptr [eax], al
    DB 000h,000h ; 0000650A add byte ptr [eax], al
    DB 000h,000h ; 0000650C add byte ptr [eax], al
    DB 000h,000h ; 0000650E add byte ptr [eax], al
    DB 000h,000h ; 00006510 add byte ptr [eax], al
    DB 000h,000h ; 00006512 add byte ptr [eax], al
    DB 000h,000h ; 00006514 add byte ptr [eax], al
    DB 000h,000h ; 00006516 add byte ptr [eax], al
    DB 000h,000h ; 00006518 add byte ptr [eax], al
    DB 000h,000h ; 0000651A add byte ptr [eax], al
    DB 000h,000h ; 0000651C add byte ptr [eax], al
    DB 000h,000h ; 0000651E add byte ptr [eax], al
    DB 000h,000h ; 00006520 add byte ptr [eax], al
    DB 000h,000h ; 00006522 add byte ptr [eax], al
    DB 000h,000h ; 00006524 add byte ptr [eax], al
    DB 000h,000h ; 00006526 add byte ptr [eax], al
    DB 000h,000h ; 00006528 add byte ptr [eax], al
    DB 000h,000h ; 0000652A add byte ptr [eax], al
    DB 000h,000h ; 0000652C add byte ptr [eax], al
    DB 000h,000h ; 0000652E add byte ptr [eax], al
    DB 000h,000h ; 00006530 add byte ptr [eax], al
    DB 000h,000h ; 00006532 add byte ptr [eax], al
    DB 000h,000h ; 00006534 add byte ptr [eax], al
    DB 000h,000h ; 00006536 add byte ptr [eax], al
    DB 000h,000h ; 00006538 add byte ptr [eax], al
    DB 000h,000h ; 0000653A add byte ptr [eax], al
    DB 000h,000h ; 0000653C add byte ptr [eax], al
    DB 000h,000h ; 0000653E add byte ptr [eax], al
    DB 000h,000h ; 00006540 add byte ptr [eax], al
    DB 000h,000h ; 00006542 add byte ptr [eax], al
    DB 000h,000h ; 00006544 add byte ptr [eax], al
    DB 000h,000h ; 00006546 add byte ptr [eax], al
    DB 000h,000h ; 00006548 add byte ptr [eax], al
    DB 000h,000h ; 0000654A add byte ptr [eax], al
    DB 000h,000h ; 0000654C add byte ptr [eax], al
    DB 000h,000h ; 0000654E add byte ptr [eax], al
    DB 000h,000h ; 00006550 add byte ptr [eax], al
    DB 000h,000h ; 00006552 add byte ptr [eax], al
    DB 000h,000h ; 00006554 add byte ptr [eax], al
    DB 000h,000h ; 00006556 add byte ptr [eax], al
    DB 000h,000h ; 00006558 add byte ptr [eax], al
    DB 000h,000h ; 0000655A add byte ptr [eax], al
    DB 000h,000h ; 0000655C add byte ptr [eax], al
    DB 000h,000h ; 0000655E add byte ptr [eax], al
    DB 000h,000h ; 00006560 add byte ptr [eax], al
    DB 000h,000h ; 00006562 add byte ptr [eax], al
    DB 000h,000h ; 00006564 add byte ptr [eax], al
    DB 000h,000h ; 00006566 add byte ptr [eax], al
    DB 000h,000h ; 00006568 add byte ptr [eax], al
    DB 000h,000h ; 0000656A add byte ptr [eax], al
    DB 000h,000h ; 0000656C add byte ptr [eax], al
    DB 000h,000h ; 0000656E add byte ptr [eax], al
    DB 000h,000h ; 00006570 add byte ptr [eax], al
    DB 000h,000h ; 00006572 add byte ptr [eax], al
    DB 000h,000h ; 00006574 add byte ptr [eax], al
    DB 000h,000h ; 00006576 add byte ptr [eax], al
    DB 000h,000h ; 00006578 add byte ptr [eax], al
    DB 000h,000h ; 0000657A add byte ptr [eax], al
    DB 000h,000h ; 0000657C add byte ptr [eax], al
    DB 000h,000h ; 0000657E add byte ptr [eax], al
    DB 000h,000h ; 00006580 add byte ptr [eax], al
    DB 000h,000h ; 00006582 add byte ptr [eax], al
    DB 000h,000h ; 00006584 add byte ptr [eax], al
    DB 000h,000h ; 00006586 add byte ptr [eax], al
    DB 000h,000h ; 00006588 add byte ptr [eax], al
    DB 000h,000h ; 0000658A add byte ptr [eax], al
    DB 000h,000h ; 0000658C add byte ptr [eax], al
    DB 000h,000h ; 0000658E add byte ptr [eax], al
    DB 000h,000h ; 00006590 add byte ptr [eax], al
    DB 000h,000h ; 00006592 add byte ptr [eax], al
    DB 000h,000h ; 00006594 add byte ptr [eax], al
    DB 000h,000h ; 00006596 add byte ptr [eax], al
    DB 000h,000h ; 00006598 add byte ptr [eax], al
    DB 000h,000h ; 0000659A add byte ptr [eax], al
    DB 000h,000h ; 0000659C add byte ptr [eax], al
    DB 000h,000h ; 0000659E add byte ptr [eax], al
    DB 000h,000h ; 000065A0 add byte ptr [eax], al
    DB 000h,000h ; 000065A2 add byte ptr [eax], al
    DB 000h,000h ; 000065A4 add byte ptr [eax], al
    DB 000h,000h ; 000065A6 add byte ptr [eax], al
    DB 000h,000h ; 000065A8 add byte ptr [eax], al
    DB 000h,000h ; 000065AA add byte ptr [eax], al
    DB 000h,000h ; 000065AC add byte ptr [eax], al
    DB 000h,000h ; 000065AE add byte ptr [eax], al
    DB 000h,000h ; 000065B0 add byte ptr [eax], al
    DB 000h,000h ; 000065B2 add byte ptr [eax], al
    DB 000h,000h ; 000065B4 add byte ptr [eax], al
    DB 000h,000h ; 000065B6 add byte ptr [eax], al
    DB 000h,000h ; 000065B8 add byte ptr [eax], al
    DB 000h,000h ; 000065BA add byte ptr [eax], al
    DB 000h,000h ; 000065BC add byte ptr [eax], al
    DB 000h,000h ; 000065BE add byte ptr [eax], al
    DB 000h,000h ; 000065C0 add byte ptr [eax], al
    DB 000h,000h ; 000065C2 add byte ptr [eax], al
    DB 000h,000h ; 000065C4 add byte ptr [eax], al
    DB 000h,000h ; 000065C6 add byte ptr [eax], al
    DB 000h,000h ; 000065C8 add byte ptr [eax], al
    DB 000h,000h ; 000065CA add byte ptr [eax], al
    DB 000h,000h ; 000065CC add byte ptr [eax], al
    DB 000h,000h ; 000065CE add byte ptr [eax], al
    DB 000h,000h ; 000065D0 add byte ptr [eax], al
    DB 000h,000h ; 000065D2 add byte ptr [eax], al
    DB 000h,000h ; 000065D4 add byte ptr [eax], al
    DB 000h,000h ; 000065D6 add byte ptr [eax], al
    DB 000h,000h ; 000065D8 add byte ptr [eax], al
    DB 000h,000h ; 000065DA add byte ptr [eax], al
    DB 000h,000h ; 000065DC add byte ptr [eax], al
    DB 000h,000h ; 000065DE add byte ptr [eax], al
    DB 000h,000h ; 000065E0 add byte ptr [eax], al
    DB 000h,000h ; 000065E2 add byte ptr [eax], al
    DB 000h,000h ; 000065E4 add byte ptr [eax], al
    DB 000h,000h ; 000065E6 add byte ptr [eax], al
    DB 000h,000h ; 000065E8 add byte ptr [eax], al
    DB 000h,000h ; 000065EA add byte ptr [eax], al
    DB 000h,000h ; 000065EC add byte ptr [eax], al
    DB 000h,000h ; 000065EE add byte ptr [eax], al
    DB 000h,000h ; 000065F0 add byte ptr [eax], al
    DB 000h,000h ; 000065F2 add byte ptr [eax], al
    DB 000h,000h ; 000065F4 add byte ptr [eax], al
    DB 000h,000h ; 000065F6 add byte ptr [eax], al
    DB 000h,000h ; 000065F8 add byte ptr [eax], al
    DB 000h,000h ; 000065FA add byte ptr [eax], al
    DB 000h,000h ; 000065FC add byte ptr [eax], al
    DB 000h,000h ; 000065FE add byte ptr [eax], al
    DB 000h,000h ; 00006600 add byte ptr [eax], al
    DB 000h,000h ; 00006602 add byte ptr [eax], al
    DB 000h,000h ; 00006604 add byte ptr [eax], al
    DB 000h,000h ; 00006606 add byte ptr [eax], al
    DB 000h,000h ; 00006608 add byte ptr [eax], al
    DB 000h,000h ; 0000660A add byte ptr [eax], al
    DB 000h,000h ; 0000660C add byte ptr [eax], al
    DB 000h,000h ; 0000660E add byte ptr [eax], al
    DB 000h,000h ; 00006610 add byte ptr [eax], al
    DB 000h,000h ; 00006612 add byte ptr [eax], al
    DB 000h,000h ; 00006614 add byte ptr [eax], al
    DB 000h,000h ; 00006616 add byte ptr [eax], al
    DB 000h,000h ; 00006618 add byte ptr [eax], al
    DB 000h,000h ; 0000661A add byte ptr [eax], al
    DB 000h,000h ; 0000661C add byte ptr [eax], al
    DB 000h,000h ; 0000661E add byte ptr [eax], al
    DB 000h,000h ; 00006620 add byte ptr [eax], al
    DB 000h,000h ; 00006622 add byte ptr [eax], al
    DB 000h,000h ; 00006624 add byte ptr [eax], al
    DB 000h,000h ; 00006626 add byte ptr [eax], al
    DB 000h,000h ; 00006628 add byte ptr [eax], al
    DB 000h,000h ; 0000662A add byte ptr [eax], al
    DB 000h,000h ; 0000662C add byte ptr [eax], al
    DB 000h,000h ; 0000662E add byte ptr [eax], al
    DB 000h,000h ; 00006630 add byte ptr [eax], al
    DB 000h,000h ; 00006632 add byte ptr [eax], al
    DB 000h,000h ; 00006634 add byte ptr [eax], al
    DB 000h,000h ; 00006636 add byte ptr [eax], al
    DB 000h,000h ; 00006638 add byte ptr [eax], al
    DB 000h,000h ; 0000663A add byte ptr [eax], al
    DB 000h,000h ; 0000663C add byte ptr [eax], al
    DB 000h,000h ; 0000663E add byte ptr [eax], al
    DB 000h,000h ; 00006640 add byte ptr [eax], al
    DB 000h,000h ; 00006642 add byte ptr [eax], al
    DB 000h,000h ; 00006644 add byte ptr [eax], al
    DB 000h,000h ; 00006646 add byte ptr [eax], al
    DB 000h,000h ; 00006648 add byte ptr [eax], al
    DB 000h,000h ; 0000664A add byte ptr [eax], al
    DB 000h,000h ; 0000664C add byte ptr [eax], al
    DB 000h,000h ; 0000664E add byte ptr [eax], al
    DB 000h,000h ; 00006650 add byte ptr [eax], al
    DB 000h,000h ; 00006652 add byte ptr [eax], al
    DB 000h,000h ; 00006654 add byte ptr [eax], al
    DB 000h,000h ; 00006656 add byte ptr [eax], al
    DB 000h,000h ; 00006658 add byte ptr [eax], al
    DB 000h,000h ; 0000665A add byte ptr [eax], al
    DB 000h,000h ; 0000665C add byte ptr [eax], al
    DB 000h,000h ; 0000665E add byte ptr [eax], al
    DB 000h,000h ; 00006660 add byte ptr [eax], al
    DB 000h,000h ; 00006662 add byte ptr [eax], al
    DB 000h,000h ; 00006664 add byte ptr [eax], al
    DB 000h,000h ; 00006666 add byte ptr [eax], al
    DB 000h,000h ; 00006668 add byte ptr [eax], al
    DB 000h,000h ; 0000666A add byte ptr [eax], al
    DB 000h,000h ; 0000666C add byte ptr [eax], al
    DB 000h,000h ; 0000666E add byte ptr [eax], al
    DB 000h,000h ; 00006670 add byte ptr [eax], al
    DB 000h,000h ; 00006672 add byte ptr [eax], al
    DB 000h,000h ; 00006674 add byte ptr [eax], al
    DB 000h,000h ; 00006676 add byte ptr [eax], al
    DB 000h,000h ; 00006678 add byte ptr [eax], al
    DB 000h,000h ; 0000667A add byte ptr [eax], al
    DB 000h,000h ; 0000667C add byte ptr [eax], al
    DB 000h,000h ; 0000667E add byte ptr [eax], al
    DB 000h,000h ; 00006680 add byte ptr [eax], al
    DB 000h,000h ; 00006682 add byte ptr [eax], al
    DB 000h,000h ; 00006684 add byte ptr [eax], al
    DB 000h,000h ; 00006686 add byte ptr [eax], al
    DB 000h,000h ; 00006688 add byte ptr [eax], al
    DB 000h,000h ; 0000668A add byte ptr [eax], al
    DB 000h,000h ; 0000668C add byte ptr [eax], al
    DB 000h,000h ; 0000668E add byte ptr [eax], al
    DB 000h,000h ; 00006690 add byte ptr [eax], al
    DB 000h,000h ; 00006692 add byte ptr [eax], al
    DB 000h,000h ; 00006694 add byte ptr [eax], al
    DB 000h,000h ; 00006696 add byte ptr [eax], al
    DB 000h,000h ; 00006698 add byte ptr [eax], al
    DB 000h,000h ; 0000669A add byte ptr [eax], al
    DB 000h,000h ; 0000669C add byte ptr [eax], al
    DB 000h,000h ; 0000669E add byte ptr [eax], al
    DB 000h,000h ; 000066A0 add byte ptr [eax], al
    DB 000h,000h ; 000066A2 add byte ptr [eax], al
    DB 000h,000h ; 000066A4 add byte ptr [eax], al
    DB 000h,000h ; 000066A6 add byte ptr [eax], al
    DB 000h,000h ; 000066A8 add byte ptr [eax], al
    DB 000h,000h ; 000066AA add byte ptr [eax], al
    DB 000h,000h ; 000066AC add byte ptr [eax], al
    DB 000h,000h ; 000066AE add byte ptr [eax], al
    DB 000h,000h ; 000066B0 add byte ptr [eax], al
    DB 000h,000h ; 000066B2 add byte ptr [eax], al
    DB 000h,000h ; 000066B4 add byte ptr [eax], al
    DB 000h,000h ; 000066B6 add byte ptr [eax], al
    DB 000h,000h ; 000066B8 add byte ptr [eax], al
    DB 000h,000h ; 000066BA add byte ptr [eax], al
    DB 000h,000h ; 000066BC add byte ptr [eax], al
    DB 000h,000h ; 000066BE add byte ptr [eax], al
    DB 000h,000h ; 000066C0 add byte ptr [eax], al
    DB 000h,000h ; 000066C2 add byte ptr [eax], al
    DB 000h,000h ; 000066C4 add byte ptr [eax], al
    DB 000h,000h ; 000066C6 add byte ptr [eax], al
    DB 000h,000h ; 000066C8 add byte ptr [eax], al
    DB 000h,000h ; 000066CA add byte ptr [eax], al
    DB 000h,000h ; 000066CC add byte ptr [eax], al
    DB 000h,000h ; 000066CE add byte ptr [eax], al
    DB 000h,000h ; 000066D0 add byte ptr [eax], al
    DB 000h,000h ; 000066D2 add byte ptr [eax], al
    DB 000h,000h ; 000066D4 add byte ptr [eax], al
    DB 000h,000h ; 000066D6 add byte ptr [eax], al
    DB 000h,000h ; 000066D8 add byte ptr [eax], al
    DB 000h,000h ; 000066DA add byte ptr [eax], al
    DB 000h,000h ; 000066DC add byte ptr [eax], al
    DB 000h,000h ; 000066DE add byte ptr [eax], al
    DB 000h,000h ; 000066E0 add byte ptr [eax], al
    DB 000h,000h ; 000066E2 add byte ptr [eax], al
    DB 000h,000h ; 000066E4 add byte ptr [eax], al
    DB 000h,000h ; 000066E6 add byte ptr [eax], al
    DB 000h,000h ; 000066E8 add byte ptr [eax], al
    DB 000h,000h ; 000066EA add byte ptr [eax], al
    DB 000h,000h ; 000066EC add byte ptr [eax], al
    DB 000h,000h ; 000066EE add byte ptr [eax], al
    DB 000h,000h ; 000066F0 add byte ptr [eax], al
    DB 000h,000h ; 000066F2 add byte ptr [eax], al
    DB 000h,000h ; 000066F4 add byte ptr [eax], al
    DB 000h,000h ; 000066F6 add byte ptr [eax], al
    DB 000h,000h ; 000066F8 add byte ptr [eax], al
    DB 000h,000h ; 000066FA add byte ptr [eax], al
    DB 000h,000h ; 000066FC add byte ptr [eax], al
    DB 000h,000h ; 000066FE add byte ptr [eax], al
    DB 000h,000h ; 00006700 add byte ptr [eax], al
    DB 000h,000h ; 00006702 add byte ptr [eax], al
    DB 000h,000h ; 00006704 add byte ptr [eax], al
    DB 000h,000h ; 00006706 add byte ptr [eax], al
    DB 000h,000h ; 00006708 add byte ptr [eax], al
    DB 000h,000h ; 0000670A add byte ptr [eax], al
    DB 000h,000h ; 0000670C add byte ptr [eax], al
    DB 000h,000h ; 0000670E add byte ptr [eax], al
    DB 000h,000h ; 00006710 add byte ptr [eax], al
    DB 000h,000h ; 00006712 add byte ptr [eax], al
    DB 000h,000h ; 00006714 add byte ptr [eax], al
    DB 000h,000h ; 00006716 add byte ptr [eax], al
    DB 000h,000h ; 00006718 add byte ptr [eax], al
    DB 000h,000h ; 0000671A add byte ptr [eax], al
    DB 000h,000h ; 0000671C add byte ptr [eax], al
    DB 000h,000h ; 0000671E add byte ptr [eax], al
    DB 000h,000h ; 00006720 add byte ptr [eax], al
    DB 000h,000h ; 00006722 add byte ptr [eax], al
    DB 000h,000h ; 00006724 add byte ptr [eax], al
    DB 000h,000h ; 00006726 add byte ptr [eax], al
    DB 000h,000h ; 00006728 add byte ptr [eax], al
    DB 000h,000h ; 0000672A add byte ptr [eax], al
    DB 000h,000h ; 0000672C add byte ptr [eax], al
    DB 000h,000h ; 0000672E add byte ptr [eax], al
    DB 000h,000h ; 00006730 add byte ptr [eax], al
    DB 000h,000h ; 00006732 add byte ptr [eax], al
    DB 000h,000h ; 00006734 add byte ptr [eax], al
    DB 000h,000h ; 00006736 add byte ptr [eax], al
    DB 000h,000h ; 00006738 add byte ptr [eax], al
    DB 000h,000h ; 0000673A add byte ptr [eax], al
    DB 000h,000h ; 0000673C add byte ptr [eax], al
    DB 000h,000h ; 0000673E add byte ptr [eax], al
    DB 000h,000h ; 00006740 add byte ptr [eax], al
    DB 000h,000h ; 00006742 add byte ptr [eax], al
    DB 000h,000h ; 00006744 add byte ptr [eax], al
    DB 000h,000h ; 00006746 add byte ptr [eax], al
    DB 000h,000h ; 00006748 add byte ptr [eax], al
    DB 000h,000h ; 0000674A add byte ptr [eax], al
    DB 000h,000h ; 0000674C add byte ptr [eax], al
    DB 000h,000h ; 0000674E add byte ptr [eax], al
    DB 000h,000h ; 00006750 add byte ptr [eax], al
    DB 000h,000h ; 00006752 add byte ptr [eax], al
    DB 000h,000h ; 00006754 add byte ptr [eax], al
    DB 000h,000h ; 00006756 add byte ptr [eax], al
    DB 000h,000h ; 00006758 add byte ptr [eax], al
    DB 000h,000h ; 0000675A add byte ptr [eax], al
    DB 000h,000h ; 0000675C add byte ptr [eax], al
    DB 000h,000h ; 0000675E add byte ptr [eax], al
    DB 000h,000h ; 00006760 add byte ptr [eax], al
    DB 000h,000h ; 00006762 add byte ptr [eax], al
    DB 000h,000h ; 00006764 add byte ptr [eax], al
    DB 000h,000h ; 00006766 add byte ptr [eax], al
    DB 000h,000h ; 00006768 add byte ptr [eax], al
    DB 000h,000h ; 0000676A add byte ptr [eax], al
    DB 000h,000h ; 0000676C add byte ptr [eax], al
    DB 000h,000h ; 0000676E add byte ptr [eax], al
    DB 000h,000h ; 00006770 add byte ptr [eax], al
    DB 000h,000h ; 00006772 add byte ptr [eax], al
    DB 000h,000h ; 00006774 add byte ptr [eax], al
    DB 000h,000h ; 00006776 add byte ptr [eax], al
    DB 000h,000h ; 00006778 add byte ptr [eax], al
    DB 000h,000h ; 0000677A add byte ptr [eax], al
    DB 000h,000h ; 0000677C add byte ptr [eax], al
    DB 000h,000h ; 0000677E add byte ptr [eax], al
    DB 000h,000h ; 00006780 add byte ptr [eax], al
    DB 000h,000h ; 00006782 add byte ptr [eax], al
    DB 000h,000h ; 00006784 add byte ptr [eax], al
    DB 000h,000h ; 00006786 add byte ptr [eax], al
    DB 000h,000h ; 00006788 add byte ptr [eax], al
    DB 000h,000h ; 0000678A add byte ptr [eax], al
    DB 000h,000h ; 0000678C add byte ptr [eax], al
    DB 000h,000h ; 0000678E add byte ptr [eax], al
    DB 000h,000h ; 00006790 add byte ptr [eax], al
    DB 000h,000h ; 00006792 add byte ptr [eax], al
    DB 000h,000h ; 00006794 add byte ptr [eax], al
    DB 000h,000h ; 00006796 add byte ptr [eax], al
    DB 000h,000h ; 00006798 add byte ptr [eax], al
    DB 000h,000h ; 0000679A add byte ptr [eax], al
    DB 000h,000h ; 0000679C add byte ptr [eax], al
    DB 000h,000h ; 0000679E add byte ptr [eax], al
    DB 000h,000h ; 000067A0 add byte ptr [eax], al
    DB 000h,000h ; 000067A2 add byte ptr [eax], al
    DB 000h,000h ; 000067A4 add byte ptr [eax], al
    DB 000h,000h ; 000067A6 add byte ptr [eax], al
    DB 000h,000h ; 000067A8 add byte ptr [eax], al
    DB 000h,000h ; 000067AA add byte ptr [eax], al
    DB 000h,000h ; 000067AC add byte ptr [eax], al
    DB 000h,000h ; 000067AE add byte ptr [eax], al
    DB 000h,000h ; 000067B0 add byte ptr [eax], al
    DB 000h,000h ; 000067B2 add byte ptr [eax], al
    DB 000h,000h ; 000067B4 add byte ptr [eax], al
    DB 000h,000h ; 000067B6 add byte ptr [eax], al
    DB 000h,000h ; 000067B8 add byte ptr [eax], al
    DB 000h,000h ; 000067BA add byte ptr [eax], al
    DB 000h,000h ; 000067BC add byte ptr [eax], al
    DB 000h,000h ; 000067BE add byte ptr [eax], al
    DB 000h,000h ; 000067C0 add byte ptr [eax], al
    DB 000h,000h ; 000067C2 add byte ptr [eax], al
    DB 000h,000h ; 000067C4 add byte ptr [eax], al
    DB 000h,000h ; 000067C6 add byte ptr [eax], al
    DB 000h,000h ; 000067C8 add byte ptr [eax], al
    DB 000h,000h ; 000067CA add byte ptr [eax], al
    DB 000h,000h ; 000067CC add byte ptr [eax], al
    DB 000h,000h ; 000067CE add byte ptr [eax], al
    DB 000h,000h ; 000067D0 add byte ptr [eax], al
    DB 000h,000h ; 000067D2 add byte ptr [eax], al
    DB 000h,000h ; 000067D4 add byte ptr [eax], al
    DB 000h,000h ; 000067D6 add byte ptr [eax], al
    DB 000h,000h ; 000067D8 add byte ptr [eax], al
    DB 000h,000h ; 000067DA add byte ptr [eax], al
    DB 000h,000h ; 000067DC add byte ptr [eax], al
    DB 000h,000h ; 000067DE add byte ptr [eax], al
    DB 000h,000h ; 000067E0 add byte ptr [eax], al
    DB 000h,000h ; 000067E2 add byte ptr [eax], al
    DB 000h,000h ; 000067E4 add byte ptr [eax], al
    DB 000h,000h ; 000067E6 add byte ptr [eax], al
    DB 000h,000h ; 000067E8 add byte ptr [eax], al
    DB 000h,000h ; 000067EA add byte ptr [eax], al
    DB 000h,000h ; 000067EC add byte ptr [eax], al
    DB 000h,000h ; 000067EE add byte ptr [eax], al
    DB 000h,000h ; 000067F0 add byte ptr [eax], al
    DB 000h,000h ; 000067F2 add byte ptr [eax], al
    DB 000h,000h ; 000067F4 add byte ptr [eax], al
    DB 000h,000h ; 000067F6 add byte ptr [eax], al
    DB 000h,000h ; 000067F8 add byte ptr [eax], al
    DB 000h,000h ; 000067FA add byte ptr [eax], al
    DB 000h,000h ; 000067FC add byte ptr [eax], al
    DB 000h,000h ; 000067FE add byte ptr [eax], al
    DB 000h,000h ; 00006800 add byte ptr [eax], al
    DB 000h,000h ; 00006802 add byte ptr [eax], al
    DB 000h,000h ; 00006804 add byte ptr [eax], al
    DB 000h,000h ; 00006806 add byte ptr [eax], al
    DB 000h,000h ; 00006808 add byte ptr [eax], al
    DB 000h,000h ; 0000680A add byte ptr [eax], al
    DB 000h,000h ; 0000680C add byte ptr [eax], al
    DB 000h,000h ; 0000680E add byte ptr [eax], al
    DB 000h,000h ; 00006810 add byte ptr [eax], al
    DB 000h,000h ; 00006812 add byte ptr [eax], al
    DB 000h,000h ; 00006814 add byte ptr [eax], al
    DB 000h,000h ; 00006816 add byte ptr [eax], al
    DB 000h,000h ; 00006818 add byte ptr [eax], al
    DB 000h,000h ; 0000681A add byte ptr [eax], al
    DB 000h,000h ; 0000681C add byte ptr [eax], al
    DB 000h,000h ; 0000681E add byte ptr [eax], al
    DB 000h,000h ; 00006820 add byte ptr [eax], al
    DB 000h,000h ; 00006822 add byte ptr [eax], al
    DB 000h,000h ; 00006824 add byte ptr [eax], al
    DB 000h,000h ; 00006826 add byte ptr [eax], al
    DB 000h,000h ; 00006828 add byte ptr [eax], al
    DB 000h,000h ; 0000682A add byte ptr [eax], al
    DB 000h,000h ; 0000682C add byte ptr [eax], al
    DB 000h,000h ; 0000682E add byte ptr [eax], al
    DB 000h,000h ; 00006830 add byte ptr [eax], al
    DB 000h,000h ; 00006832 add byte ptr [eax], al
    DB 000h,000h ; 00006834 add byte ptr [eax], al
    DB 000h,000h ; 00006836 add byte ptr [eax], al
    DB 000h,000h ; 00006838 add byte ptr [eax], al
    DB 000h,000h ; 0000683A add byte ptr [eax], al
    DB 000h,000h ; 0000683C add byte ptr [eax], al
    DB 000h,000h ; 0000683E add byte ptr [eax], al
    DB 000h,000h ; 00006840 add byte ptr [eax], al
    DB 000h,000h ; 00006842 add byte ptr [eax], al
    DB 000h,000h ; 00006844 add byte ptr [eax], al
    DB 000h,000h ; 00006846 add byte ptr [eax], al
    DB 000h,000h ; 00006848 add byte ptr [eax], al
    DB 000h,000h ; 0000684A add byte ptr [eax], al
    DB 000h,000h ; 0000684C add byte ptr [eax], al
    DB 000h,000h ; 0000684E add byte ptr [eax], al
    DB 000h,000h ; 00006850 add byte ptr [eax], al
    DB 000h,000h ; 00006852 add byte ptr [eax], al
    DB 000h,000h ; 00006854 add byte ptr [eax], al
    DB 000h,000h ; 00006856 add byte ptr [eax], al
    DB 000h,000h ; 00006858 add byte ptr [eax], al
    DB 000h,000h ; 0000685A add byte ptr [eax], al
    DB 000h,000h ; 0000685C add byte ptr [eax], al
    DB 000h,000h ; 0000685E add byte ptr [eax], al
    DB 000h,000h ; 00006860 add byte ptr [eax], al
    DB 000h,000h ; 00006862 add byte ptr [eax], al
    DB 000h,000h ; 00006864 add byte ptr [eax], al
    DB 000h,000h ; 00006866 add byte ptr [eax], al
    DB 000h,000h ; 00006868 add byte ptr [eax], al
    DB 000h,000h ; 0000686A add byte ptr [eax], al
    DB 000h,000h ; 0000686C add byte ptr [eax], al
    DB 000h,000h ; 0000686E add byte ptr [eax], al
    DB 000h,000h ; 00006870 add byte ptr [eax], al
    DB 000h,000h ; 00006872 add byte ptr [eax], al
    DB 000h,000h ; 00006874 add byte ptr [eax], al
    DB 000h,000h ; 00006876 add byte ptr [eax], al
    DB 000h,000h ; 00006878 add byte ptr [eax], al
    DB 000h,000h ; 0000687A add byte ptr [eax], al
    DB 000h,000h ; 0000687C add byte ptr [eax], al
    DB 000h,000h ; 0000687E add byte ptr [eax], al
    DB 000h,000h ; 00006880 add byte ptr [eax], al
    DB 000h,000h ; 00006882 add byte ptr [eax], al
    DB 000h,000h ; 00006884 add byte ptr [eax], al
    DB 000h,000h ; 00006886 add byte ptr [eax], al
    DB 000h,000h ; 00006888 add byte ptr [eax], al
    DB 000h,000h ; 0000688A add byte ptr [eax], al
    DB 000h,000h ; 0000688C add byte ptr [eax], al
    DB 000h,000h ; 0000688E add byte ptr [eax], al
    DB 000h,000h ; 00006890 add byte ptr [eax], al
    DB 000h,000h ; 00006892 add byte ptr [eax], al
    DB 000h,000h ; 00006894 add byte ptr [eax], al
    DB 000h,000h ; 00006896 add byte ptr [eax], al
    DB 000h,000h ; 00006898 add byte ptr [eax], al
    DB 000h,000h ; 0000689A add byte ptr [eax], al
    DB 000h,000h ; 0000689C add byte ptr [eax], al
    DB 000h,000h ; 0000689E add byte ptr [eax], al
    DB 000h,000h ; 000068A0 add byte ptr [eax], al
    DB 000h,000h ; 000068A2 add byte ptr [eax], al
    DB 000h,000h ; 000068A4 add byte ptr [eax], al
    DB 000h,000h ; 000068A6 add byte ptr [eax], al
    DB 000h,000h ; 000068A8 add byte ptr [eax], al
    DB 000h,000h ; 000068AA add byte ptr [eax], al
    DB 000h,000h ; 000068AC add byte ptr [eax], al
    DB 000h,000h ; 000068AE add byte ptr [eax], al
    DB 000h,000h ; 000068B0 add byte ptr [eax], al
    DB 000h,000h ; 000068B2 add byte ptr [eax], al
    DB 000h,000h ; 000068B4 add byte ptr [eax], al
    DB 000h,000h ; 000068B6 add byte ptr [eax], al
    DB 000h,000h ; 000068B8 add byte ptr [eax], al
    DB 000h,000h ; 000068BA add byte ptr [eax], al
    DB 000h,000h ; 000068BC add byte ptr [eax], al
    DB 000h,000h ; 000068BE add byte ptr [eax], al
    DB 000h,000h ; 000068C0 add byte ptr [eax], al
    DB 000h,000h ; 000068C2 add byte ptr [eax], al
    DB 000h,000h ; 000068C4 add byte ptr [eax], al
    DB 000h,000h ; 000068C6 add byte ptr [eax], al
    DB 000h,000h ; 000068C8 add byte ptr [eax], al
    DB 000h,000h ; 000068CA add byte ptr [eax], al
    DB 000h,000h ; 000068CC add byte ptr [eax], al
    DB 000h,000h ; 000068CE add byte ptr [eax], al
    DB 000h,000h ; 000068D0 add byte ptr [eax], al
    DB 000h,000h ; 000068D2 add byte ptr [eax], al
    DB 000h,000h ; 000068D4 add byte ptr [eax], al
    DB 000h,000h ; 000068D6 add byte ptr [eax], al
    DB 000h,000h ; 000068D8 add byte ptr [eax], al
    DB 000h,000h ; 000068DA add byte ptr [eax], al
    DB 000h,000h ; 000068DC add byte ptr [eax], al
    DB 000h,000h ; 000068DE add byte ptr [eax], al
    DB 000h,000h ; 000068E0 add byte ptr [eax], al
    DB 000h,000h ; 000068E2 add byte ptr [eax], al
    DB 000h,000h ; 000068E4 add byte ptr [eax], al
    DB 000h,000h ; 000068E6 add byte ptr [eax], al
    DB 000h,000h ; 000068E8 add byte ptr [eax], al
    DB 000h,000h ; 000068EA add byte ptr [eax], al
    DB 000h,000h ; 000068EC add byte ptr [eax], al
    DB 000h,000h ; 000068EE add byte ptr [eax], al
    DB 000h,000h ; 000068F0 add byte ptr [eax], al
    DB 000h,000h ; 000068F2 add byte ptr [eax], al
    DB 000h,000h ; 000068F4 add byte ptr [eax], al
    DB 000h,000h ; 000068F6 add byte ptr [eax], al
    DB 000h,000h ; 000068F8 add byte ptr [eax], al
    DB 000h,000h ; 000068FA add byte ptr [eax], al
    DB 000h,000h ; 000068FC add byte ptr [eax], al
    DB 000h,000h ; 000068FE add byte ptr [eax], al
    DB 000h,000h ; 00006900 add byte ptr [eax], al
    DB 000h,000h ; 00006902 add byte ptr [eax], al
    DB 000h,000h ; 00006904 add byte ptr [eax], al
    DB 000h,000h ; 00006906 add byte ptr [eax], al
    DB 000h,000h ; 00006908 add byte ptr [eax], al
    DB 000h,000h ; 0000690A add byte ptr [eax], al
    DB 000h,000h ; 0000690C add byte ptr [eax], al
    DB 000h,000h ; 0000690E add byte ptr [eax], al
    DB 000h,000h ; 00006910 add byte ptr [eax], al
    DB 000h,000h ; 00006912 add byte ptr [eax], al
    DB 000h,000h ; 00006914 add byte ptr [eax], al
    DB 000h,000h ; 00006916 add byte ptr [eax], al
    DB 000h,000h ; 00006918 add byte ptr [eax], al
    DB 000h,000h ; 0000691A add byte ptr [eax], al
    DB 000h,000h ; 0000691C add byte ptr [eax], al
    DB 000h,000h ; 0000691E add byte ptr [eax], al
    DB 000h,000h ; 00006920 add byte ptr [eax], al
    DB 000h,000h ; 00006922 add byte ptr [eax], al
    DB 000h,000h ; 00006924 add byte ptr [eax], al
    DB 000h,000h ; 00006926 add byte ptr [eax], al
    DB 000h,000h ; 00006928 add byte ptr [eax], al
    DB 000h,000h ; 0000692A add byte ptr [eax], al
    DB 000h,000h ; 0000692C add byte ptr [eax], al
    DB 000h,000h ; 0000692E add byte ptr [eax], al
    DB 000h,000h ; 00006930 add byte ptr [eax], al
    DB 000h,000h ; 00006932 add byte ptr [eax], al
    DB 000h,000h ; 00006934 add byte ptr [eax], al
    DB 000h,000h ; 00006936 add byte ptr [eax], al
    DB 000h,000h ; 00006938 add byte ptr [eax], al
    DB 000h,000h ; 0000693A add byte ptr [eax], al
    DB 000h,000h ; 0000693C add byte ptr [eax], al
    DB 000h,000h ; 0000693E add byte ptr [eax], al
    DB 000h,000h ; 00006940 add byte ptr [eax], al
    DB 000h,000h ; 00006942 add byte ptr [eax], al
    DB 000h,000h ; 00006944 add byte ptr [eax], al
    DB 000h,000h ; 00006946 add byte ptr [eax], al
    DB 000h,000h ; 00006948 add byte ptr [eax], al
    DB 000h,000h ; 0000694A add byte ptr [eax], al
    DB 000h,000h ; 0000694C add byte ptr [eax], al
    DB 000h,000h ; 0000694E add byte ptr [eax], al
    DB 000h,000h ; 00006950 add byte ptr [eax], al
    DB 000h,000h ; 00006952 add byte ptr [eax], al
    DB 000h,000h ; 00006954 add byte ptr [eax], al
    DB 000h,000h ; 00006956 add byte ptr [eax], al
    DB 000h,000h ; 00006958 add byte ptr [eax], al
    DB 000h,000h ; 0000695A add byte ptr [eax], al
    DB 000h,000h ; 0000695C add byte ptr [eax], al
    DB 000h,000h ; 0000695E add byte ptr [eax], al
    DB 000h,000h ; 00006960 add byte ptr [eax], al
    DB 000h,000h ; 00006962 add byte ptr [eax], al
    DB 000h,000h ; 00006964 add byte ptr [eax], al
    DB 000h,000h ; 00006966 add byte ptr [eax], al
    DB 000h,000h ; 00006968 add byte ptr [eax], al
    DB 000h,000h ; 0000696A add byte ptr [eax], al
    DB 000h,000h ; 0000696C add byte ptr [eax], al
    DB 000h,000h ; 0000696E add byte ptr [eax], al
    DB 000h,000h ; 00006970 add byte ptr [eax], al
    DB 000h,000h ; 00006972 add byte ptr [eax], al
    DB 000h,000h ; 00006974 add byte ptr [eax], al
    DB 000h,000h ; 00006976 add byte ptr [eax], al
    DB 000h,000h ; 00006978 add byte ptr [eax], al
    DB 000h,000h ; 0000697A add byte ptr [eax], al
    DB 000h,000h ; 0000697C add byte ptr [eax], al
    DB 000h,000h ; 0000697E add byte ptr [eax], al
    DB 000h,000h ; 00006980 add byte ptr [eax], al
    DB 000h,000h ; 00006982 add byte ptr [eax], al
    DB 000h,000h ; 00006984 add byte ptr [eax], al
    DB 000h,000h ; 00006986 add byte ptr [eax], al
    DB 000h,000h ; 00006988 add byte ptr [eax], al
    DB 000h,000h ; 0000698A add byte ptr [eax], al
    DB 000h,000h ; 0000698C add byte ptr [eax], al
    DB 000h,000h ; 0000698E add byte ptr [eax], al
    DB 000h,000h ; 00006990 add byte ptr [eax], al
    DB 000h,000h ; 00006992 add byte ptr [eax], al
    DB 000h,000h ; 00006994 add byte ptr [eax], al
    DB 000h,000h ; 00006996 add byte ptr [eax], al
    DB 000h,000h ; 00006998 add byte ptr [eax], al
    DB 000h,000h ; 0000699A add byte ptr [eax], al
    DB 000h,000h ; 0000699C add byte ptr [eax], al
    DB 000h,000h ; 0000699E add byte ptr [eax], al
    DB 000h,000h ; 000069A0 add byte ptr [eax], al
    DB 000h,000h ; 000069A2 add byte ptr [eax], al
    DB 000h,000h ; 000069A4 add byte ptr [eax], al
    DB 000h,000h ; 000069A6 add byte ptr [eax], al
    DB 000h,000h ; 000069A8 add byte ptr [eax], al
    DB 000h,000h ; 000069AA add byte ptr [eax], al
    DB 000h,000h ; 000069AC add byte ptr [eax], al
    DB 000h,000h ; 000069AE add byte ptr [eax], al
    DB 000h,000h ; 000069B0 add byte ptr [eax], al
    DB 000h,000h ; 000069B2 add byte ptr [eax], al
    DB 000h,000h ; 000069B4 add byte ptr [eax], al
    DB 000h,000h ; 000069B6 add byte ptr [eax], al
    DB 000h,000h ; 000069B8 add byte ptr [eax], al
    DB 000h,000h ; 000069BA add byte ptr [eax], al
    DB 000h,000h ; 000069BC add byte ptr [eax], al
    DB 000h,000h ; 000069BE add byte ptr [eax], al
    DB 000h,000h ; 000069C0 add byte ptr [eax], al
    DB 000h,000h ; 000069C2 add byte ptr [eax], al
    DB 000h,000h ; 000069C4 add byte ptr [eax], al
    DB 000h,000h ; 000069C6 add byte ptr [eax], al
    DB 000h,000h ; 000069C8 add byte ptr [eax], al
    DB 000h,000h ; 000069CA add byte ptr [eax], al
    DB 000h,000h ; 000069CC add byte ptr [eax], al
    DB 000h,000h ; 000069CE add byte ptr [eax], al
    DB 000h,000h ; 000069D0 add byte ptr [eax], al
    DB 000h,000h ; 000069D2 add byte ptr [eax], al
    DB 000h,000h ; 000069D4 add byte ptr [eax], al
    DB 000h,000h ; 000069D6 add byte ptr [eax], al
    DB 000h,000h ; 000069D8 add byte ptr [eax], al
    DB 000h,000h ; 000069DA add byte ptr [eax], al
    DB 000h,000h ; 000069DC add byte ptr [eax], al
    DB 000h,000h ; 000069DE add byte ptr [eax], al
    DB 000h,000h ; 000069E0 add byte ptr [eax], al
    DB 000h,000h ; 000069E2 add byte ptr [eax], al
    DB 000h,000h ; 000069E4 add byte ptr [eax], al
    DB 000h,000h ; 000069E6 add byte ptr [eax], al
    DB 000h,000h ; 000069E8 add byte ptr [eax], al
    DB 000h,000h ; 000069EA add byte ptr [eax], al
    DB 000h,000h ; 000069EC add byte ptr [eax], al
    DB 000h,000h ; 000069EE add byte ptr [eax], al
    DB 000h,000h ; 000069F0 add byte ptr [eax], al
    DB 000h,000h ; 000069F2 add byte ptr [eax], al
    DB 000h,000h ; 000069F4 add byte ptr [eax], al
    DB 000h,000h ; 000069F6 add byte ptr [eax], al
    DB 000h,000h ; 000069F8 add byte ptr [eax], al
    DB 000h,000h ; 000069FA add byte ptr [eax], al
    DB 000h,000h ; 000069FC add byte ptr [eax], al
    DB 000h,000h ; 000069FE add byte ptr [eax], al
    DB 000h,000h ; 00006A00 add byte ptr [eax], al
    DB 000h,000h ; 00006A02 add byte ptr [eax], al
    DB 000h,000h ; 00006A04 add byte ptr [eax], al
    DB 000h,000h ; 00006A06 add byte ptr [eax], al
    DB 000h,000h ; 00006A08 add byte ptr [eax], al
    DB 000h,000h ; 00006A0A add byte ptr [eax], al
    DB 000h,000h ; 00006A0C add byte ptr [eax], al
    DB 000h,000h ; 00006A0E add byte ptr [eax], al
    DB 000h,000h ; 00006A10 add byte ptr [eax], al
    DB 000h,000h ; 00006A12 add byte ptr [eax], al
    DB 000h,000h ; 00006A14 add byte ptr [eax], al
    DB 000h,000h ; 00006A16 add byte ptr [eax], al
    DB 000h,000h ; 00006A18 add byte ptr [eax], al
    DB 000h,000h ; 00006A1A add byte ptr [eax], al
    DB 000h,000h ; 00006A1C add byte ptr [eax], al
    DB 000h,000h ; 00006A1E add byte ptr [eax], al
    DB 000h,000h ; 00006A20 add byte ptr [eax], al
    DB 000h,000h ; 00006A22 add byte ptr [eax], al
    DB 000h,000h ; 00006A24 add byte ptr [eax], al
    DB 000h,000h ; 00006A26 add byte ptr [eax], al
    DB 000h,000h ; 00006A28 add byte ptr [eax], al
    DB 000h,000h ; 00006A2A add byte ptr [eax], al
    DB 000h,000h ; 00006A2C add byte ptr [eax], al
    DB 000h,000h ; 00006A2E add byte ptr [eax], al
    DB 000h,000h ; 00006A30 add byte ptr [eax], al
    DB 000h,000h ; 00006A32 add byte ptr [eax], al
    DB 000h,000h ; 00006A34 add byte ptr [eax], al
    DB 000h,000h ; 00006A36 add byte ptr [eax], al
    DB 000h,000h ; 00006A38 add byte ptr [eax], al
    DB 000h,000h ; 00006A3A add byte ptr [eax], al
    DB 000h,000h ; 00006A3C add byte ptr [eax], al
    DB 000h,000h ; 00006A3E add byte ptr [eax], al
    DB 000h,000h ; 00006A40 add byte ptr [eax], al
    DB 000h,000h ; 00006A42 add byte ptr [eax], al
    DB 000h,000h ; 00006A44 add byte ptr [eax], al
    DB 000h,000h ; 00006A46 add byte ptr [eax], al
    DB 000h,000h ; 00006A48 add byte ptr [eax], al
    DB 000h,000h ; 00006A4A add byte ptr [eax], al
    DB 000h,000h ; 00006A4C add byte ptr [eax], al
    DB 000h,000h ; 00006A4E add byte ptr [eax], al
    DB 000h,000h ; 00006A50 add byte ptr [eax], al
    DB 000h,000h ; 00006A52 add byte ptr [eax], al
    DB 000h,000h ; 00006A54 add byte ptr [eax], al
    DB 000h,000h ; 00006A56 add byte ptr [eax], al
    DB 000h,000h ; 00006A58 add byte ptr [eax], al
    DB 000h,000h ; 00006A5A add byte ptr [eax], al
    DB 000h,000h ; 00006A5C add byte ptr [eax], al
    DB 000h,000h ; 00006A5E add byte ptr [eax], al
    DB 000h,000h ; 00006A60 add byte ptr [eax], al
    DB 000h,000h ; 00006A62 add byte ptr [eax], al
    DB 000h,000h ; 00006A64 add byte ptr [eax], al
    DB 000h,000h ; 00006A66 add byte ptr [eax], al
    DB 000h,000h ; 00006A68 add byte ptr [eax], al
    DB 000h,000h ; 00006A6A add byte ptr [eax], al
    DB 000h,000h ; 00006A6C add byte ptr [eax], al
    DB 000h,000h ; 00006A6E add byte ptr [eax], al
    DB 000h,000h ; 00006A70 add byte ptr [eax], al
    DB 000h,000h ; 00006A72 add byte ptr [eax], al
    DB 000h,000h ; 00006A74 add byte ptr [eax], al
    DB 000h,000h ; 00006A76 add byte ptr [eax], al
    DB 000h,000h ; 00006A78 add byte ptr [eax], al
    DB 000h,000h ; 00006A7A add byte ptr [eax], al
    DB 000h,000h ; 00006A7C add byte ptr [eax], al
    DB 000h,000h ; 00006A7E add byte ptr [eax], al
    DB 000h,000h ; 00006A80 add byte ptr [eax], al
    DB 000h,000h ; 00006A82 add byte ptr [eax], al
    DB 000h,000h ; 00006A84 add byte ptr [eax], al
    DB 000h,000h ; 00006A86 add byte ptr [eax], al
    DB 000h,000h ; 00006A88 add byte ptr [eax], al
    DB 000h,000h ; 00006A8A add byte ptr [eax], al
    DB 000h,000h ; 00006A8C add byte ptr [eax], al
    DB 000h,000h ; 00006A8E add byte ptr [eax], al
    DB 000h,000h ; 00006A90 add byte ptr [eax], al
    DB 000h,000h ; 00006A92 add byte ptr [eax], al
    DB 000h,000h ; 00006A94 add byte ptr [eax], al
    DB 000h,000h ; 00006A96 add byte ptr [eax], al
    DB 000h,000h ; 00006A98 add byte ptr [eax], al
    DB 000h,000h ; 00006A9A add byte ptr [eax], al
    DB 000h,000h ; 00006A9C add byte ptr [eax], al
    DB 000h,000h ; 00006A9E add byte ptr [eax], al
    DB 000h,000h ; 00006AA0 add byte ptr [eax], al
    DB 000h,000h ; 00006AA2 add byte ptr [eax], al
    DB 000h,000h ; 00006AA4 add byte ptr [eax], al
    DB 000h,000h ; 00006AA6 add byte ptr [eax], al
    DB 000h,000h ; 00006AA8 add byte ptr [eax], al
    DB 000h,000h ; 00006AAA add byte ptr [eax], al
    DB 000h,000h ; 00006AAC add byte ptr [eax], al
    DB 000h,000h ; 00006AAE add byte ptr [eax], al
    DB 000h,000h ; 00006AB0 add byte ptr [eax], al
    DB 000h,000h ; 00006AB2 add byte ptr [eax], al
    DB 000h,000h ; 00006AB4 add byte ptr [eax], al
    DB 000h,000h ; 00006AB6 add byte ptr [eax], al
    DB 000h,000h ; 00006AB8 add byte ptr [eax], al
    DB 000h,000h ; 00006ABA add byte ptr [eax], al
    DB 000h,000h ; 00006ABC add byte ptr [eax], al
    DB 000h,000h ; 00006ABE add byte ptr [eax], al
    DB 000h,000h ; 00006AC0 add byte ptr [eax], al
    DB 000h,000h ; 00006AC2 add byte ptr [eax], al
    DB 000h,000h ; 00006AC4 add byte ptr [eax], al
    DB 000h,000h ; 00006AC6 add byte ptr [eax], al
    DB 000h,000h ; 00006AC8 add byte ptr [eax], al
    DB 000h,000h ; 00006ACA add byte ptr [eax], al
    DB 000h,000h ; 00006ACC add byte ptr [eax], al
    DB 000h,000h ; 00006ACE add byte ptr [eax], al
    DB 000h,000h ; 00006AD0 add byte ptr [eax], al
    DB 000h,000h ; 00006AD2 add byte ptr [eax], al
    DB 000h,000h ; 00006AD4 add byte ptr [eax], al
    DB 000h,000h ; 00006AD6 add byte ptr [eax], al
    DB 000h,000h ; 00006AD8 add byte ptr [eax], al
    DB 000h,000h ; 00006ADA add byte ptr [eax], al
    DB 000h,000h ; 00006ADC add byte ptr [eax], al
    DB 000h,000h ; 00006ADE add byte ptr [eax], al
    DB 000h,000h ; 00006AE0 add byte ptr [eax], al
    DB 000h,000h ; 00006AE2 add byte ptr [eax], al
    DB 000h,000h ; 00006AE4 add byte ptr [eax], al
    DB 000h,000h ; 00006AE6 add byte ptr [eax], al
    DB 000h,000h ; 00006AE8 add byte ptr [eax], al
    DB 000h,000h ; 00006AEA add byte ptr [eax], al
    DB 000h,000h ; 00006AEC add byte ptr [eax], al
    DB 000h,000h ; 00006AEE add byte ptr [eax], al
    DB 000h,000h ; 00006AF0 add byte ptr [eax], al
    DB 000h,000h ; 00006AF2 add byte ptr [eax], al
    DB 000h,000h ; 00006AF4 add byte ptr [eax], al
    DB 000h,000h ; 00006AF6 add byte ptr [eax], al
    DB 000h,000h ; 00006AF8 add byte ptr [eax], al
    DB 000h,000h ; 00006AFA add byte ptr [eax], al
    DB 000h,000h ; 00006AFC add byte ptr [eax], al
    DB 000h,000h ; 00006AFE add byte ptr [eax], al
    DB 000h,000h ; 00006B00 add byte ptr [eax], al
    DB 000h,000h ; 00006B02 add byte ptr [eax], al
    DB 000h,000h ; 00006B04 add byte ptr [eax], al
    DB 000h,000h ; 00006B06 add byte ptr [eax], al
    DB 000h,000h ; 00006B08 add byte ptr [eax], al
    DB 000h,000h ; 00006B0A add byte ptr [eax], al
    DB 000h,000h ; 00006B0C add byte ptr [eax], al
    DB 000h,000h ; 00006B0E add byte ptr [eax], al
    DB 000h,000h ; 00006B10 add byte ptr [eax], al
    DB 000h,000h ; 00006B12 add byte ptr [eax], al
    DB 000h,000h ; 00006B14 add byte ptr [eax], al
    DB 000h,000h ; 00006B16 add byte ptr [eax], al
    DB 000h,000h ; 00006B18 add byte ptr [eax], al
    DB 000h,000h ; 00006B1A add byte ptr [eax], al
    DB 000h,000h ; 00006B1C add byte ptr [eax], al
    DB 000h,000h ; 00006B1E add byte ptr [eax], al
    DB 000h,000h ; 00006B20 add byte ptr [eax], al
    DB 000h,000h ; 00006B22 add byte ptr [eax], al
    DB 000h,000h ; 00006B24 add byte ptr [eax], al
    DB 000h,000h ; 00006B26 add byte ptr [eax], al
    DB 000h,000h ; 00006B28 add byte ptr [eax], al
    DB 000h,000h ; 00006B2A add byte ptr [eax], al
    DB 000h,000h ; 00006B2C add byte ptr [eax], al
    DB 000h,000h ; 00006B2E add byte ptr [eax], al
    DB 000h,000h ; 00006B30 add byte ptr [eax], al
    DB 000h,000h ; 00006B32 add byte ptr [eax], al
    DB 000h,000h ; 00006B34 add byte ptr [eax], al
    DB 000h,000h ; 00006B36 add byte ptr [eax], al
    DB 000h,000h ; 00006B38 add byte ptr [eax], al
    DB 000h,000h ; 00006B3A add byte ptr [eax], al
    DB 000h,000h ; 00006B3C add byte ptr [eax], al
    DB 000h,000h ; 00006B3E add byte ptr [eax], al
    DB 000h,000h ; 00006B40 add byte ptr [eax], al
    DB 000h,000h ; 00006B42 add byte ptr [eax], al
    DB 000h,000h ; 00006B44 add byte ptr [eax], al
    DB 000h,000h ; 00006B46 add byte ptr [eax], al
    DB 000h,000h ; 00006B48 add byte ptr [eax], al
    DB 000h,000h ; 00006B4A add byte ptr [eax], al
    DB 000h,000h ; 00006B4C add byte ptr [eax], al
    DB 000h,000h ; 00006B4E add byte ptr [eax], al
    DB 000h,000h ; 00006B50 add byte ptr [eax], al
    DB 000h,000h ; 00006B52 add byte ptr [eax], al
    DB 000h,000h ; 00006B54 add byte ptr [eax], al
    DB 000h,000h ; 00006B56 add byte ptr [eax], al
    DB 000h,000h ; 00006B58 add byte ptr [eax], al
    DB 000h,000h ; 00006B5A add byte ptr [eax], al
    DB 000h,000h ; 00006B5C add byte ptr [eax], al
    DB 000h,000h ; 00006B5E add byte ptr [eax], al
    DB 000h,000h ; 00006B60 add byte ptr [eax], al
    DB 000h,000h ; 00006B62 add byte ptr [eax], al
    DB 000h,000h ; 00006B64 add byte ptr [eax], al
    DB 000h,000h ; 00006B66 add byte ptr [eax], al
    DB 000h,000h ; 00006B68 add byte ptr [eax], al
    DB 000h,000h ; 00006B6A add byte ptr [eax], al
    DB 000h,000h ; 00006B6C add byte ptr [eax], al
    DB 000h,000h ; 00006B6E add byte ptr [eax], al
    DB 000h,000h ; 00006B70 add byte ptr [eax], al
    DB 000h,000h ; 00006B72 add byte ptr [eax], al
    DB 000h,000h ; 00006B74 add byte ptr [eax], al
    DB 000h,000h ; 00006B76 add byte ptr [eax], al
    DB 000h,000h ; 00006B78 add byte ptr [eax], al
    DB 000h,000h ; 00006B7A add byte ptr [eax], al
    DB 000h,000h ; 00006B7C add byte ptr [eax], al
    DB 000h,000h ; 00006B7E add byte ptr [eax], al
    DB 000h,000h ; 00006B80 add byte ptr [eax], al
    DB 000h,000h ; 00006B82 add byte ptr [eax], al
    DB 000h,000h ; 00006B84 add byte ptr [eax], al
    DB 000h,000h ; 00006B86 add byte ptr [eax], al
    DB 000h,000h ; 00006B88 add byte ptr [eax], al
    DB 000h,000h ; 00006B8A add byte ptr [eax], al
    DB 000h,000h ; 00006B8C add byte ptr [eax], al
    DB 000h,000h ; 00006B8E add byte ptr [eax], al
    DB 000h,000h ; 00006B90 add byte ptr [eax], al
    DB 000h,000h ; 00006B92 add byte ptr [eax], al
    DB 000h,000h ; 00006B94 add byte ptr [eax], al
    DB 000h,000h ; 00006B96 add byte ptr [eax], al
    DB 000h,000h ; 00006B98 add byte ptr [eax], al
    DB 000h,000h ; 00006B9A add byte ptr [eax], al
    DB 000h,000h ; 00006B9C add byte ptr [eax], al
    DB 000h,000h ; 00006B9E add byte ptr [eax], al
    DB 000h,000h ; 00006BA0 add byte ptr [eax], al
    DB 000h,000h ; 00006BA2 add byte ptr [eax], al
    DB 000h,000h ; 00006BA4 add byte ptr [eax], al
    DB 000h,000h ; 00006BA6 add byte ptr [eax], al
    DB 000h,000h ; 00006BA8 add byte ptr [eax], al
    DB 000h,000h ; 00006BAA add byte ptr [eax], al
    DB 000h,000h ; 00006BAC add byte ptr [eax], al
    DB 000h,000h ; 00006BAE add byte ptr [eax], al
    DB 000h,000h ; 00006BB0 add byte ptr [eax], al
    DB 000h,000h ; 00006BB2 add byte ptr [eax], al
    DB 000h,000h ; 00006BB4 add byte ptr [eax], al
    DB 000h,000h ; 00006BB6 add byte ptr [eax], al
    DB 000h,000h ; 00006BB8 add byte ptr [eax], al
    DB 000h,000h ; 00006BBA add byte ptr [eax], al
    DB 000h,000h ; 00006BBC add byte ptr [eax], al
    DB 000h,000h ; 00006BBE add byte ptr [eax], al
    DB 000h,000h ; 00006BC0 add byte ptr [eax], al
    DB 000h,000h ; 00006BC2 add byte ptr [eax], al
    DB 000h,000h ; 00006BC4 add byte ptr [eax], al
    DB 000h,000h ; 00006BC6 add byte ptr [eax], al
    DB 000h,000h ; 00006BC8 add byte ptr [eax], al
    DB 000h,000h ; 00006BCA add byte ptr [eax], al
    DB 000h,000h ; 00006BCC add byte ptr [eax], al
    DB 000h,000h ; 00006BCE add byte ptr [eax], al
    DB 000h,000h ; 00006BD0 add byte ptr [eax], al
    DB 000h,000h ; 00006BD2 add byte ptr [eax], al
    DB 000h,000h ; 00006BD4 add byte ptr [eax], al
    DB 000h,000h ; 00006BD6 add byte ptr [eax], al
    DB 000h,000h ; 00006BD8 add byte ptr [eax], al
    DB 000h,000h ; 00006BDA add byte ptr [eax], al
    DB 000h,000h ; 00006BDC add byte ptr [eax], al
    DB 000h,000h ; 00006BDE add byte ptr [eax], al
    DB 000h,000h ; 00006BE0 add byte ptr [eax], al
    DB 000h,000h ; 00006BE2 add byte ptr [eax], al
    DB 000h,000h ; 00006BE4 add byte ptr [eax], al
    DB 000h,000h ; 00006BE6 add byte ptr [eax], al
    DB 000h,000h ; 00006BE8 add byte ptr [eax], al
    DB 000h,000h ; 00006BEA add byte ptr [eax], al
    DB 000h,000h ; 00006BEC add byte ptr [eax], al
    DB 000h,000h ; 00006BEE add byte ptr [eax], al
    DB 000h,000h ; 00006BF0 add byte ptr [eax], al
    DB 000h,000h ; 00006BF2 add byte ptr [eax], al
    DB 000h,000h ; 00006BF4 add byte ptr [eax], al
    DB 000h,000h ; 00006BF6 add byte ptr [eax], al
    DB 000h,000h ; 00006BF8 add byte ptr [eax], al
    DB 000h,000h ; 00006BFA add byte ptr [eax], al
    DB 000h,000h ; 00006BFC add byte ptr [eax], al
    DB 000h,000h ; 00006BFE add byte ptr [eax], al
    DB 000h,000h ; 00006C00 add byte ptr [eax], al
    DB 000h,000h ; 00006C02 add byte ptr [eax], al
    DB 000h,000h ; 00006C04 add byte ptr [eax], al
    DB 000h,000h ; 00006C06 add byte ptr [eax], al
    DB 000h,000h ; 00006C08 add byte ptr [eax], al
    DB 000h,000h ; 00006C0A add byte ptr [eax], al
    DB 000h,000h ; 00006C0C add byte ptr [eax], al
    DB 000h,000h ; 00006C0E add byte ptr [eax], al
    DB 000h,000h ; 00006C10 add byte ptr [eax], al
    DB 000h,000h ; 00006C12 add byte ptr [eax], al
    DB 000h,000h ; 00006C14 add byte ptr [eax], al
    DB 000h,000h ; 00006C16 add byte ptr [eax], al
    DB 000h,000h ; 00006C18 add byte ptr [eax], al
    DB 000h,000h ; 00006C1A add byte ptr [eax], al
    DB 000h,000h ; 00006C1C add byte ptr [eax], al
    DB 000h,000h ; 00006C1E add byte ptr [eax], al
    DB 000h,000h ; 00006C20 add byte ptr [eax], al
    DB 000h,000h ; 00006C22 add byte ptr [eax], al
    DB 000h,000h ; 00006C24 add byte ptr [eax], al
    DB 000h,000h ; 00006C26 add byte ptr [eax], al
    DB 000h,000h ; 00006C28 add byte ptr [eax], al
    DB 000h,000h ; 00006C2A add byte ptr [eax], al
    DB 000h,000h ; 00006C2C add byte ptr [eax], al
    DB 000h,000h ; 00006C2E add byte ptr [eax], al
    DB 000h,000h ; 00006C30 add byte ptr [eax], al
    DB 000h,000h ; 00006C32 add byte ptr [eax], al
    DB 000h,000h ; 00006C34 add byte ptr [eax], al
    DB 000h,000h ; 00006C36 add byte ptr [eax], al
    DB 000h,000h ; 00006C38 add byte ptr [eax], al
    DB 000h,000h ; 00006C3A add byte ptr [eax], al
    DB 000h,000h ; 00006C3C add byte ptr [eax], al
    DB 000h,000h ; 00006C3E add byte ptr [eax], al
    DB 000h,000h ; 00006C40 add byte ptr [eax], al
    DB 000h,000h ; 00006C42 add byte ptr [eax], al
    DB 000h,000h ; 00006C44 add byte ptr [eax], al
    DB 000h,000h ; 00006C46 add byte ptr [eax], al
    DB 000h,000h ; 00006C48 add byte ptr [eax], al
    DB 000h,000h ; 00006C4A add byte ptr [eax], al
    DB 000h,000h ; 00006C4C add byte ptr [eax], al
    DB 000h,000h ; 00006C4E add byte ptr [eax], al
    DB 000h,000h ; 00006C50 add byte ptr [eax], al
    DB 000h,000h ; 00006C52 add byte ptr [eax], al
    DB 000h,000h ; 00006C54 add byte ptr [eax], al
    DB 000h,000h ; 00006C56 add byte ptr [eax], al
    DB 000h,000h ; 00006C58 add byte ptr [eax], al
    DB 000h,000h ; 00006C5A add byte ptr [eax], al
    DB 000h,000h ; 00006C5C add byte ptr [eax], al
    DB 000h,000h ; 00006C5E add byte ptr [eax], al
    DB 000h,000h ; 00006C60 add byte ptr [eax], al
    DB 000h,000h ; 00006C62 add byte ptr [eax], al
    DB 000h,000h ; 00006C64 add byte ptr [eax], al
    DB 000h,000h ; 00006C66 add byte ptr [eax], al
    DB 000h,000h ; 00006C68 add byte ptr [eax], al
    DB 000h,000h ; 00006C6A add byte ptr [eax], al
    DB 000h,000h ; 00006C6C add byte ptr [eax], al
    DB 000h,000h ; 00006C6E add byte ptr [eax], al
    DB 000h,000h ; 00006C70 add byte ptr [eax], al
    DB 000h,000h ; 00006C72 add byte ptr [eax], al
    DB 000h,000h ; 00006C74 add byte ptr [eax], al
    DB 000h,000h ; 00006C76 add byte ptr [eax], al
    DB 000h,000h ; 00006C78 add byte ptr [eax], al
    DB 000h,000h ; 00006C7A add byte ptr [eax], al
    DB 000h,000h ; 00006C7C add byte ptr [eax], al
    DB 000h,000h ; 00006C7E add byte ptr [eax], al
    DB 000h,000h ; 00006C80 add byte ptr [eax], al
    DB 000h,000h ; 00006C82 add byte ptr [eax], al
    DB 000h,000h ; 00006C84 add byte ptr [eax], al
    DB 000h,000h ; 00006C86 add byte ptr [eax], al
    DB 000h,000h ; 00006C88 add byte ptr [eax], al
    DB 000h,000h ; 00006C8A add byte ptr [eax], al
    DB 000h,000h ; 00006C8C add byte ptr [eax], al
    DB 000h,000h ; 00006C8E add byte ptr [eax], al
    DB 000h,000h ; 00006C90 add byte ptr [eax], al
    DB 000h,000h ; 00006C92 add byte ptr [eax], al
    DB 000h,000h ; 00006C94 add byte ptr [eax], al
    DB 000h,000h ; 00006C96 add byte ptr [eax], al
    DB 000h,000h ; 00006C98 add byte ptr [eax], al
    DB 000h,000h ; 00006C9A add byte ptr [eax], al
    DB 000h,000h ; 00006C9C add byte ptr [eax], al
    DB 000h,000h ; 00006C9E add byte ptr [eax], al
    DB 000h,000h ; 00006CA0 add byte ptr [eax], al
    DB 000h,000h ; 00006CA2 add byte ptr [eax], al
    DB 000h,000h ; 00006CA4 add byte ptr [eax], al
    DB 000h,000h ; 00006CA6 add byte ptr [eax], al
    DB 000h,000h ; 00006CA8 add byte ptr [eax], al
    DB 000h,000h ; 00006CAA add byte ptr [eax], al
    DB 000h,000h ; 00006CAC add byte ptr [eax], al
    DB 000h,000h ; 00006CAE add byte ptr [eax], al
    DB 000h,000h ; 00006CB0 add byte ptr [eax], al
    DB 000h,000h ; 00006CB2 add byte ptr [eax], al
    DB 000h,000h ; 00006CB4 add byte ptr [eax], al
    DB 000h,000h ; 00006CB6 add byte ptr [eax], al
    DB 000h,000h ; 00006CB8 add byte ptr [eax], al
    DB 000h,000h ; 00006CBA add byte ptr [eax], al
    DB 000h,000h ; 00006CBC add byte ptr [eax], al
    DB 000h,000h ; 00006CBE add byte ptr [eax], al
    DB 000h,000h ; 00006CC0 add byte ptr [eax], al
    DB 000h,000h ; 00006CC2 add byte ptr [eax], al
    DB 000h,000h ; 00006CC4 add byte ptr [eax], al
    DB 000h,000h ; 00006CC6 add byte ptr [eax], al
    DB 000h,000h ; 00006CC8 add byte ptr [eax], al
    DB 000h,000h ; 00006CCA add byte ptr [eax], al
    DB 000h,000h ; 00006CCC add byte ptr [eax], al
    DB 000h,000h ; 00006CCE add byte ptr [eax], al
    DB 000h,000h ; 00006CD0 add byte ptr [eax], al
    DB 000h,000h ; 00006CD2 add byte ptr [eax], al
    DB 000h,000h ; 00006CD4 add byte ptr [eax], al
    DB 000h,000h ; 00006CD6 add byte ptr [eax], al
    DB 000h,000h ; 00006CD8 add byte ptr [eax], al
    DB 000h,000h ; 00006CDA add byte ptr [eax], al
    DB 000h,000h ; 00006CDC add byte ptr [eax], al
    DB 000h,000h ; 00006CDE add byte ptr [eax], al
    DB 000h,000h ; 00006CE0 add byte ptr [eax], al
    DB 000h,000h ; 00006CE2 add byte ptr [eax], al
    DB 000h,000h ; 00006CE4 add byte ptr [eax], al
    DB 000h,000h ; 00006CE6 add byte ptr [eax], al
    DB 000h,000h ; 00006CE8 add byte ptr [eax], al
    DB 000h,000h ; 00006CEA add byte ptr [eax], al
    DB 000h,000h ; 00006CEC add byte ptr [eax], al
    DB 000h,000h ; 00006CEE add byte ptr [eax], al
    DB 000h,000h ; 00006CF0 add byte ptr [eax], al
    DB 000h,000h ; 00006CF2 add byte ptr [eax], al
    DB 000h,000h ; 00006CF4 add byte ptr [eax], al
    DB 000h,000h ; 00006CF6 add byte ptr [eax], al
    DB 000h,000h ; 00006CF8 add byte ptr [eax], al
    DB 000h,000h ; 00006CFA add byte ptr [eax], al
    DB 000h,000h ; 00006CFC add byte ptr [eax], al
    DB 000h,000h ; 00006CFE add byte ptr [eax], al
    DB 000h,000h ; 00006D00 add byte ptr [eax], al
    DB 000h,000h ; 00006D02 add byte ptr [eax], al
    DB 000h,000h ; 00006D04 add byte ptr [eax], al
    DB 000h,000h ; 00006D06 add byte ptr [eax], al
    DB 000h,000h ; 00006D08 add byte ptr [eax], al
    DB 000h,000h ; 00006D0A add byte ptr [eax], al
    DB 000h,000h ; 00006D0C add byte ptr [eax], al
    DB 000h,000h ; 00006D0E add byte ptr [eax], al
    DB 000h,000h ; 00006D10 add byte ptr [eax], al
    DB 000h,000h ; 00006D12 add byte ptr [eax], al
    DB 000h,000h ; 00006D14 add byte ptr [eax], al
    DB 000h,000h ; 00006D16 add byte ptr [eax], al
    DB 000h,000h ; 00006D18 add byte ptr [eax], al
    DB 000h,000h ; 00006D1A add byte ptr [eax], al
    DB 000h,000h ; 00006D1C add byte ptr [eax], al
    DB 000h,000h ; 00006D1E add byte ptr [eax], al
    DB 000h,000h ; 00006D20 add byte ptr [eax], al
    DB 000h,000h ; 00006D22 add byte ptr [eax], al
    DB 000h,000h ; 00006D24 add byte ptr [eax], al
    DB 000h,000h ; 00006D26 add byte ptr [eax], al
    DB 000h,000h ; 00006D28 add byte ptr [eax], al
    DB 000h,000h ; 00006D2A add byte ptr [eax], al
    DB 000h,000h ; 00006D2C add byte ptr [eax], al
    DB 000h,000h ; 00006D2E add byte ptr [eax], al
    DB 000h,000h ; 00006D30 add byte ptr [eax], al
    DB 000h,000h ; 00006D32 add byte ptr [eax], al
    DB 000h,000h ; 00006D34 add byte ptr [eax], al
    DB 000h,000h ; 00006D36 add byte ptr [eax], al
    DB 000h,000h ; 00006D38 add byte ptr [eax], al
    DB 000h,000h ; 00006D3A add byte ptr [eax], al
    DB 000h,000h ; 00006D3C add byte ptr [eax], al
    DB 000h,000h ; 00006D3E add byte ptr [eax], al
    DB 000h,000h ; 00006D40 add byte ptr [eax], al
    DB 000h,000h ; 00006D42 add byte ptr [eax], al
    DB 000h,000h ; 00006D44 add byte ptr [eax], al
    DB 000h,000h ; 00006D46 add byte ptr [eax], al
    DB 000h,000h ; 00006D48 add byte ptr [eax], al
    DB 000h,000h ; 00006D4A add byte ptr [eax], al
    DB 000h,000h ; 00006D4C add byte ptr [eax], al
    DB 000h,000h ; 00006D4E add byte ptr [eax], al
    DB 000h,000h ; 00006D50 add byte ptr [eax], al
    DB 000h,000h ; 00006D52 add byte ptr [eax], al
    DB 000h,000h ; 00006D54 add byte ptr [eax], al
    DB 000h,000h ; 00006D56 add byte ptr [eax], al
    DB 000h,000h ; 00006D58 add byte ptr [eax], al
    DB 000h,000h ; 00006D5A add byte ptr [eax], al
    DB 000h,000h ; 00006D5C add byte ptr [eax], al
    DB 000h,000h ; 00006D5E add byte ptr [eax], al
    DB 000h,000h ; 00006D60 add byte ptr [eax], al
    DB 000h,000h ; 00006D62 add byte ptr [eax], al
    DB 000h,000h ; 00006D64 add byte ptr [eax], al
    DB 000h,000h ; 00006D66 add byte ptr [eax], al
    DB 000h,000h ; 00006D68 add byte ptr [eax], al
    DB 000h,000h ; 00006D6A add byte ptr [eax], al
    DB 000h,000h ; 00006D6C add byte ptr [eax], al
    DB 000h,000h ; 00006D6E add byte ptr [eax], al
    DB 000h,000h ; 00006D70 add byte ptr [eax], al
    DB 000h,000h ; 00006D72 add byte ptr [eax], al
    DB 000h,000h ; 00006D74 add byte ptr [eax], al
    DB 000h,000h ; 00006D76 add byte ptr [eax], al
    DB 000h,000h ; 00006D78 add byte ptr [eax], al
    DB 000h,000h ; 00006D7A add byte ptr [eax], al
    DB 000h,000h ; 00006D7C add byte ptr [eax], al
    DB 000h,000h ; 00006D7E add byte ptr [eax], al
    DB 000h,000h ; 00006D80 add byte ptr [eax], al
    DB 000h,000h ; 00006D82 add byte ptr [eax], al
    DB 000h,000h ; 00006D84 add byte ptr [eax], al
    DB 000h,000h ; 00006D86 add byte ptr [eax], al
    DB 000h,000h ; 00006D88 add byte ptr [eax], al
    DB 000h,000h ; 00006D8A add byte ptr [eax], al
    DB 000h,000h ; 00006D8C add byte ptr [eax], al
    DB 000h,000h ; 00006D8E add byte ptr [eax], al
    DB 000h,000h ; 00006D90 add byte ptr [eax], al
    DB 000h,000h ; 00006D92 add byte ptr [eax], al
    DB 000h,000h ; 00006D94 add byte ptr [eax], al
    DB 000h,000h ; 00006D96 add byte ptr [eax], al
    DB 000h,000h ; 00006D98 add byte ptr [eax], al
    DB 000h,000h ; 00006D9A add byte ptr [eax], al
    DB 000h,000h ; 00006D9C add byte ptr [eax], al
    DB 000h,000h ; 00006D9E add byte ptr [eax], al
    DB 000h,000h ; 00006DA0 add byte ptr [eax], al
    DB 000h,000h ; 00006DA2 add byte ptr [eax], al
    DB 000h,000h ; 00006DA4 add byte ptr [eax], al
    DB 000h,000h ; 00006DA6 add byte ptr [eax], al
    DB 000h,000h ; 00006DA8 add byte ptr [eax], al
    DB 000h,000h ; 00006DAA add byte ptr [eax], al
    DB 000h,000h ; 00006DAC add byte ptr [eax], al
    DB 000h,000h ; 00006DAE add byte ptr [eax], al
    DB 000h,000h ; 00006DB0 add byte ptr [eax], al
    DB 000h,000h ; 00006DB2 add byte ptr [eax], al
    DB 000h,000h ; 00006DB4 add byte ptr [eax], al
    DB 000h,000h ; 00006DB6 add byte ptr [eax], al
    DB 000h,000h ; 00006DB8 add byte ptr [eax], al
    DB 000h,000h ; 00006DBA add byte ptr [eax], al
    DB 000h,000h ; 00006DBC add byte ptr [eax], al
    DB 000h,000h ; 00006DBE add byte ptr [eax], al
    DB 000h,000h ; 00006DC0 add byte ptr [eax], al
    DB 000h,000h ; 00006DC2 add byte ptr [eax], al
    DB 000h,000h ; 00006DC4 add byte ptr [eax], al
    DB 000h,000h ; 00006DC6 add byte ptr [eax], al
    DB 000h,000h ; 00006DC8 add byte ptr [eax], al
    DB 000h,000h ; 00006DCA add byte ptr [eax], al
    DB 000h,000h ; 00006DCC add byte ptr [eax], al
    DB 000h,000h ; 00006DCE add byte ptr [eax], al
    DB 000h,000h ; 00006DD0 add byte ptr [eax], al
    DB 000h,000h ; 00006DD2 add byte ptr [eax], al
    DB 000h,000h ; 00006DD4 add byte ptr [eax], al
    DB 000h,000h ; 00006DD6 add byte ptr [eax], al
    DB 000h,000h ; 00006DD8 add byte ptr [eax], al
    DB 000h,000h ; 00006DDA add byte ptr [eax], al
    DB 000h,000h ; 00006DDC add byte ptr [eax], al
    DB 000h,000h ; 00006DDE add byte ptr [eax], al
    DB 000h,000h ; 00006DE0 add byte ptr [eax], al
    DB 000h,000h ; 00006DE2 add byte ptr [eax], al
    DB 000h,000h ; 00006DE4 add byte ptr [eax], al
    DB 000h,000h ; 00006DE6 add byte ptr [eax], al
    DB 000h,000h ; 00006DE8 add byte ptr [eax], al
    DB 000h,000h ; 00006DEA add byte ptr [eax], al
    DB 000h,000h ; 00006DEC add byte ptr [eax], al
    DB 000h,000h ; 00006DEE add byte ptr [eax], al
    DB 000h,000h ; 00006DF0 add byte ptr [eax], al
    DB 000h,000h ; 00006DF2 add byte ptr [eax], al
    DB 000h,000h ; 00006DF4 add byte ptr [eax], al
    DB 000h,000h ; 00006DF6 add byte ptr [eax], al
    DB 000h,000h ; 00006DF8 add byte ptr [eax], al
    DB 000h,000h ; 00006DFA add byte ptr [eax], al
    DB 000h,000h ; 00006DFC add byte ptr [eax], al
    DB 000h,000h ; 00006DFE add byte ptr [eax], al
    DB 000h,000h ; 00006E00 add byte ptr [eax], al
    DB 000h,000h ; 00006E02 add byte ptr [eax], al
    DB 000h,000h ; 00006E04 add byte ptr [eax], al
    DB 000h,000h ; 00006E06 add byte ptr [eax], al
    DB 000h,000h ; 00006E08 add byte ptr [eax], al
    DB 000h,000h ; 00006E0A add byte ptr [eax], al
    DB 000h,000h ; 00006E0C add byte ptr [eax], al
    DB 000h,000h ; 00006E0E add byte ptr [eax], al
    DB 000h,000h ; 00006E10 add byte ptr [eax], al
    DB 000h,000h ; 00006E12 add byte ptr [eax], al
    DB 000h,000h ; 00006E14 add byte ptr [eax], al
    DB 000h,000h ; 00006E16 add byte ptr [eax], al
    DB 000h,000h ; 00006E18 add byte ptr [eax], al
    DB 000h,000h ; 00006E1A add byte ptr [eax], al
    DB 000h,000h ; 00006E1C add byte ptr [eax], al
    DB 000h,000h ; 00006E1E add byte ptr [eax], al
    DB 000h,000h ; 00006E20 add byte ptr [eax], al
    DB 000h,000h ; 00006E22 add byte ptr [eax], al
    DB 000h,000h ; 00006E24 add byte ptr [eax], al
    DB 000h,000h ; 00006E26 add byte ptr [eax], al
    DB 000h,000h ; 00006E28 add byte ptr [eax], al
    DB 000h,000h ; 00006E2A add byte ptr [eax], al
    DB 000h,000h ; 00006E2C add byte ptr [eax], al
    DB 000h,000h ; 00006E2E add byte ptr [eax], al
    DB 000h,000h ; 00006E30 add byte ptr [eax], al
    DB 000h,000h ; 00006E32 add byte ptr [eax], al
    DB 000h,000h ; 00006E34 add byte ptr [eax], al
    DB 000h,000h ; 00006E36 add byte ptr [eax], al
    DB 000h,000h ; 00006E38 add byte ptr [eax], al
    DB 000h,000h ; 00006E3A add byte ptr [eax], al
    DB 000h,000h ; 00006E3C add byte ptr [eax], al
    DB 000h,000h ; 00006E3E add byte ptr [eax], al
    DB 000h,000h ; 00006E40 add byte ptr [eax], al
    DB 000h,000h ; 00006E42 add byte ptr [eax], al
    DB 000h,000h ; 00006E44 add byte ptr [eax], al
    DB 000h,000h ; 00006E46 add byte ptr [eax], al
    DB 000h,000h ; 00006E48 add byte ptr [eax], al
    DB 000h,000h ; 00006E4A add byte ptr [eax], al
    DB 000h,000h ; 00006E4C add byte ptr [eax], al
    DB 000h,000h ; 00006E4E add byte ptr [eax], al
    DB 000h,000h ; 00006E50 add byte ptr [eax], al
    DB 000h,000h ; 00006E52 add byte ptr [eax], al
    DB 000h,000h ; 00006E54 add byte ptr [eax], al
    DB 000h,000h ; 00006E56 add byte ptr [eax], al
    DB 000h,000h ; 00006E58 add byte ptr [eax], al
    DB 000h,000h ; 00006E5A add byte ptr [eax], al
    DB 000h,000h ; 00006E5C add byte ptr [eax], al
    DB 000h,000h ; 00006E5E add byte ptr [eax], al
    DB 000h,000h ; 00006E60 add byte ptr [eax], al
    DB 000h,000h ; 00006E62 add byte ptr [eax], al
    DB 000h,000h ; 00006E64 add byte ptr [eax], al
    DB 000h,000h ; 00006E66 add byte ptr [eax], al
    DB 000h,000h ; 00006E68 add byte ptr [eax], al
    DB 000h,000h ; 00006E6A add byte ptr [eax], al
    DB 000h,000h ; 00006E6C add byte ptr [eax], al
    DB 000h,000h ; 00006E6E add byte ptr [eax], al
    DB 000h,000h ; 00006E70 add byte ptr [eax], al
    DB 000h,000h ; 00006E72 add byte ptr [eax], al
    DB 000h,000h ; 00006E74 add byte ptr [eax], al
    DB 000h,000h ; 00006E76 add byte ptr [eax], al
    DB 000h,000h ; 00006E78 add byte ptr [eax], al
    DB 000h,000h ; 00006E7A add byte ptr [eax], al
    DB 000h,000h ; 00006E7C add byte ptr [eax], al
    DB 000h,000h ; 00006E7E add byte ptr [eax], al
    DB 000h,000h ; 00006E80 add byte ptr [eax], al
    DB 000h,000h ; 00006E82 add byte ptr [eax], al
    DB 000h,000h ; 00006E84 add byte ptr [eax], al
    DB 000h,000h ; 00006E86 add byte ptr [eax], al
    DB 000h,000h ; 00006E88 add byte ptr [eax], al
    DB 000h,000h ; 00006E8A add byte ptr [eax], al
    DB 000h,000h ; 00006E8C add byte ptr [eax], al
    DB 000h,000h ; 00006E8E add byte ptr [eax], al
    DB 000h,000h ; 00006E90 add byte ptr [eax], al
    DB 000h,000h ; 00006E92 add byte ptr [eax], al
    DB 000h,000h ; 00006E94 add byte ptr [eax], al
    DB 000h,000h ; 00006E96 add byte ptr [eax], al
    DB 000h,000h ; 00006E98 add byte ptr [eax], al
    DB 000h,000h ; 00006E9A add byte ptr [eax], al
    DB 000h,000h ; 00006E9C add byte ptr [eax], al
    DB 000h,000h ; 00006E9E add byte ptr [eax], al
    DB 000h,000h ; 00006EA0 add byte ptr [eax], al
    DB 000h,000h ; 00006EA2 add byte ptr [eax], al
    DB 000h,000h ; 00006EA4 add byte ptr [eax], al
    DB 000h,000h ; 00006EA6 add byte ptr [eax], al
    DB 000h,000h ; 00006EA8 add byte ptr [eax], al
    DB 000h,000h ; 00006EAA add byte ptr [eax], al
    DB 000h,000h ; 00006EAC add byte ptr [eax], al
    DB 000h,000h ; 00006EAE add byte ptr [eax], al
    DB 000h,000h ; 00006EB0 add byte ptr [eax], al
    DB 000h,000h ; 00006EB2 add byte ptr [eax], al
    DB 000h,000h ; 00006EB4 add byte ptr [eax], al
    DB 000h,000h ; 00006EB6 add byte ptr [eax], al
    DB 000h,000h ; 00006EB8 add byte ptr [eax], al
    DB 000h,000h ; 00006EBA add byte ptr [eax], al
    DB 000h,000h ; 00006EBC add byte ptr [eax], al
    DB 000h,000h ; 00006EBE add byte ptr [eax], al
    DB 000h,000h ; 00006EC0 add byte ptr [eax], al
    DB 000h,000h ; 00006EC2 add byte ptr [eax], al
    DB 000h,000h ; 00006EC4 add byte ptr [eax], al
    DB 000h,000h ; 00006EC6 add byte ptr [eax], al
    DB 000h,000h ; 00006EC8 add byte ptr [eax], al
    DB 000h,000h ; 00006ECA add byte ptr [eax], al
    DB 000h,000h ; 00006ECC add byte ptr [eax], al
    DB 000h,000h ; 00006ECE add byte ptr [eax], al
    DB 000h,000h ; 00006ED0 add byte ptr [eax], al
    DB 000h,000h ; 00006ED2 add byte ptr [eax], al
    DB 000h,000h ; 00006ED4 add byte ptr [eax], al
    DB 000h,000h ; 00006ED6 add byte ptr [eax], al
    DB 000h,000h ; 00006ED8 add byte ptr [eax], al
    DB 000h,000h ; 00006EDA add byte ptr [eax], al
    DB 000h,000h ; 00006EDC add byte ptr [eax], al
    DB 000h,000h ; 00006EDE add byte ptr [eax], al
    DB 000h,000h ; 00006EE0 add byte ptr [eax], al
    DB 000h,000h ; 00006EE2 add byte ptr [eax], al
    DB 000h,000h ; 00006EE4 add byte ptr [eax], al
    DB 000h,000h ; 00006EE6 add byte ptr [eax], al
    DB 000h,000h ; 00006EE8 add byte ptr [eax], al
    DB 000h,000h ; 00006EEA add byte ptr [eax], al
    DB 000h,000h ; 00006EEC add byte ptr [eax], al
    DB 000h,000h ; 00006EEE add byte ptr [eax], al
    DB 000h,000h ; 00006EF0 add byte ptr [eax], al
    DB 000h,000h ; 00006EF2 add byte ptr [eax], al
    DB 000h,000h ; 00006EF4 add byte ptr [eax], al
    DB 000h,000h ; 00006EF6 add byte ptr [eax], al
    DB 000h,000h ; 00006EF8 add byte ptr [eax], al
    DB 000h,000h ; 00006EFA add byte ptr [eax], al
    DB 000h,000h ; 00006EFC add byte ptr [eax], al
    DB 000h,000h ; 00006EFE add byte ptr [eax], al
    DB 000h,000h ; 00006F00 add byte ptr [eax], al
    DB 000h,000h ; 00006F02 add byte ptr [eax], al
    DB 000h,000h ; 00006F04 add byte ptr [eax], al
    DB 000h,000h ; 00006F06 add byte ptr [eax], al
    DB 000h,000h ; 00006F08 add byte ptr [eax], al
    DB 000h,000h ; 00006F0A add byte ptr [eax], al
    DB 000h,000h ; 00006F0C add byte ptr [eax], al
    DB 000h,000h ; 00006F0E add byte ptr [eax], al
    DB 000h,000h ; 00006F10 add byte ptr [eax], al
    DB 000h,000h ; 00006F12 add byte ptr [eax], al
    DB 000h,000h ; 00006F14 add byte ptr [eax], al
    DB 000h,000h ; 00006F16 add byte ptr [eax], al
    DB 000h,000h ; 00006F18 add byte ptr [eax], al
    DB 000h,000h ; 00006F1A add byte ptr [eax], al
    DB 000h,000h ; 00006F1C add byte ptr [eax], al
    DB 000h,000h ; 00006F1E add byte ptr [eax], al
    DB 000h,000h ; 00006F20 add byte ptr [eax], al
    DB 000h,000h ; 00006F22 add byte ptr [eax], al
    DB 000h,000h ; 00006F24 add byte ptr [eax], al
    DB 000h,000h ; 00006F26 add byte ptr [eax], al
    DB 000h,000h ; 00006F28 add byte ptr [eax], al
    DB 000h,000h ; 00006F2A add byte ptr [eax], al
    DB 000h,000h ; 00006F2C add byte ptr [eax], al
    DB 000h,000h ; 00006F2E add byte ptr [eax], al
    DB 000h,000h ; 00006F30 add byte ptr [eax], al
    DB 000h,000h ; 00006F32 add byte ptr [eax], al
    DB 000h,000h ; 00006F34 add byte ptr [eax], al
    DB 000h,000h ; 00006F36 add byte ptr [eax], al
    DB 000h,000h ; 00006F38 add byte ptr [eax], al
    DB 000h,000h ; 00006F3A add byte ptr [eax], al
    DB 000h,000h ; 00006F3C add byte ptr [eax], al
    DB 000h,000h ; 00006F3E add byte ptr [eax], al
    DB 000h,000h ; 00006F40 add byte ptr [eax], al
    DB 000h,000h ; 00006F42 add byte ptr [eax], al
    DB 000h,000h ; 00006F44 add byte ptr [eax], al
    DB 000h,000h ; 00006F46 add byte ptr [eax], al
    DB 000h,000h ; 00006F48 add byte ptr [eax], al
    DB 000h,000h ; 00006F4A add byte ptr [eax], al
    DB 000h,000h ; 00006F4C add byte ptr [eax], al
    DB 000h,000h ; 00006F4E add byte ptr [eax], al
    DB 000h,000h ; 00006F50 add byte ptr [eax], al
    DB 000h,000h ; 00006F52 add byte ptr [eax], al
    DB 000h,000h ; 00006F54 add byte ptr [eax], al
    DB 000h,000h ; 00006F56 add byte ptr [eax], al
    DB 000h,000h ; 00006F58 add byte ptr [eax], al
    DB 000h,000h ; 00006F5A add byte ptr [eax], al
    DB 000h,000h ; 00006F5C add byte ptr [eax], al
    DB 000h,000h ; 00006F5E add byte ptr [eax], al
    DB 000h,000h ; 00006F60 add byte ptr [eax], al
    DB 000h,000h ; 00006F62 add byte ptr [eax], al
    DB 000h,000h ; 00006F64 add byte ptr [eax], al
    DB 000h,000h ; 00006F66 add byte ptr [eax], al
    DB 000h,000h ; 00006F68 add byte ptr [eax], al
    DB 000h,000h ; 00006F6A add byte ptr [eax], al
    DB 000h,000h ; 00006F6C add byte ptr [eax], al
    DB 000h,000h ; 00006F6E add byte ptr [eax], al
    DB 000h,000h ; 00006F70 add byte ptr [eax], al
    DB 000h,000h ; 00006F72 add byte ptr [eax], al
    DB 000h,000h ; 00006F74 add byte ptr [eax], al
    DB 000h,000h ; 00006F76 add byte ptr [eax], al
    DB 000h,000h ; 00006F78 add byte ptr [eax], al
    DB 000h,000h ; 00006F7A add byte ptr [eax], al
    DB 000h,000h ; 00006F7C add byte ptr [eax], al
    DB 000h,000h ; 00006F7E add byte ptr [eax], al
    DB 000h,000h ; 00006F80 add byte ptr [eax], al
    DB 000h,000h ; 00006F82 add byte ptr [eax], al
    DB 000h,000h ; 00006F84 add byte ptr [eax], al
    DB 000h,000h ; 00006F86 add byte ptr [eax], al
    DB 000h,000h ; 00006F88 add byte ptr [eax], al
    DB 000h,000h ; 00006F8A add byte ptr [eax], al
    DB 000h,000h ; 00006F8C add byte ptr [eax], al
    DB 000h,000h ; 00006F8E add byte ptr [eax], al
    DB 000h,000h ; 00006F90 add byte ptr [eax], al
    DB 000h,000h ; 00006F92 add byte ptr [eax], al
    DB 000h,000h ; 00006F94 add byte ptr [eax], al
    DB 000h,000h ; 00006F96 add byte ptr [eax], al
    DB 000h,000h ; 00006F98 add byte ptr [eax], al
    DB 000h,000h ; 00006F9A add byte ptr [eax], al
    DB 000h,000h ; 00006F9C add byte ptr [eax], al
    DB 000h,000h ; 00006F9E add byte ptr [eax], al
    DB 000h,000h ; 00006FA0 add byte ptr [eax], al
    DB 000h,000h ; 00006FA2 add byte ptr [eax], al
    DB 000h,000h ; 00006FA4 add byte ptr [eax], al
    DB 000h,000h ; 00006FA6 add byte ptr [eax], al
    DB 000h,000h ; 00006FA8 add byte ptr [eax], al
    DB 000h,000h ; 00006FAA add byte ptr [eax], al
    DB 000h,000h ; 00006FAC add byte ptr [eax], al
    DB 000h,000h ; 00006FAE add byte ptr [eax], al
    DB 000h,000h ; 00006FB0 add byte ptr [eax], al
    DB 000h,000h ; 00006FB2 add byte ptr [eax], al
    DB 000h,000h ; 00006FB4 add byte ptr [eax], al
    DB 000h,000h ; 00006FB6 add byte ptr [eax], al
    DB 000h,000h ; 00006FB8 add byte ptr [eax], al
    DB 000h,000h ; 00006FBA add byte ptr [eax], al
    DB 000h,000h ; 00006FBC add byte ptr [eax], al
    DB 000h,000h ; 00006FBE add byte ptr [eax], al
    DB 000h,000h ; 00006FC0 add byte ptr [eax], al
    DB 000h,000h ; 00006FC2 add byte ptr [eax], al
    DB 000h,000h ; 00006FC4 add byte ptr [eax], al
    DB 000h,000h ; 00006FC6 add byte ptr [eax], al
    DB 000h,000h ; 00006FC8 add byte ptr [eax], al
    DB 000h,000h ; 00006FCA add byte ptr [eax], al
    DB 000h,000h ; 00006FCC add byte ptr [eax], al
    DB 000h,000h ; 00006FCE add byte ptr [eax], al
    DB 000h,000h ; 00006FD0 add byte ptr [eax], al
    DB 000h,000h ; 00006FD2 add byte ptr [eax], al
    DB 000h,000h ; 00006FD4 add byte ptr [eax], al
    DB 000h,000h ; 00006FD6 add byte ptr [eax], al
    DB 000h,000h ; 00006FD8 add byte ptr [eax], al
    DB 000h,000h ; 00006FDA add byte ptr [eax], al
    DB 000h,000h ; 00006FDC add byte ptr [eax], al
    DB 000h,000h ; 00006FDE add byte ptr [eax], al
    DB 000h,000h ; 00006FE0 add byte ptr [eax], al
    DB 000h,000h ; 00006FE2 add byte ptr [eax], al
    DB 000h,000h ; 00006FE4 add byte ptr [eax], al
    DB 000h,000h ; 00006FE6 add byte ptr [eax], al
    DB 000h,000h ; 00006FE8 add byte ptr [eax], al
    DB 000h,000h ; 00006FEA add byte ptr [eax], al
    DB 000h,000h ; 00006FEC add byte ptr [eax], al
    DB 000h,000h ; 00006FEE add byte ptr [eax], al
    DB 000h,000h ; 00006FF0 add byte ptr [eax], al
    DB 000h,000h ; 00006FF2 add byte ptr [eax], al
    DB 000h,000h ; 00006FF4 add byte ptr [eax], al
    DB 000h,000h ; 00006FF6 add byte ptr [eax], al
    DB 000h,000h ; 00006FF8 add byte ptr [eax], al
    DB 000h,000h ; 00006FFA add byte ptr [eax], al
    DB 000h,000h ; 00006FFC add byte ptr [eax], al
    DB 000h,000h ; 00006FFE add byte ptr [eax], al
END

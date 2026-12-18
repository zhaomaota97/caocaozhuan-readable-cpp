/* Ghidra pseudocode, not original source. Address: 0047cd4f */

void FUN_0047cd4f(void)

{
  char *pcVar1;
  int iVar2;
  char cVar3;
  char cVar4;
  
  cVar4 = '\0';
  pcVar1 = &DAT_004b954a;
  do {
    pcVar1[-2] = cVar4;
    *pcVar1 = cVar4;
    cVar3 = cVar4 + '\a';
    pcVar1[-1] = cVar4;
    pcVar1[2] = cVar3;
    pcVar1[4] = '\0';
    pcVar1[3] = '\0';
    pcVar1[6] = '\0';
    pcVar1[8] = cVar3;
    pcVar1[7] = '\0';
    pcVar1[10] = cVar3;
    pcVar1[0xc] = cVar3;
    pcVar1[0xb] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0x10] = '\0';
    pcVar1[0xf] = cVar3;
    pcVar1[0x12] = cVar3;
    pcVar1[0x14] = '\0';
    pcVar1[0x13] = cVar3;
    pcVar1[0x16] = '\0';
    pcVar1[0x18] = cVar3;
    pcVar1[0x17] = cVar3;
    pcVar1[0x1a] = cVar3;
    pcVar1[0x1c] = cVar3;
    pcVar1[0x1b] = cVar3;
    pcVar1 = pcVar1 + 0x20;
    cVar4 = cVar4 + '\b';
  } while ((int)pcVar1 < 0x4b994a);
  DAT_004b9588 = 0;
  DAT_004b958a = 0;
  DAT_004b9589 = 0;
  DAT_004b958c = 0xa0;
  DAT_004b958e = 0;
  DAT_004b958d = 0;
  DAT_004b9590 = 0;
  DAT_004b9592 = 0xa0;
  DAT_004b9591 = 0;
  DAT_004b9594 = 0xa0;
  DAT_004b9596 = 0xa0;
  DAT_004b9595 = 0;
  DAT_004b9598 = 0;
  DAT_004b959a = 0;
  DAT_004b9599 = 0xa0;
  DAT_004b959c = 0xa0;
  DAT_004b959e = 0;
  DAT_004b959d = 0xa0;
  DAT_004b95a0 = 0;
  DAT_004b95a2 = 0xa0;
  DAT_004b95a1 = 0xa0;
  DAT_004b95a4 = 0xa0;
  DAT_004b95a6 = 0xa0;
  DAT_004b95a5 = 0xa0;
  DAT_004b95a8 = 0x80;
  DAT_004b95aa = 0x80;
  DAT_004b95a9 = 0x80;
  DAT_004b95ac = 0xff;
  DAT_004b95ae = 0;
  DAT_004b95ad = 0;
  DAT_004b95b0 = 0;
  DAT_004b95b2 = 0xff;
  DAT_004b95b1 = 0;
  DAT_004b95b4 = 0xff;
  DAT_004b95b6 = 0xff;
  DAT_004b95b5 = 0;
  DAT_004b95b8 = 0;
  DAT_004b95ba = 0;
  DAT_004b95b9 = 0xff;
  DAT_004b95bc = 0xff;
  DAT_004b95be = 0;
  DAT_004b95bd = 0xff;
  DAT_004b95c0 = 0;
  DAT_004b95c2 = 0xff;
  DAT_004b95c1 = 0xff;
  DAT_004b95c4 = 0xff;
  DAT_004b95c6 = 0xff;
  DAT_004b95c5 = 0xff;
  FUN_0047f56c();
  DAT_004b8bdc = (HPALETTE)FUN_0047f445(0,0x100,0x4b9548);
  GetPaletteEntries(DAT_004b8bdc,0,0x100,(LPPALETTEENTRY)&DAT_004b9e10);
  iVar2 = 0;
  do {
    (&DAT_004b9548)[iVar2] = (&DAT_004b9e12)[iVar2];
    (&DAT_004b954a)[iVar2] = (&DAT_004b9e10)[iVar2];
    (&DAT_004b9549)[iVar2] = (&DAT_004b9e11)[iVar2];
    (&DAT_004b954b)[iVar2] = 0;
    iVar2 = iVar2 + 4;
  } while (iVar2 < 0x400);
  DAT_004b9ad8 = 0x100;
  DAT_004b8bd8 = 0;
  return;
}


/* Ghidra pseudocode, not original source. Address: 004297ca */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004297ca(void)

{
  undefined2 *puVar1;
  
  FUN_00426a3c((undefined1 *)&DAT_0049f1c0,8000,0);
  _DAT_00498054 = 0;
  _DAT_00498050 = 0;
  DAT_0049cef0 = 0;
  puVar1 = (undefined2 *)FUN_0047fa40(&DAT_004aeb38,0x9c50,0,4);
  FUN_00426a71(puVar1,20000,0);
  DAT_0049ceb0 = 200;
  _DAT_0049ceb2 = 0x78;
  _DAT_0049ceb8 = 0x32;
  DAT_0049ceb6 = 0x19;
  DAT_0049ceb4 = 0x3c;
  _DAT_0049cea0 = puVar1;
  DAT_0049cea4 = puVar1 + 0x13c4;
  _DAT_0049ceba = 1;
  DAT_0049ceac = DAT_0049cea4;
  _DAT_0049cea8 = DAT_0049cea4;
  return;
}


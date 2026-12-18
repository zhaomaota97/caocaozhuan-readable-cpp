/* Ghidra pseudocode, not original source. Address: 00455298 */

void __thiscall FUN_00455298(void *this,uint param_1)

{
  char cVar1;
  undefined1 *puVar2;
  byte local_8;
  byte local_7;
  
  FUN_0045f710(&local_8);
  cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  if (cVar1 == '\x02') {
    while (DAT_00497a70 != '\0') {
      FUN_0041e5f6();
    }
    puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
    FUN_004065a0(&local_8,puVar2);
    FUN_0045461c(this);
    FUN_0045503f(this,local_8,local_7);
    FUN_004544d3(this,&local_8);
    FUN_0044049e(&DAT_004b2c50 + (param_1 & 0xff) * 0x24);
  }
  return;
}


/* Ghidra pseudocode, not original source. Address: 00462005 */

void __thiscall FUN_00462005(void *this,LPSTR param_1,int param_2,undefined1 param_3)

{
  char cVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if (param_2 == 0xff) {
    wsprintfA(param_1,&DAT_004b6900,this);
  }
  else {
    uVar3 = FUN_0040681a(param_2);
    cVar1 = (char)uVar3;
    if (cVar1 == '\0') {
      bVar2 = FUN_0040c674(&DAT_004a1140 + param_2 * 0x19,
                           CONCAT31((int3)((uint)extraout_EDX >> 8),param_3));
      wsprintfA(param_1,s__s___u_0048e670,&DAT_00486ae0,(uint)bVar2);
    }
    else if (cVar1 == '\x01') {
      bVar2 = FUN_0040c674(&DAT_004a1140 + param_2 * 0x19,
                           CONCAT31((int3)((uint)extraout_ECX >> 8),param_3));
      wsprintfA(param_1,s__s___u_0048e678,&DAT_00486b00,(uint)bVar2);
    }
    else if (cVar1 == '\x02') {
      bVar2 = FUN_0040c674(&DAT_004a1140 + param_2 * 0x19,CONCAT31((int3)((uint)uVar3 >> 8),param_3)
                          );
      wsprintfA(param_1,s__s___u_0048e680,&DAT_00486af0,(uint)bVar2);
    }
    else {
      FUN_00461ef3(param_1,param_2);
    }
  }
  return;
}


/* Ghidra pseudocode, not original source. Address: 0043652e */

void __thiscall
FUN_0043652e(void *this,uint param_1,undefined1 param_2,byte *param_3,undefined1 param_4,
            undefined1 param_5,undefined1 param_6)

{
  undefined1 *puVar1;
  undefined4 extraout_ECX;
  undefined3 uVar2;
  undefined4 extraout_EDX;
  undefined2 local_8 [2];
  
  FUN_0045f710(local_8);
  puVar1 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  puVar1 = FUN_004065a0(local_8,puVar1);
  uVar2 = (undefined3)((uint)extraout_ECX >> 8);
  FUN_00435d06(this,CONCAT22((short)((uint)extraout_EDX >> 0x10),local_8[0]),CONCAT31(uVar2,param_2)
               ,param_3,CONCAT31((int3)((uint)extraout_EDX >> 8),param_4),CONCAT31(uVar2,param_5),
               CONCAT31((int3)((uint)puVar1 >> 8),param_6));
  return;
}


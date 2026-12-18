/* Ghidra pseudocode, not original source. Address: 00435b3e */

byte * __fastcall
FUN_00435b3e(void *param_1,undefined4 param_2,undefined2 param_3,uint param_4,byte param_5,
            byte *param_6,undefined1 param_7,byte param_8)

{
  byte bVar1;
  undefined2 uVar2;
  byte *local_8;
  
  local_8 = param_6;
  if ((param_4 & 0xff) == 0) {
    bVar1 = FUN_00435884((byte *)&param_3);
    if (bVar1 == 0xff) {
      *param_6 = *(byte *)((int)param_1 + 4);
      param_6 = param_6 + 1;
    }
    *param_6 = 0xff;
  }
  else {
    uVar2 = (undefined2)((uint)param_2 >> 0x10);
    if ((param_4 & 0xff) == 1) {
      local_8 = FUN_00435d06(param_1,CONCAT22(uVar2,param_3),(uint)param_5,param_6,0,
                             CONCAT31((int3)((uint)param_2 >> 8),param_7),(uint)param_8);
    }
    else {
      local_8 = FUN_00435d06(param_1,CONCAT22(uVar2,param_3),(uint)param_5,param_6,1,0xff,0xff);
    }
  }
  return local_8;
}


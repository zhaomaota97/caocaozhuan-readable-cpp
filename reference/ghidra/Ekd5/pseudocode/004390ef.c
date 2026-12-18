/* Ghidra pseudocode, not original source. Address: 004390ef */

undefined4 __cdecl FUN_004390ef(byte param_1,byte param_2,byte param_3)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  undefined4 in_EAX;
  int iVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  
  iVar4 = FUN_0041fec9(param_3,CONCAT31((int3)((uint)in_EAX >> 8),param_1),0);
  if ((iVar4 != 0) && (iVar4 = FUN_00420422(param_3,param_1,param_2,0), iVar4 != 0)) {
    cVar1 = FUN_00425ab0((int)(&DAT_004af4c0 + (uint)param_3 * 0x46));
    if (cVar1 == '\0') {
      bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      bVar3 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      if (CONCAT31(extraout_var,bVar2) != CONCAT31(extraout_var_00,bVar3)) {
        return 1;
      }
    }
    else {
      if (cVar1 != '\x01') {
        return 1;
      }
      bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      bVar3 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      if (CONCAT31(extraout_var_01,bVar2) == CONCAT31(extraout_var_02,bVar3)) {
        return 1;
      }
    }
  }
  return 0;
}


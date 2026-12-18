/* Ghidra pseudocode, not original source. Address: 0041a995 */

void __cdecl FUN_0041a995(char *param_1,uint param_2,int param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined2 local_104;
  char cStack_102;
  char cStack_101;
  undefined1 local_100;
  undefined3 uStack_ff;
  undefined2 local_fc;
  undefined4 local_fa [61];
  
  local_fc = DAT_0048b574;
  puVar2 = local_fa;
  for (iVar1 = 0x3d; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined2 *)puVar2 = 0;
  _local_104 = CONCAT13((char)((ulonglong)param_2 % 10) + '0',
                        CONCAT12((char)((ulonglong)param_2 / 10) + '0',(short)DAT_0048b56c));
  uStack_ff = (undefined3)((uint)DAT_0048b570 >> 8);
  if (param_3 == 1) {
    _local_100 = CONCAT31(uStack_ff,0x45);
  }
  else if (param_3 == 2) {
    _local_100 = CONCAT31(uStack_ff,0x53);
  }
  else {
    _local_100 = CONCAT31(uStack_ff,0x44);
  }
  FUN_0047fc7d(param_1,(char *)&local_104);
  return;
}


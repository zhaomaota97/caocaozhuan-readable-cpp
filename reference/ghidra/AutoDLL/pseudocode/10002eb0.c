/* Ghidra pseudocode, not original source. Address: 10002eb0 */


undefined2 **** __cdecl FUN_10002eb0(undefined2 ****param_1,undefined2 ****param_2,int param_3)

{
  uint *puVar1;
  undefined2 ****ppppuVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  
  puVar4 = &stack0x00000010;
  puVar3 = (undefined4 *)0x0;
  puVar1 = (uint *)FUN_10002ea0();
  ppppuVar2 = FUN_10008730(*puVar1,puVar1[1],param_1,param_2,param_3,puVar3,puVar4);
  if ((int)ppppuVar2 < 0) {
    ppppuVar2 = (undefined2 ****)0xffffffff;
  }
  return ppppuVar2;
}


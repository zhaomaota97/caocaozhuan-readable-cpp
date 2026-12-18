/* Ghidra pseudocode, not original source. Address: 0043e273 */

undefined1 __cdecl FUN_0043e273(uint param_1,undefined1 param_2,byte param_3)

{
  char cVar1;
  undefined2 *puVar2;
  undefined2 local_10 [4];
  undefined4 local_8;
  
  cVar1 = FUN_00425ad0((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  if ((cVar1 == '\a') || (local_8._0_1_ = DAT_004b2c28, (DAT_004b4230 & 4) != 0)) {
    local_8 = 1;
    puVar2 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
    local_10[0] = *puVar2;
    cVar1 = FUN_00436586(&DAT_004b2c50 + (param_1 & 0xff) * 0x24,(byte *)local_10,
                         CONCAT31((int3)((uint)puVar2 >> 8),param_2),param_3,'\0');
    if (cVar1 == -1) {
      local_8 = 0;
    }
  }
  return (undefined1)local_8;
}


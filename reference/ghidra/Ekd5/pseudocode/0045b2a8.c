/* Ghidra pseudocode, not original source. Address: 0045b2a8 */

undefined4 __cdecl FUN_0045b2a8(uint param_1,char param_2)

{
  char cVar1;
  undefined2 *puVar2;
  undefined4 extraout_EDX;
  byte local_1c;
  undefined2 local_18 [2];
  char *local_14;
  undefined4 local_10;
  int *local_c;
  char local_8;
  undefined3 uStack_7;
  
  local_c = (int *)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24);
  puVar2 = (undefined2 *)FUN_00403360((int)local_c);
  local_18[0] = *puVar2;
  local_1c = FUN_0043f8be(local_c,extraout_EDX);
  cVar1 = FUN_0043b470(local_c);
  _local_8 = CONCAT31(uStack_7,cVar1);
  local_10 = 0;
  if (((cVar1 == '\x02') || (cVar1 == '\x04')) || (cVar1 == '\x05')) {
    local_1c = 1;
  }
  FUN_00436586(local_c,(byte *)local_18,(uint)local_1c,0,'\0');
  for (local_14 = &DAT_004ac748; *local_14 != -1; local_14 = local_14 + 1) {
    if (*local_14 == param_2) {
      local_10 = 1;
    }
  }
  return local_10;
}


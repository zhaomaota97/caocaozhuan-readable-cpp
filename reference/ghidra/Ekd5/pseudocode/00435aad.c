/* Ghidra pseudocode, not original source. Address: 00435aad */

byte * __fastcall
FUN_00435aad(void *param_1,undefined4 param_2,byte param_3,char param_4,undefined1 param_5,
            byte *param_6,undefined1 param_7,undefined1 param_8)

{
  undefined3 uVar1;
  byte *local_8;
  
  local_8 = param_6;
  if (param_4 == '\0') {
    *param_6 = param_3;
    param_6[1] = 0xff;
  }
  else {
    uVar1 = (undefined3)((uint)param_2 >> 8);
    if (param_4 == '\x01') {
      local_8 = (byte *)FUN_0043652e(param_1,CONCAT31(uVar1,param_3),param_5,param_6,0,param_7,
                                     param_8);
    }
    else {
      local_8 = (byte *)FUN_0043652e(param_1,CONCAT31(uVar1,param_3),param_5,param_6,1,0xff,0xff);
    }
  }
  return local_8;
}


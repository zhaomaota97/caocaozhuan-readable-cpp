/* Ghidra pseudocode, not original source. Address: 0040a79d */

undefined4 __fastcall FUN_0040a79d(int param_1)

{
  int iVar1;
  byte local_c;
  char cStack_b;
  ushort uStack_a;
  undefined1 local_8;
  undefined1 uStack_7;
  undefined2 uStack_6;
  
  local_8 = 0;
  uStack_7 = 0;
  uStack_6 = 0;
  while( true ) {
    if (0x47 < CONCAT22(uStack_6,CONCAT11(uStack_7,local_8))) {
      return 0;
    }
    FUN_0047e9f1(CONCAT22(uStack_6,CONCAT11(uStack_7,local_8)) + 0xae,1,&local_c);
    if (((*(byte *)(param_1 + 0x34 + CONCAT22(uStack_6,CONCAT11(uStack_7,local_8)) * 3) != local_c)
        || (*(char *)(param_1 + 0x35 + CONCAT22(uStack_6,CONCAT11(uStack_7,local_8)) * 3) !=
            cStack_b)) ||
       ((ushort)*(byte *)(param_1 + 0x36 + CONCAT22(uStack_6,CONCAT11(uStack_7,local_8)) * 3) !=
        (uStack_a & 0xff))) break;
    iVar1 = CONCAT22(uStack_6,CONCAT11(uStack_7,local_8)) + 1;
    local_8 = (undefined1)iVar1;
    uStack_7 = (undefined1)((uint)iVar1 >> 8);
    uStack_6 = (undefined2)((uint)iVar1 >> 0x10);
  }
  return 1;
}


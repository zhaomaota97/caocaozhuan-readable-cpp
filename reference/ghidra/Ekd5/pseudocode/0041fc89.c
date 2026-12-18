/* Ghidra pseudocode, not original source. Address: 0041fc89 */

DWORD __thiscall FUN_0041fc89(void *this,int param_1,undefined1 *param_2)

{
  undefined1 local_408;
  undefined1 uStack_407;
  undefined1 uStack_406;
  undefined1 uStack_405;
  undefined1 local_404;
  undefined1 uStack_403;
  undefined1 uStack_402;
  undefined1 uStack_401;
  undefined1 local_400;
  undefined1 uStack_3ff;
  undefined1 uStack_3fe;
  byte bStack_3fd;
  DWORD local_8;
  
  DAT_00497af0 = &local_408;
  DAT_00497af4 = 0;
  DAT_00497ae8 = 0;
  DAT_00497ae4 = 0;
  FUN_0041921f(this,param_1 * 0xc + 0x110,0);
  FUN_00419167(this,&local_408,0xc);
  local_8 = (((CONCAT12(uStack_402,CONCAT11(uStack_403,local_404)) & 0xff) * 0x100 +
             (CONCAT12(uStack_401,CONCAT11(uStack_402,uStack_403)) & 0xff)) * 0x100 +
            (CONCAT12(local_400,CONCAT11(uStack_401,uStack_402)) & 0xff)) * 0x100 +
            (CONCAT12(uStack_3ff,CONCAT11(local_400,uStack_401)) & 0xff);
  if (param_2 != (undefined1 *)0x0) {
    FUN_0041921f(this,(((CONCAT12(uStack_3fe,CONCAT11(uStack_3ff,local_400)) & 0xff) * 0x100 +
                       (CONCAT12(bStack_3fd,CONCAT11(uStack_3fe,uStack_3ff)) & 0xff)) * 0x100 +
                      (CONCAT11(bStack_3fd,uStack_3fe) & 0xff)) * 0x100 + (uint)bStack_3fd,0);
    if (local_8 ==
        (((CONCAT12(uStack_406,CONCAT11(uStack_407,local_408)) & 0xff) * 0x100 +
         (CONCAT12(uStack_405,CONCAT11(uStack_406,uStack_407)) & 0xff)) * 0x100 +
        (CONCAT12(local_404,CONCAT11(uStack_405,uStack_406)) & 0xff)) * 0x100 +
        (CONCAT12(uStack_403,CONCAT11(local_404,uStack_405)) & 0xff)) {
      FUN_00419167(this,param_2,local_8);
    }
    else {
      FUN_0041fbd7(this,param_2,local_8);
    }
  }
  return local_8;
}


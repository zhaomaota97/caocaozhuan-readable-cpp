/* Ghidra pseudocode, not original source. Address: 00474c59 */

undefined4 __cdecl FUN_00474c59(HWND param_1,undefined4 param_2,uint param_3)

{
  undefined4 local_b24 [3];
  undefined4 local_b18 [660];
  undefined4 local_c8 [46];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485b88;
  local_10 = ExceptionList;
  if (param_3 < 0x66) {
    if (param_3 == 0x65) {
      ExceptionList = &local_10;
      FUN_0041a466();
    }
    else if (param_3 == 0x14) {
      return 0;
    }
  }
  else if (param_3 < 0x9c8a) {
    if (param_3 == 0x9c89) {
      ExceptionList = &local_10;
      FUN_0040e3a0(local_b24);
      FUN_0046d098(local_b24,0x15c,param_1);
    }
    else {
      switch(param_3) {
      case 0x66:
        ExceptionList = &local_10;
        FUN_0041a3f9();
        break;
      case 0x68:
        ExceptionList = &local_10;
        PostMessageA(DAT_004b6a68,0x10,0,0);
        break;
      case 0x69:
        ExceptionList = &local_10;
        FUN_0047af8a(DAT_004b6a60,param_1);
        break;
      case 0x6a:
        ExceptionList = &local_10;
        FUN_00449cec();
        break;
      case 0x6b:
        ExceptionList = &local_10;
        FUN_0041bf43();
        break;
      case 0x6c:
        ExceptionList = &local_10;
        FUN_00449d96();
        break;
      case 0x6d:
        ExceptionList = &local_10;
        FUN_00449cae();
        break;
      case 0x6e:
        ExceptionList = &local_10;
        FUN_00449cd2();
      }
    }
  }
  else if (param_3 == 0x9cd3) {
    ExceptionList = &local_10;
    FUN_0046838c(DAT_004b6a60,param_1);
  }
  else if (param_3 == 0x9cd6) {
    ExceptionList = &local_10;
    FUN_00475620(local_c8);
    local_8 = 0;
    FUN_0046ee76(local_c8);
    local_8 = 0xffffffff;
    FUN_004756a0((int)local_c8);
  }
  else if (param_3 == 0x9cd7) {
    ExceptionList = &local_10;
    FUN_00475700(local_b18);
    local_8 = 1;
    FUN_00471080(local_b18);
    local_8 = 0xffffffff;
    FUN_00475730((int)local_b18);
  }
  ExceptionList = local_10;
  return 0;
}


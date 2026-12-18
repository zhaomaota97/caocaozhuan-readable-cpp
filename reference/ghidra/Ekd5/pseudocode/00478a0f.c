/* Ghidra pseudocode, not original source. Address: 00478a0f */

void __cdecl FUN_00478a0f(HWND param_1,byte param_2)

{
  byte bVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  uint local_104 [64];
  
  if (param_2 == 0xff) {
    SetWindowTextA(param_1,&DAT_00486d00);
  }
  else {
    local_104[0]._0_1_ = '\0';
    bVar1 = FUN_004066e0(&DAT_004b2c50 + (uint)param_2 * 0x24,8);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      FUN_004811a0(local_104,(uint *)&DAT_00486d08);
      FUN_0047fca0((char *)local_104,&DAT_0048ec10);
    }
    bVar1 = FUN_004066e0(&DAT_004b2c50 + (uint)param_2 * 0x24,2);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_004811a0(local_104,(uint *)&DAT_00486d10);
      FUN_0047fca0((char *)local_104,&DAT_0048ec14);
    }
    bVar1 = FUN_004066e0(&DAT_004b2c50 + (uint)param_2 * 0x24,0x10);
    if (CONCAT31(extraout_var_01,bVar1) != 0) {
      FUN_004811a0(local_104,(uint *)&DAT_00486d18);
      FUN_0047fca0((char *)local_104,&DAT_0048ec18);
    }
    bVar1 = FUN_004066e0(&DAT_004b2c50 + (uint)param_2 * 0x24,4);
    if (CONCAT31(extraout_var_02,bVar1) != 0) {
      FUN_004811a0(local_104,(uint *)&DAT_00486d20);
      FUN_0047fca0((char *)local_104,&DAT_0048ec1c);
    }
    bVar1 = FUN_0041df90((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    if (bVar1 < 4) {
      bVar1 = FUN_0041df90((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      if (bVar1 < 3) {
        FUN_004811a0(local_104,(uint *)&DAT_00486ae0);
        FUN_004811a0(local_104,(uint *)&DAT_00486d30);
        FUN_0047fca0((char *)local_104,&DAT_0048ec24);
      }
    }
    else {
      FUN_004811a0(local_104,(uint *)&DAT_00486ae0);
      FUN_004811a0(local_104,(uint *)&DAT_00486d28);
      FUN_0047fca0((char *)local_104,&DAT_0048ec20);
    }
    bVar1 = FUN_0041dfd0((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    if (bVar1 < 4) {
      bVar1 = FUN_0041dfd0((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      if (bVar1 < 3) {
        FUN_004811a0(local_104,(uint *)&DAT_00486af0);
        FUN_004811a0(local_104,(uint *)&DAT_00486d30);
        FUN_0047fca0((char *)local_104,&DAT_0048ec2c);
      }
    }
    else {
      FUN_004811a0(local_104,(uint *)&DAT_00486af0);
      FUN_004811a0(local_104,(uint *)&DAT_00486d28);
      FUN_0047fca0((char *)local_104,&DAT_0048ec28);
    }
    bVar1 = FUN_0041dfb0((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    if (bVar1 < 4) {
      bVar1 = FUN_0041dfb0((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      if (bVar1 < 3) {
        FUN_004811a0(local_104,(uint *)&DAT_00486b00);
        FUN_004811a0(local_104,(uint *)&DAT_00486d30);
        FUN_0047fca0((char *)local_104,&DAT_0048ec34);
      }
    }
    else {
      FUN_004811a0(local_104,(uint *)&DAT_00486b00);
      FUN_004811a0(local_104,(uint *)&DAT_00486d28);
      FUN_0047fca0((char *)local_104,&DAT_0048ec30);
    }
    bVar1 = FUN_0041dff0((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    if (bVar1 < 4) {
      bVar1 = FUN_0041dff0((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      if (bVar1 < 3) {
        FUN_004811a0(local_104,(uint *)&DAT_00486b10);
        FUN_004811a0(local_104,(uint *)&DAT_00486d30);
        FUN_0047fca0((char *)local_104,&DAT_0048ec3c);
      }
    }
    else {
      FUN_004811a0(local_104,(uint *)&DAT_00486b10);
      FUN_004811a0(local_104,(uint *)&DAT_00486d28);
      FUN_0047fca0((char *)local_104,&DAT_0048ec38);
    }
    bVar1 = FUN_0041e010((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    if (bVar1 < 4) {
      bVar1 = FUN_0041e010((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      if (bVar1 < 3) {
        FUN_004811a0(local_104,(uint *)&DAT_00486b20);
        FUN_004811a0(local_104,(uint *)&DAT_00486d30);
        FUN_0047fca0((char *)local_104,&DAT_0048ec44);
      }
    }
    else {
      FUN_004811a0(local_104,(uint *)&DAT_00486b20);
      FUN_004811a0(local_104,(uint *)&DAT_00486d28);
      FUN_0047fca0((char *)local_104,&DAT_0048ec40);
    }
    if ((char)local_104[0] == '\0') {
      FUN_004811a0(local_104,(uint *)&DAT_00486d00);
    }
    bVar2 = FUN_00425af0(&DAT_004b2c50 + (uint)param_2 * 0x24,2);
    if (CONCAT31(extraout_var_03,bVar2) != 0) {
      FUN_0047fca0((char *)local_104,&DAT_0048ec48);
      FUN_004811a0(local_104,(uint *)&DAT_00486d38);
    }
    SetWindowTextA(param_1,(LPCSTR)local_104);
  }
  return;
}


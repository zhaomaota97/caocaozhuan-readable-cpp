/* Ghidra pseudocode, not original source. Address: 0043c975 */

void __fastcall FUN_0043c975(uint *param_1)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  
  cVar1 = FUN_00418c90((int)param_1);
  if (cVar1 == '\x02') {
    bVar2 = FUN_0043c738(param_1,0);
    bVar3 = FUN_0043c738(param_1,1);
    if ((byte)param_1[6] < 5) {
      if ((byte)param_1[6] < 2) {
        *(char *)(param_1 + 6) = (char)param_1[6] + '\x01';
      }
      else if (((char)param_1[6] == '\x04') &&
              (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,0,3,1);
      }
      else if (((char)param_1[6] == '\x02') &&
              (bVar4 = FUN_0047fb32((uint)bVar3), CONCAT31(extraout_var_00,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,0,3,1);
      }
    }
    else {
      *(char *)(param_1 + 6) = (char)param_1[6] + -1;
    }
    if (*(byte *)((int)param_1 + 0x19) < 5) {
      if (*(byte *)((int)param_1 + 0x19) < 2) {
        *(char *)((int)param_1 + 0x19) = *(char *)((int)param_1 + 0x19) + '\x01';
      }
      else if ((*(char *)((int)param_1 + 0x19) == '\x04') &&
              (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_01,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,1,3,1);
      }
      else if ((*(char *)((int)param_1 + 0x19) == '\x02') &&
              (bVar4 = FUN_0047fb32((uint)bVar3), CONCAT31(extraout_var_02,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,1,3,1);
      }
    }
    else {
      *(char *)((int)param_1 + 0x19) = *(char *)((int)param_1 + 0x19) + -1;
    }
    if (*(byte *)((int)param_1 + 0x1a) < 5) {
      if (*(byte *)((int)param_1 + 0x1a) < 2) {
        *(char *)((int)param_1 + 0x1a) = *(char *)((int)param_1 + 0x1a) + '\x01';
      }
      else if ((*(char *)((int)param_1 + 0x1a) == '\x04') &&
              (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_03,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,2,3,1);
      }
      else if ((*(char *)((int)param_1 + 0x1a) == '\x02') &&
              (bVar4 = FUN_0047fb32((uint)bVar3), CONCAT31(extraout_var_04,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,2,3,1);
      }
    }
    else {
      *(char *)((int)param_1 + 0x1a) = *(char *)((int)param_1 + 0x1a) + -1;
    }
    if (*(byte *)((int)param_1 + 0x1b) < 5) {
      if (*(byte *)((int)param_1 + 0x1b) < 2) {
        *(char *)((int)param_1 + 0x1b) = *(char *)((int)param_1 + 0x1b) + '\x01';
      }
      else if ((*(char *)((int)param_1 + 0x1b) == '\x04') &&
              (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_05,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,3,3,1);
      }
      else if ((*(char *)((int)param_1 + 0x1b) == '\x02') &&
              (bVar4 = FUN_0047fb32((uint)bVar3), CONCAT31(extraout_var_06,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,3,3,1);
      }
    }
    else {
      *(char *)((int)param_1 + 0x1b) = *(char *)((int)param_1 + 0x1b) + -1;
    }
    if ((byte)param_1[7] < 5) {
      if ((byte)param_1[7] < 2) {
        *(char *)(param_1 + 7) = (char)param_1[7] + '\x01';
      }
      else if (((char)param_1[7] == '\x04') &&
              (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_07,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,4,3,1);
      }
      else if (((char)param_1[7] == '\x02') &&
              (bVar4 = FUN_0047fb32((uint)bVar3), CONCAT31(extraout_var_08,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,4,3,1);
      }
    }
    else {
      *(char *)(param_1 + 7) = (char)param_1[7] + -1;
    }
    if (*(byte *)((int)param_1 + 0x1d) < 5) {
      if (*(byte *)((int)param_1 + 0x1d) < 2) {
        *(char *)((int)param_1 + 0x1d) = *(char *)((int)param_1 + 0x1d) + '\x01';
      }
      else if ((*(char *)((int)param_1 + 0x1d) == '\x04') &&
              (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_09,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,5,3,1);
      }
      else if ((*(char *)((int)param_1 + 0x1d) == '\x02') &&
              (bVar4 = FUN_0047fb32((uint)bVar3), CONCAT31(extraout_var_10,bVar4) != 0)) {
        FUN_0045aa5c(*param_1,5,3,1);
      }
    }
    else {
      *(char *)((int)param_1 + 0x1d) = *(char *)((int)param_1 + 0x1d) + -1;
    }
  }
  return;
}


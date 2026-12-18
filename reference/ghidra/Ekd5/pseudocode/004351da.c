/* Ghidra pseudocode, not original source. Address: 004351da */

byte __cdecl FUN_004351da(byte param_1,byte param_2,int param_3,int param_4,int param_5)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte *pbVar5;
  int iVar6;
  
  if (param_1 == param_2) {
    bVar4 = FUN_0043e320((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  }
  else if (param_1 == 0xff) {
    bVar4 = FUN_0043e320((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
  }
  else if (param_2 == 0xff) {
    bVar4 = FUN_0043e320((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  }
  else {
    pbVar5 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    bVar4 = *pbVar5;
    iVar6 = FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    bVar1 = *(byte *)(iVar6 + 1);
    pbVar5 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    bVar2 = *pbVar5;
    iVar6 = FUN_00403360((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    bVar3 = *(byte *)(iVar6 + 1);
    if (bVar3 < bVar1) {
      if (bVar4 == bVar2) {
        bVar4 = 0;
        if (param_4 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,0);
        }
        if (param_5 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,2);
        }
      }
      else if (bVar2 < bVar4) {
        if ((byte)(bVar4 - bVar2) < (byte)(bVar1 - bVar3)) {
          bVar4 = -(param_3 != 0) & 7;
          if (param_4 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,0);
          }
          if (param_5 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,2);
          }
        }
        else {
          bVar4 = (-(param_3 != 0) & 4U) + 3;
          if (param_4 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,3);
          }
          if (param_5 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,1);
          }
        }
      }
      else if ((byte)(bVar2 - bVar4) < (byte)(bVar1 - bVar3)) {
        bVar4 = -(param_3 != 0) & 4;
        if (param_4 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,0);
        }
        if (param_5 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,2);
        }
      }
      else {
        bVar4 = (-(param_3 != 0) & 3U) + 1;
        if (param_4 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,1);
        }
        if (param_5 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,3);
        }
      }
    }
    else if (bVar1 < bVar3) {
      if (bVar4 == bVar2) {
        bVar4 = 2;
        if (param_4 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,2);
        }
        if (param_5 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,0);
        }
      }
      else if (bVar2 < bVar4) {
        if ((byte)(bVar4 - bVar2) < (byte)(bVar3 - bVar1)) {
          bVar4 = (-(param_3 != 0) & 4U) + 2;
          if (param_4 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,2);
          }
          if (param_5 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,0);
          }
        }
        else {
          bVar4 = (-(param_3 != 0) & 3U) + 3;
          if (param_4 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,3);
          }
          if (param_5 != 0) {
            FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,1);
          }
        }
      }
      else if ((byte)(bVar2 - bVar4) < (byte)(bVar3 - bVar1)) {
        bVar4 = (-(param_3 != 0) & 3U) + 2;
        if (param_4 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,2);
        }
        if (param_5 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,0);
        }
      }
      else {
        bVar4 = (-(param_3 != 0) & 4U) + 1;
        if (param_4 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,1);
        }
        if (param_5 != 0) {
          FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,3);
        }
      }
    }
    else if (bVar2 < bVar4) {
      bVar4 = 3;
      if (param_4 != 0) {
        FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,3);
      }
      if (param_5 != 0) {
        FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,1);
      }
    }
    else {
      bVar4 = 1;
      if (param_4 != 0) {
        FUN_00406670(&DAT_004b2c50 + (uint)param_1 * 0x24,1);
      }
      if (param_5 != 0) {
        FUN_00406670(&DAT_004b2c50 + (uint)param_2 * 0x24,3);
      }
    }
  }
  return bVar4;
}


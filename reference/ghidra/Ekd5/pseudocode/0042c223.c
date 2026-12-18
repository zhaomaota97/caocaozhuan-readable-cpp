/* Ghidra pseudocode, not original source. Address: 0042c223 */

uint FUN_0042c223(void)

{
  bool bVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  DWORD DVar5;
  uint local_10;
  
  do {
    FUN_0042c430(0x4b6930);
    local_10 = 0;
    FUN_0042b81b(0);
    cVar2 = FUN_0040b8b0(&DAT_004ac63c);
    FUN_004759bc(0);
    if (cVar2 != '\x03') {
      iVar4 = FUN_0040be40(0x4b6a98);
      if (iVar4 == 0) {
        FUN_00475e67(&DAT_004b6a98,1);
        FUN_00476870();
        bVar3 = FUN_00418c30(0x4b0770);
        FUN_00476715(bVar3);
      }
      FUN_00476882();
    }
    switch(cVar2) {
    case '\0':
      local_10 = FUN_0040bdd7();
      break;
    case '\x01':
      local_10 = FUN_00433310(0x4b2b98);
      break;
    case '\x02':
      local_10 = FUN_004298b6();
      local_10 = local_10 & 0xffff;
      break;
    case '\x03':
      DAT_004abf9c = 0;
      do {
        bVar1 = false;
        DVar5 = GetTickCount();
        FUN_0047fb05(DVar5 % 0x7fffffff);
        bVar3 = FUN_0044f053(&DAT_004b3d08);
        switch(bVar3) {
        case 1:
          bVar1 = true;
          FUN_0040be20(&DAT_004b3d08,0);
          break;
        default:
          FUN_004759bc(0);
          break;
        case 3:
          local_10 = local_10 | 0x20;
          break;
        case 4:
          local_10 = local_10 | 0x40;
          break;
        case 5:
          FUN_0047b4f7();
          local_10 = local_10 | 8;
        }
      } while (bVar1);
      FUN_00417980(&DAT_00492f90);
      break;
    case '\x04':
      DAT_004abf9c = 0;
      DAT_004aab94 = 0;
      FUN_0040bba8();
    }
  } while ((local_10 & 0x6c) == 0);
  FUN_00475e67(&DAT_004b6a98,0);
  return local_10;
}


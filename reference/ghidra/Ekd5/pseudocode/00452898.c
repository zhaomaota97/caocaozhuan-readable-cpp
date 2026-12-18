/* Ghidra pseudocode, not original source. Address: 00452898 */

void __thiscall FUN_00452898(void *this,int param_1)

{
  char cVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  uint local_10;
  int local_c;
  int local_8;
  
  if (param_1 != 0) {
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(byte *)((int)this + 0x1b87));
  }
  switch(*(undefined1 *)((int)this + 0x1b85)) {
  case 0:
    FUN_0045389f();
    break;
  case 1:
    FUN_0045389f();
    FUN_00453913(CONCAT22(extraout_var,*(undefined2 *)((int)this + 0x1b86)));
    break;
  case 2:
    FUN_00453913((uint)*(ushort *)((int)this + 0x1b86));
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 2);
    break;
  case 3:
    FUN_00453913((uint)*(ushort *)((int)this + 0x1b86));
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) - 2);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) + 2);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
      FUN_00453840(*(char *)((int)this + 0x1b86) - 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
    }
    FUN_00453840(*(char *)((int)this + 0x1b86) - 3,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 3,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 3);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 3);
    break;
  case 4:
    FUN_00453913(CONCAT22((short)((uint)this >> 0x10),*(undefined2 *)((int)this + 0x1b86)));
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) - 2);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) + 2);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
      FUN_00453840(*(char *)((int)this + 0x1b86) - 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) - 3);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) + 3);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + 3,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
      FUN_00453840(*(char *)((int)this + 0x1b86) - 3,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
    }
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(char *)((int)this + 0x1b87) + 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(char *)((int)this + 0x1b87) + 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) - 4,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 4,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 4);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 4);
    break;
  case 5:
    FUN_0045389f();
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 2);
    break;
  case 6:
    FUN_0045389f();
    FUN_00453913(CONCAT22(extraout_var_01,*(undefined2 *)((int)this + 0x1b86)));
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 2);
    break;
  case 7:
    for (local_c = -4; local_c < 5; local_c = local_c + 1) {
      for (local_8 = -4; local_8 < 5; local_8 = local_8 + 1) {
        if (local_c < 0) {
          local_1c = -local_c;
        }
        else {
          local_1c = local_c;
        }
        if (local_8 < 0) {
          local_20 = -local_8;
        }
        else {
          local_20 = local_8;
        }
        if (4 - local_1c == local_20) {
          FUN_00453840(*(char *)((int)this + 0x1b86) + (char)local_8,
                       *(char *)((int)this + 0x1b87) + (char)local_c);
        }
      }
    }
    break;
  case 8:
    for (local_c = -4; local_c < 5; local_c = local_c + 1) {
      for (local_8 = -4; local_8 < 5; local_8 = local_8 + 1) {
        if (local_c < 0) {
          local_24 = -local_c;
        }
        else {
          local_24 = local_c;
        }
        if (local_8 < 0) {
          local_28 = -local_8;
        }
        else {
          local_28 = local_8;
        }
        if (4 - local_24 == local_28) {
          FUN_00453840(*(char *)((int)this + 0x1b86) + (char)local_8,
                       *(char *)((int)this + 0x1b87) + (char)local_c);
        }
      }
    }
    for (local_c = -5; local_c < 6; local_c = local_c + 1) {
      for (local_8 = -5; local_8 < 6; local_8 = local_8 + 1) {
        if (local_c < 0) {
          local_2c = -local_c;
        }
        else {
          local_2c = local_c;
        }
        if (local_8 < 0) {
          local_30 = -local_8;
        }
        else {
          local_30 = local_8;
        }
        if (5 - local_2c == local_30) {
          FUN_00453840(*(char *)((int)this + 0x1b86) + (char)local_8,
                       *(char *)((int)this + 0x1b87) + (char)local_c);
        }
      }
    }
    break;
  case 9:
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 2);
    break;
  case 10:
    FUN_00453978();
    break;
  case 0xc:
    FUN_0045389f();
    FUN_00453913(CONCAT22(extraout_var_02,*(undefined2 *)((int)this + 0x1b86)));
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) - 2);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) + 2);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
      FUN_00453840(*(char *)((int)this + 0x1b86) - 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
    }
    FUN_00453840(*(char *)((int)this + 0x1b86) - 3,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 3,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 3);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 3);
    break;
  case 0xd:
    FUN_0045389f();
    FUN_00453913(CONCAT22(extraout_var_00,*(undefined2 *)((int)this + 0x1b86)));
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) - 2);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) + 2);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
      FUN_00453840(*(char *)((int)this + 0x1b86) - 2,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) - 3);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + (char)local_10,
                   *(char *)((int)this + 0x1b87) + 3);
    }
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      FUN_00453840(*(char *)((int)this + 0x1b86) + 3,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
      FUN_00453840(*(char *)((int)this + 0x1b86) - 3,
                   *(char *)((int)this + 0x1b87) + -1 + (char)local_10);
    }
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(char *)((int)this + 0x1b87) + 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) + 2,*(char *)((int)this + 0x1b87) - 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) - 2,*(char *)((int)this + 0x1b87) + 2);
    FUN_00453840(*(char *)((int)this + 0x1b86) - 4,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(char *)((int)this + 0x1b86) + 4,*(byte *)((int)this + 0x1b87));
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) - 4);
    FUN_00453840(*(byte *)((int)this + 0x1b86),*(char *)((int)this + 0x1b87) + 4);
    break;
  case 0xe:
    for (local_10 = 0; local_10 < 3; local_10 = local_10 + 1) {
      cVar1 = (char)local_10;
      FUN_00453840(*(char *)((int)this + 0x1b86) - 3,*(char *)((int)this + 0x1b87) + -1 + cVar1);
      FUN_00453840(*(char *)((int)this + 0x1b86) + 3,*(char *)((int)this + 0x1b87) + -1 + cVar1);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + cVar1,*(char *)((int)this + 0x1b87) - 3);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -1 + cVar1,*(char *)((int)this + 0x1b87) + 3);
    }
    break;
  case 0xf:
    for (local_10 = 0; local_10 < 5; local_10 = local_10 + 1) {
      cVar1 = (char)local_10;
      FUN_00453840(*(char *)((int)this + 0x1b86) + -2 + cVar1,*(char *)((int)this + 0x1b87) - 3);
      FUN_00453840(*(char *)((int)this + 0x1b86) + -2 + cVar1,*(char *)((int)this + 0x1b87) + 3);
      FUN_00453840(*(char *)((int)this + 0x1b86) - 3,*(char *)((int)this + 0x1b87) + -2 + cVar1);
      FUN_00453840(*(char *)((int)this + 0x1b86) + 3,*(char *)((int)this + 0x1b87) + -2 + cVar1);
    }
  }
  return;
}


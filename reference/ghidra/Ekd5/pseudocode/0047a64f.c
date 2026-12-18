/* Ghidra pseudocode, not original source. Address: 0047a64f */

void __thiscall FUN_0047a64f(void *this,int param_1)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  LRESULT LVar6;
  uint uVar7;
  char *pcVar8;
  undefined3 extraout_var;
  int iVar9;
  undefined2 extraout_var_02;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  uint extraout_EDX;
  undefined4 extraout_EDX_00;
  uint extraout_EDX_01;
  undefined4 extraout_EDX_02;
  COLORREF local_58;
  undefined4 local_54;
  uint local_50;
  tagRECT local_34;
  uint local_24 [4];
  WPARAM local_14;
  UINT local_10;
  ushort *local_c;
  uint local_8;
  
  local_c = (ushort *)FUN_00463f9c(this,*(undefined4 *)(param_1 + 8));
  local_34.left = *(int *)(param_1 + 0x1c);
  local_34.top = *(LONG *)(param_1 + 0x20);
  local_34.right = *(int *)(param_1 + 0x24);
  local_34.bottom = *(LONG *)(param_1 + 0x28);
  bVar1 = FUN_00477adc(local_c);
  (**(code **)(*(int *)this + 0x18))(param_1);
  local_54 = 1;
  LVar6 = SendMessageA(*(HWND *)((int)this + 0x10),0x102c,*(WPARAM *)(param_1 + 8),2);
  local_8 = (uint)(LVar6 == 2);
  local_58 = 0xffffffff;
  for (local_14 = 0; (int)local_14 < (int)(uint)*(byte *)((int)this + 0x14); local_14 = local_14 + 1
      ) {
    SendMessageA(*(HWND *)((int)this + 0x10),0x1019,local_14,(LPARAM)&local_54);
    uVar7 = local_50 & 3;
    if (uVar7 == 0) {
      local_10 = 0x8024;
    }
    else if (uVar7 == 1) {
      local_10 = 0x8026;
    }
    else if (uVar7 == 2) {
      local_10 = 0x8025;
    }
    else {
      local_10 = 0x8024;
    }
    LVar6 = SendMessageA(*(HWND *)((int)this + 0x10),0x101d,local_14,0);
    local_34.right = local_34.left + -5 + LVar6;
    local_34.left = local_34.left + 5;
    switch(*(undefined4 *)(*(int *)((int)this + 0x18) + local_14 * 4)) {
    case 0:
      pcVar8 = (char *)FUN_00407757((int)local_c);
      FUN_0047fc7d((char *)local_24,pcVar8);
      break;
    case 1:
      if (local_8 == 0) {
        FUN_00406610((int)local_c);
        uVar2 = FUN_004065d0((int)local_c);
        uVar7 = CONCAT31(extraout_var,uVar2);
        bVar3 = FUN_00406610((int)local_c);
        iVar9 = FUN_00468c7d(bVar3,uVar7);
        if ((iVar9 != 0) && (uVar5 = FUN_00409500(local_c), CONCAT22(extraout_var_02,uVar5) < 0xae))
        {
          local_58 = 0x80;
        }
      }
      bVar3 = FUN_00406610((int)local_c);
      FUN_0047fc7d((char *)local_24,(&PTR_DAT_0048bea8)[bVar3]);
      break;
    case 2:
      FUN_004065d0((int)local_c);
      FUN_00480422((undefined1 *)local_24,&DAT_0048ec7c);
      break;
    case 3:
      cVar4 = FUN_00406650((int)local_c);
      if (cVar4 == -1) {
        FUN_00481190(local_24,(uint *)&DAT_00486ad4);
      }
      else {
        FUN_00406650((int)local_c);
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecc8);
      }
      break;
    case 4:
      uVar7 = (uint)bVar1;
      if (uVar7 == 0xff) {
        FUN_0040721b(local_c,0xff);
        FUN_0040721b(local_c,extraout_EDX_00);
        FUN_00480422((undefined1 *)local_24,s__3u__3u_0048ec88);
      }
      else {
        if ((local_8 == 0) &&
           (bVar3 = FUN_004066e0(&DAT_004b2c50 + (uint)bVar1 * 0x24,0x10), uVar7 = extraout_EDX,
           CONCAT31(extraout_var_00,bVar3) != 0)) {
          local_58 = 0x80;
        }
        FUN_0040721b(local_c,uVar7);
        FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        FUN_00480422((undefined1 *)local_24,s__3u__3u_0048ec80);
      }
      break;
    case 5:
      uVar7 = (uint)bVar1;
      if (uVar7 == 0xff) {
        FUN_0040724a(local_c,0xff);
        FUN_0040724a(local_c,extraout_EDX_02);
        FUN_00480422((undefined1 *)local_24,s__3u__3u_0048ec98);
      }
      else {
        if ((local_8 == 0) &&
           (bVar3 = FUN_004066e0(&DAT_004b2c50 + (uint)bVar1 * 0x24,4), uVar7 = extraout_EDX_01,
           CONCAT31(extraout_var_01,bVar3) != 0)) {
          local_58 = 0x80;
        }
        FUN_0040724a(local_c,uVar7);
        FUN_00472840((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        FUN_00480422((undefined1 *)local_24,s__3u__3u_0048ec90);
      }
      break;
    case 6:
      if (bVar1 == 0xff) {
        FUN_00407126(local_c,0xff);
        FUN_00480422((undefined1 *)local_24,&DAT_0048eca4);
      }
      else {
        if (local_8 == 0) {
          bVar3 = FUN_0041df90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          if (bVar3 < 3) {
            local_58 = 0x80;
          }
          else {
            bVar3 = FUN_0041df90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            if (3 < bVar3) {
              local_58 = 0xff0000;
            }
          }
        }
        FUN_0043f4fe((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        FUN_00480422((undefined1 *)local_24,&DAT_0048eca0);
      }
      break;
    case 7:
      if (bVar1 == 0xff) {
        FUN_00407188(local_c,0xff);
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecac);
      }
      else {
        if (local_8 == 0) {
          bVar3 = FUN_0041dfd0((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          if (bVar3 < 3) {
            local_58 = 0x80;
          }
          else {
            bVar3 = FUN_0041dfd0((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            if (3 < bVar3) {
              local_58 = 0xff0000;
            }
          }
        }
        FUN_0043f5e3((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        FUN_00480422((undefined1 *)local_24,&DAT_0048eca8);
      }
      break;
    case 8:
      if (bVar1 == 0xff) {
        FUN_00407157(local_c,0xff);
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecb4);
      }
      else {
        if (local_8 == 0) {
          bVar3 = FUN_0041dfb0((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          if (bVar3 < 3) {
            local_58 = 0x80;
          }
          else {
            bVar3 = FUN_0041dfb0((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            if (3 < bVar3) {
              local_58 = 0xff0000;
            }
          }
        }
        FUN_0043f595((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecb0);
      }
      break;
    case 9:
      if (bVar1 == 0xff) {
        FUN_004071b9(local_c,0xff);
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecbc);
      }
      else {
        if (local_8 == 0) {
          bVar3 = FUN_0041dff0((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          if (bVar3 < 3) {
            local_58 = 0x80;
          }
          else {
            bVar3 = FUN_0041dff0((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            if (3 < bVar3) {
              local_58 = 0xff0000;
            }
          }
        }
        FUN_0043f631((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecb8);
      }
      break;
    case 10:
      if (bVar1 == 0xff) {
        FUN_004071ea(local_c,0xff);
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecc4);
      }
      else {
        if (local_8 == 0) {
          bVar3 = FUN_0041e010((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          if (bVar3 < 3) {
            local_58 = 0x80;
          }
          else {
            bVar3 = FUN_0041e010((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            if (3 < bVar3) {
              local_58 = 0xff0000;
            }
          }
        }
        FUN_0043f67f((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        FUN_00480422((undefined1 *)local_24,&DAT_0048ecc0);
      }
    }
    if (local_58 != 0xffffffff) {
      local_58 = SetTextColor(*(HDC *)(param_1 + 0x18),local_58);
    }
    FUN_00464d62(this,param_1,(LPSTR)local_24,&local_34,local_10);
    local_34.left = local_34.right + 5;
    if (local_58 != 0xffffffff) {
      SetTextColor(*(HDC *)(param_1 + 0x18),local_58);
      local_58 = 0xffffffff;
    }
  }
  return;
}


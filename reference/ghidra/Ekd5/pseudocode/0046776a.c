/* Ghidra pseudocode, not original source. Address: 0046776a */

void __thiscall FUN_0046776a(void *this,int param_1)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  LRESULT LVar4;
  uint uVar5;
  undefined4 uVar6;
  HIMAGELIST himl;
  uint uVar7;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  LPCSTR pCVar8;
  int iVar9;
  int x;
  undefined4 extraout_ECX;
  HDC hdcDst;
  UINT fStyle;
  COLORREF local_68;
  undefined4 local_64;
  uint local_60;
  tagRECT local_44;
  CHAR local_34 [32];
  WPARAM local_14;
  UINT local_10;
  uint local_c;
  byte *local_8;
  
  local_8 = (byte *)FUN_00463f9c(this,*(undefined4 *)(param_1 + 8));
  local_44.left = *(int *)(param_1 + 0x1c);
  local_44.top = *(int *)(param_1 + 0x20);
  local_44.right = *(int *)(param_1 + 0x24);
  local_44.bottom = *(int *)(param_1 + 0x28);
  (**(code **)(*(int *)this + 0x18))(param_1);
  local_64 = 1;
  LVar4 = SendMessageA(*(HWND *)((int)this + 0x10),0x102c,*(WPARAM *)(param_1 + 8),2);
  local_c = (uint)(LVar4 == 2);
  local_68 = 0xffffffff;
  for (local_14 = 0; (int)local_14 < (int)(uint)*(byte *)((int)this + 0x14); local_14 = local_14 + 1
      ) {
    SendMessageA(*(HWND *)((int)this + 0x10),0x1019,local_14,(LPARAM)&local_64);
    uVar5 = local_60 & 3;
    if (uVar5 == 0) {
      local_10 = 0x8024;
    }
    else if (uVar5 == 1) {
      local_10 = 0x8026;
    }
    else if (uVar5 == 2) {
      local_10 = 0x8025;
    }
    else {
      local_10 = 0x8024;
    }
    LVar4 = SendMessageA(*(HWND *)((int)this + 0x10),0x101d,local_14,0);
    local_44.right = local_44.left + -5 + LVar4;
    iVar9 = local_44.left + 5;
    uVar6 = *(undefined4 *)(*(int *)((int)this + 0x18) + local_14 * 4);
    switch(uVar6) {
    case 0:
      uVar6 = FUN_0045f710(&DAT_004a1140 + (uint)*local_8 * 0x19);
      wsprintfA(local_34,&DAT_0048e6cc,uVar6);
      fStyle = 1;
      iVar9 = (local_44.top + -0x10 + local_44.bottom) / 2;
      x = local_44.left + 1;
      hdcDst = *(HDC *)(param_1 + 0x18);
      bVar2 = FUN_00472c70((int)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      uVar5 = (uint)bVar2;
      himl = (HIMAGELIST)SendMessageA(*(HWND *)((int)this + 0x10),0x1002,1,0);
      ImageList_Draw(himl,uVar5,hdcDst,x,iVar9,fStyle);
      iVar9 = local_44.left + 0x11;
      break;
    case 1:
      local_44.left = iVar9;
      uVar5 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      if ((uVar5 & 0xff) == 2) {
        wsprintfA(local_34,&DAT_0048e6d0);
        iVar9 = local_44.left;
      }
      else {
        wsprintfA(local_34,&DAT_0048e6d4,(uint)local_8[2]);
        iVar9 = local_44.left;
      }
      break;
    case 2:
      local_44.left = iVar9;
      uVar5 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      if ((uVar5 & 0xff) == 2) {
        wsprintfA(local_34,&DAT_0048e6d8);
        iVar9 = local_44.left;
      }
      else if (local_8[3] == 0xff) {
        wsprintfA(local_34,&DAT_00486ad4);
        iVar9 = local_44.left;
      }
      else {
        wsprintfA(local_34,&DAT_0048e6dc,(uint)local_8[3]);
        iVar9 = local_44.left;
      }
      break;
    case 3:
      local_44.left = iVar9;
      uVar5 = FUN_0040c63a((int)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      wsprintfA(local_34,(&PTR_DAT_0048bc20)[uVar5 & 0xff]);
      iVar9 = local_44.left;
      break;
    case 4:
      local_44.left = iVar9;
      uVar5 = FUN_0040c812((uint)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      wsprintfA(local_34,(&PTR_DAT_0048bc50)[uVar5 & 0xff]);
      iVar9 = local_44.left;
      break;
    case 5:
      local_44.left = iVar9;
      FUN_004620ff(local_34,(uint)*local_8,local_8[2]);
      iVar9 = local_44.left;
      break;
    case 6:
      local_44.left = iVar9;
      iVar9 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8));
      if (iVar9 == 0) {
        uVar5 = FUN_0040e1d0(0x4b0770);
        uVar7 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*local_8 * 0x19));
        if (uVar5 < uVar7) {
          local_68 = SetTextColor(*(HDC *)(param_1 + 0x18),0x80);
        }
      }
      iVar9 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      wsprintfA(local_34,&DAT_0048e6e0,iVar9);
      iVar9 = local_44.left;
      break;
    case 7:
      local_44.left = iVar9;
      bVar1 = FUN_0040c72a((uint)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      if (CONCAT31(extraout_var_00,bVar1) == 0) {
        bVar2 = FUN_0040db3e(&DAT_004b0770,*local_8);
        wsprintfA(local_34,&DAT_0048e6fc,(uint)bVar2);
        iVar9 = local_44.left;
      }
      else {
        bVar2 = FUN_0040d73b(&DAT_004b0770,*local_8);
        bVar3 = FUN_00467676((uint)*local_8);
        wsprintfA(local_34,&DAT_0048e6f8,(uint)bVar2 + (uint)bVar3);
        iVar9 = local_44.left;
      }
      break;
    case 8:
      if (*(int *)(local_8 + 4) == 0) {
        local_44.left = iVar9;
        iVar9 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8));
        if (iVar9 == 0) {
          local_68 = SetTextColor(*(HDC *)(param_1 + 0x18),0x80);
        }
        wsprintfA(local_34,&DAT_0048e704);
        iVar9 = local_44.left;
      }
      else {
        local_44.left = iVar9;
        wsprintfA(local_34,&DAT_0048e700);
        iVar9 = local_44.left;
      }
      break;
    case 9:
      local_44.left = iVar9;
      uVar5 = FUN_0040c7a9(&DAT_004a1140 + (uint)*local_8 * 0x19,
                           CONCAT31((int3)((uint)uVar6 >> 8),local_8[2]));
      if (uVar5 == 0xffff) {
        iVar9 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8));
        if (iVar9 == 0) {
          local_68 = SetTextColor(*(HDC *)(param_1 + 0x18),0x80);
        }
        wsprintfA(local_34,&DAT_0048e6e8,&DAT_0048e6e4);
        iVar9 = local_44.left;
      }
      else {
        uVar5 = FUN_0040c7a9(&DAT_004a1140 + (uint)*local_8 * 0x19,
                             CONCAT31((int3)((uint)extraout_ECX >> 8),local_8[2]));
        wsprintfA(local_34,&DAT_0048e6ec,uVar5);
        iVar9 = local_44.left;
      }
      break;
    case 10:
      local_44.left = iVar9;
      iVar9 = FUN_0040c76e((uint)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      if (iVar9 == 0) {
        wsprintfA(local_34,&DAT_00486ec4);
        iVar9 = local_44.left;
      }
      else {
        if (local_c == 0) {
          local_68 = SetTextColor(*(HDC *)(param_1 + 0x18),0x80);
        }
        wsprintfA(local_34,&DAT_00486ec0);
        iVar9 = local_44.left;
      }
      break;
    case 0xb:
      local_44.left = iVar9;
      bVar1 = FUN_0040c72a((uint)(&DAT_004a1140 + (uint)*local_8 * 0x19));
      if (CONCAT31(extraout_var,bVar1) == 0) {
        bVar2 = FUN_0040db3e(&DAT_004b0770,*local_8);
        wsprintfA(local_34,&DAT_0048e6f4,(uint)bVar2);
        iVar9 = local_44.left;
      }
      else {
        bVar2 = FUN_0040d73b(&DAT_004b0770,*local_8);
        wsprintfA(local_34,&DAT_0048e6f0,(uint)bVar2);
        iVar9 = local_44.left;
      }
      break;
    case 0xc:
      if (*(int *)(local_8 + 8) == -1) {
        local_44.left = iVar9;
        if (local_c == 0) {
          local_68 = SetTextColor(*(HDC *)(param_1 + 0x18),0x80);
        }
        wsprintfA(local_34,&DAT_00486eb8);
        iVar9 = local_44.left;
      }
      else {
        local_44.left = iVar9;
        pCVar8 = (LPCSTR)FUN_00407757((int)(&DAT_004a1b68 + *(int *)(local_8 + 8) * 0x48));
        wsprintfA(local_34,pCVar8);
        iVar9 = local_44.left;
      }
    }
    local_44.left = iVar9;
    FUN_00464d62(this,param_1,local_34,&local_44,local_10);
    local_44.left = local_44.right + 5;
    if (local_68 != 0xffffffff) {
      SetTextColor(*(HDC *)(param_1 + 0x18),local_68);
      local_68 = 0xffffffff;
    }
  }
  return;
}


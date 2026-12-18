/* Ghidra pseudocode, not original source. Address: 004655e5 */

void __thiscall FUN_004655e5(void *this,int param_1)

{
  byte bVar1;
  int iVar2;
  undefined *puVar3;
  LRESULT LVar4;
  int iVar5;
  undefined4 uVar6;
  HIMAGELIST himl;
  uint uVar7;
  HDC hdcDst;
  UINT fStyle;
  undefined4 local_5c;
  uint local_58;
  tagRECT local_3c;
  CHAR local_2c [32];
  WPARAM local_c;
  UINT local_8;
  
  local_3c.left = *(int *)(param_1 + 0x1c);
  local_3c.top = *(int *)(param_1 + 0x20);
  local_3c.right = *(int *)(param_1 + 0x24);
  local_3c.bottom = *(int *)(param_1 + 0x28);
  iVar2 = FUN_00463f9c(this,*(undefined4 *)(param_1 + 8));
  puVar3 = &DAT_004af4c0 + iVar2 * 0x46;
  (**(code **)(*(int *)this + 0x18))(param_1);
  local_5c = 1;
  for (local_c = 0; (int)local_c < (int)(uint)*(byte *)((int)this + 0x14); local_c = local_c + 1) {
    SendMessageA(*(HWND *)((int)this + 0x10),0x1019,local_c,(LPARAM)&local_5c);
    uVar7 = local_58 & 3;
    if (uVar7 == 0) {
      local_8 = 0x8024;
    }
    else if (uVar7 == 1) {
      local_8 = 0x8026;
    }
    else if (uVar7 == 2) {
      local_8 = 0x8025;
    }
    else {
      local_8 = 0x8024;
    }
    LVar4 = SendMessageA(*(HWND *)((int)this + 0x10),0x101d,local_c,0);
    local_3c.right = local_3c.left + -5 + LVar4;
    iVar5 = local_3c.left + 5;
    iVar2 = *(int *)(*(int *)((int)this + 0x18) + local_c * 4);
    if (iVar2 == 0) {
      uVar6 = FUN_0045f710(puVar3);
      wsprintfA(local_2c,&DAT_0048e6c4,uVar6);
      fStyle = 1;
      iVar2 = (local_3c.top + -0x10 + local_3c.bottom) / 2;
      iVar5 = local_3c.left + 1;
      hdcDst = *(HDC *)(param_1 + 0x18);
      bVar1 = FUN_0041c330((int)puVar3);
      uVar7 = (uint)bVar1;
      himl = (HIMAGELIST)SendMessageA(*(HWND *)((int)this + 0x10),0x1002,1,0);
      ImageList_Draw(himl,uVar7,hdcDst,iVar5,iVar2,fStyle);
      local_3c.left = local_3c.left + 0x11;
    }
    else {
      local_3c.left = iVar5;
      if (iVar2 == 1) {
        bVar1 = FUN_0043e320((int)puVar3);
        wsprintfA(local_2c,(&PTR_DAT_0048bd40)[bVar1]);
      }
      else if (iVar2 == 2) {
        iVar2 = (**(code **)(*(int *)this + 0x54))();
        if ((iVar2 != 0) &&
           (iVar2 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8)), iVar2 == 0)) {
          SetTextColor(*(HDC *)(param_1 + 0x18),0x80);
        }
        bVar1 = FUN_00425ad0((int)puVar3);
        wsprintfA(local_2c,&DAT_0048e6c8,(uint)bVar1);
      }
    }
    FUN_00464d62(this,param_1,local_2c,&local_3c,local_8);
    local_3c.left = local_3c.right + 5;
  }
  return;
}


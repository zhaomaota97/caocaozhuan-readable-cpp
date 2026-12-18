/* Ghidra pseudocode, not original source. Address: 004646af */

/* WARNING: Unable to track spacebase fully for stack */

void __thiscall FUN_004646af(void *this,undefined4 param_1,int param_2,int param_3)

{
  void *pvVar1;
  undefined *this_00;
  uint uVar2;
  int iVar3;
  LRESULT LVar4;
  void **ppvVar5;
  void **ppvVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  undefined1 *puVar20;
  undefined1 *puVar21;
  void *local_48;
  HBRUSH local_44;
  undefined *local_40;
  HGDIOBJ local_3c;
  undefined4 local_38;
  int local_34;
  LRESULT local_30;
  int local_2c;
  int local_28;
  HWND local_24;
  int local_20;
  int local_1c;
  int local_14;
  HPEN local_10;
  int local_c;
  HPEN local_8;
  
  local_48 = this;
  if ((DAT_004b6050 & 1) == 0) {
    DAT_004b6050 = DAT_004b6050 | 1;
    FUN_0040ac82(&DAT_004b6168,2,5);
    FUN_0040ac82(&DAT_004b6274,2,5);
    FUN_0040ac82(&DAT_004b6380,2,5);
    FUN_0040ac82(&DAT_004b648c,2,5);
    FUN_00481100(0x464994);
  }
  ppvVar6 = &local_48;
  if (param_3 == *(int *)((int)local_48 + 0x28)) {
    local_40 = &DAT_004b6168;
  }
  else if (param_3 == *(int *)((int)local_48 + 0x2c)) {
    local_40 = &DAT_004b6274;
  }
  else if (param_3 == 0x10000aa) {
    local_40 = &DAT_004b6380;
  }
  else {
    local_40 = &DAT_004b648c;
  }
  local_24 = *(HWND *)((int)local_48 + 0xc);
  while( true ) {
    ppvVar6[-1] = (void *)0xfffffff0;
    ppvVar6[-2] = local_24;
    ppvVar5 = ppvVar6 + -3;
    ppvVar6[-3] = (void *)0x464770;
    uVar2 = GetWindowLongA(ppvVar6[-2],(int)ppvVar6[-1]);
    if ((uVar2 & 0x40000000) != 0x40000000) break;
    *(HWND *)((int)ppvVar5 + -4) = local_24;
    ppvVar6 = (void **)((int)ppvVar5 + -8);
    *(undefined4 *)((int)ppvVar5 + -8) = 0x464786;
    local_24 = GetParent(*(HWND *)((int)ppvVar5 + -4));
  }
  local_38 = 0;
  local_34 = 0;
  *(undefined4 **)((int)ppvVar5 + -4) = &local_38;
  *(undefined4 *)((int)ppvVar5 + -8) = *(undefined4 *)((int)local_48 + 0x10);
  puVar7 = (undefined1 *)((int)ppvVar5 + -0xc);
  *(undefined4 *)((int)ppvVar5 + -0xc) = 0x4647aa;
  ClientToScreen(*(HWND *)((int)ppvVar5 + -8),*(LPPOINT *)((int)ppvVar5 + -4));
  *(undefined4 **)(puVar7 + -4) = &local_38;
  *(HWND *)(puVar7 + -8) = local_24;
  puVar8 = puVar7 + -0xc;
  *(undefined4 *)(puVar7 + -0xc) = 0x4647b8;
  ScreenToClient(*(HWND *)(puVar7 + -8),*(LPPOINT *)(puVar7 + -4));
  *(int **)(puVar8 + -4) = &local_20;
  pvVar1 = local_48;
  *(undefined4 *)(puVar8 + -8) = 0x4647c4;
  FUN_00464239(pvVar1,*(LPRECT *)(puVar8 + -4));
  pvVar1 = local_48;
  local_2c = local_14 - local_1c;
  *(undefined4 *)(puVar8 + -4) = 0x4647d5;
  local_30 = FUN_0046400e((int)pvVar1);
  if (local_30 <= param_2) {
    local_1c = local_1c + local_2c * (param_2 - local_30);
    local_14 = local_14 + local_2c * (param_2 - local_30);
    local_34 = local_34 + local_2c * local_30;
    *(undefined4 *)(puVar8 + -4) = 0;
    *(undefined4 **)(puVar8 + -8) = &local_38;
    *(int **)(puVar8 + -0xc) = &local_20;
    *(int *)(puVar8 + -0x10) = param_3;
    *(undefined4 *)(puVar8 + -0x14) = param_1;
    this_00 = local_40;
    *(undefined4 *)(puVar8 + -0x18) = 0x464831;
    iVar3 = FUN_0040ad27(this_00,*(HDC *)(puVar8 + -0x14),*(uint *)(puVar8 + -0x10),
                         *(int **)(puVar8 + -0xc),*(int **)(puVar8 + -8),*(int *)(puVar8 + -4));
    if (iVar3 == 0) {
      *(int *)(puVar8 + -4) = param_3;
      puVar9 = puVar8 + -8;
      *(undefined4 *)(puVar8 + -8) = 0x46483f;
      local_44 = CreateSolidBrush(*(COLORREF *)(puVar8 + -4));
      *(HBRUSH *)(puVar9 + -4) = local_44;
      *(int **)(puVar9 + -8) = &local_20;
      *(undefined4 *)(puVar9 + -0xc) = param_1;
      puVar10 = puVar9 + -0x10;
      *(undefined4 *)(puVar9 + -0x10) = 0x464854;
      FillRect(*(HDC *)(puVar9 + -0xc),*(RECT **)(puVar9 + -8),*(HBRUSH *)(puVar9 + -4));
      *(HBRUSH *)(puVar10 + -4) = local_44;
      puVar8 = puVar10 + -8;
      *(undefined4 *)(puVar10 + -8) = 0x46485e;
      DeleteObject(*(HGDIOBJ *)(puVar10 + -4));
    }
  }
  *(undefined4 *)(puVar8 + -4) = 0xffffff;
  *(undefined4 *)(puVar8 + -8) = 1;
  *(undefined4 *)(puVar8 + -0xc) = 0;
  puVar11 = puVar8 + -0x10;
  *(undefined4 *)(puVar8 + -0x10) = 0x46486d;
  local_8 = CreatePen(*(int *)(puVar8 + -0xc),*(int *)(puVar8 + -8),*(COLORREF *)(puVar8 + -4));
  if (param_3 == 0x1000015) {
    *(undefined4 *)(puVar11 + -4) = 0xa4a0a0;
    *(undefined4 *)(puVar11 + -8) = 1;
    *(undefined4 *)(puVar11 + -0xc) = 0;
    puVar12 = puVar11 + -0x10;
    *(undefined4 *)(puVar11 + -0x10) = 0x464888;
    local_10 = CreatePen(*(int *)(puVar11 + -0xc),*(int *)(puVar11 + -8),*(COLORREF *)(puVar11 + -4)
                        );
  }
  else {
    *(undefined4 *)(puVar11 + -4) = 0xc0c0c0;
    *(undefined4 *)(puVar11 + -8) = 1;
    *(undefined4 *)(puVar11 + -0xc) = 0;
    puVar12 = puVar11 + -0x10;
    *(undefined4 *)(puVar11 + -0x10) = 0x46489c;
    local_10 = CreatePen(*(int *)(puVar11 + -0xc),*(int *)(puVar11 + -8),*(COLORREF *)(puVar11 + -4)
                        );
  }
  *(HPEN *)(puVar12 + -4) = local_10;
  *(undefined4 *)(puVar12 + -8) = param_1;
  puVar13 = puVar12 + -0xc;
  *(undefined4 *)(puVar12 + -0xc) = 0x4648ad;
  local_3c = SelectObject(*(HDC *)(puVar12 + -8),*(HGDIOBJ *)(puVar12 + -4));
  local_28 = local_20;
  for (local_c = 0; local_c < (int)(uint)*(byte *)((int)local_48 + 0x14); local_c = local_c + 1) {
    *(HPEN *)(puVar13 + -4) = local_8;
    *(undefined4 *)(puVar13 + -8) = param_1;
    puVar14 = puVar13 + -0xc;
    *(undefined4 *)(puVar13 + -0xc) = 0x4648e7;
    SelectObject(*(HDC *)(puVar13 + -8),*(HGDIOBJ *)(puVar13 + -4));
    *(undefined4 *)(puVar14 + -4) = 0;
    *(int *)(puVar14 + -8) = local_1c;
    *(int *)(puVar14 + -0xc) = local_28;
    *(undefined4 *)(puVar14 + -0x10) = param_1;
    puVar15 = puVar14 + -0x14;
    *(undefined4 *)(puVar14 + -0x14) = 0x4648fb;
    MoveToEx(*(HDC *)(puVar14 + -0x10),*(int *)(puVar14 + -0xc),*(int *)(puVar14 + -8),
             *(LPPOINT *)(puVar14 + -4));
    *(int *)(puVar15 + -4) = local_14;
    *(int *)(puVar15 + -8) = local_28;
    *(undefined4 *)(puVar15 + -0xc) = param_1;
    puVar16 = puVar15 + -0x10;
    *(undefined4 *)(puVar15 + -0x10) = 0x46490d;
    LineTo(*(HDC *)(puVar15 + -0xc),*(int *)(puVar15 + -8),*(int *)(puVar15 + -4));
    *(undefined4 *)(puVar16 + -4) = 0;
    *(int *)(puVar16 + -8) = local_c;
    *(undefined4 *)(puVar16 + -0xc) = 0x101d;
    *(undefined4 *)(puVar16 + -0x10) = *(undefined4 *)((int)local_48 + 0x10);
    puVar17 = puVar16 + -0x14;
    *(undefined4 *)(puVar16 + -0x14) = 0x464925;
    LVar4 = SendMessageA(*(HWND *)(puVar16 + -0x10),*(UINT *)(puVar16 + -0xc),
                         *(WPARAM *)(puVar16 + -8),*(LPARAM *)(puVar16 + -4));
    local_28 = local_28 + LVar4;
    *(HPEN *)(puVar17 + -4) = local_10;
    *(undefined4 *)(puVar17 + -8) = param_1;
    puVar18 = puVar17 + -0xc;
    *(undefined4 *)(puVar17 + -0xc) = 0x46493b;
    SelectObject(*(HDC *)(puVar17 + -8),*(HGDIOBJ *)(puVar17 + -4));
    *(undefined4 *)(puVar18 + -4) = 0;
    *(int *)(puVar18 + -8) = local_1c;
    *(int *)(puVar18 + -0xc) = local_28 + -1;
    *(undefined4 *)(puVar18 + -0x10) = param_1;
    puVar19 = puVar18 + -0x14;
    *(undefined4 *)(puVar18 + -0x14) = 0x464952;
    MoveToEx(*(HDC *)(puVar18 + -0x10),*(int *)(puVar18 + -0xc),*(int *)(puVar18 + -8),
             *(LPPOINT *)(puVar18 + -4));
    *(int *)(puVar19 + -4) = local_14;
    *(int *)(puVar19 + -8) = local_28 + -1;
    *(undefined4 *)(puVar19 + -0xc) = param_1;
    puVar13 = puVar19 + -0x10;
    *(undefined4 *)(puVar19 + -0x10) = 0x464967;
    LineTo(*(HDC *)(puVar19 + -0xc),*(int *)(puVar19 + -8),*(int *)(puVar19 + -4));
  }
  *(HGDIOBJ *)(puVar13 + -4) = local_3c;
  *(undefined4 *)(puVar13 + -8) = param_1;
  puVar20 = puVar13 + -0xc;
  *(undefined4 *)(puVar13 + -0xc) = 0x46497a;
  SelectObject(*(HDC *)(puVar13 + -8),*(HGDIOBJ *)(puVar13 + -4));
  *(HPEN *)(puVar20 + -4) = local_8;
  puVar21 = puVar20 + -8;
  *(undefined4 *)(puVar20 + -8) = 0x464984;
  DeleteObject(*(HGDIOBJ *)(puVar20 + -4));
  *(HPEN *)(puVar21 + -4) = local_10;
  *(undefined4 *)(puVar21 + -8) = 0x46498e;
  DeleteObject(*(HGDIOBJ *)(puVar21 + -4));
  return;
}


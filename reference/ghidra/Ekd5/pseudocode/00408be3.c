/* Ghidra pseudocode, not original source. Address: 00408be3 */

undefined1 * __thiscall FUN_00408be3(void *this,ushort param_1,undefined1 *param_2,int param_3)

{
  undefined1 *puVar1;
  byte bVar2;
  uint local_14;
  undefined1 *local_c;
  undefined1 *local_8;
  
  puVar1 = param_2;
  *(ushort *)this = param_1 | 0x1000;
  local_8 = param_2;
  local_c = (undefined1 *)((int)this + 8);
  for (local_14 = 0; local_14 < 0xc; local_14 = local_14 + 1) {
    *local_c = *local_8;
    local_c = local_c + 1;
    local_8 = local_8 + 1;
  }
  *local_c = 0;
  if (param_3 == 0) {
    *(uint *)((int)this + 4) = (uint)(byte)param_2[0xd] + (uint)(byte)param_2[0xe] * 0x100;
    *(undefined1 *)((int)this + 2) = param_2[0xf];
  }
  param_2 = param_2 + 0x10;
  *(undefined1 *)((int)this + 0x26) = *param_2;
  *(undefined1 *)((int)this + 0x2a) = puVar1[0x11];
  *(undefined1 *)((int)this + 0x15) = puVar1[0x12];
  *(undefined1 *)((int)this + 0x16) = puVar1[0x13];
  *(undefined1 *)((int)this + 0x17) = puVar1[0x14];
  *(undefined1 *)((int)this + 0x18) = puVar1[0x15];
  *(undefined1 *)((int)this + 0x19) = puVar1[0x16];
  *(undefined1 *)((int)this + 0x21) = *(undefined1 *)((int)this + 0x15);
  *(undefined1 *)((int)this + 0x22) = *(undefined1 *)((int)this + 0x16);
  *(undefined1 *)((int)this + 0x23) = *(undefined1 *)((int)this + 0x17);
  *(undefined1 *)((int)this + 0x24) = *(undefined1 *)((int)this + 0x18);
  *(undefined1 *)((int)this + 0x25) = *(undefined1 *)((int)this + 0x19);
  *(uint *)((int)this + 0x1c) = (uint)(byte)puVar1[0x17] + (uint)(byte)puVar1[0x18] * 0x100;
  *(undefined1 *)((int)this + 0x20) = puVar1[0x19];
  *(undefined1 *)((int)this + 0x27) = 0;
  *(undefined1 *)((int)this + 0x28) = 0;
  *(undefined1 *)((int)this + 0x29) = 0;
  *(undefined1 *)((int)this + 0x2b) = puVar1[0x1a];
  *(undefined1 *)((int)this + 0x2c) = puVar1[0x1b];
  *(undefined1 *)((int)this + 0x2d) = puVar1[0x1c];
  param_2 = puVar1 + 0x1d;
  for (bVar2 = 0; bVar2 < 2; bVar2 = bVar2 + 1) {
    *(undefined1 *)((int)this + (uint)bVar2 * 3 + 0x2e) = *param_2;
    param_2 = param_2 + 1;
    *(byte *)((int)this + (uint)bVar2 * 3 + 0x2f) =
         (-(*(char *)((int)this + (uint)bVar2 * 3 + 0x2e) != -1) & 2U) - 1;
    *(byte *)((int)this + (uint)bVar2 * 3 + 0x30) =
         (-(*(char *)((int)this + (uint)bVar2 * 3 + 0x2e) != -1) & 1U) - 1;
  }
  *(undefined1 *)((int)this + 0x34) = *param_2;
  *(undefined1 *)((int)this + 0x35) = 0xff;
  *(undefined1 *)((int)this + 0x36) = 0xff;
  if (500 < *(uint *)((int)this + 0x1c)) {
    *(undefined4 *)((int)this + 0x1c) = 500;
  }
  if (0xfa < *(byte *)((int)this + 0x20)) {
    *(undefined1 *)((int)this + 0x20) = 0xfa;
  }
  if (*(char *)((int)this + 0x2c) == '\0') {
    *(undefined1 *)((int)this + 0x2c) = 1;
  }
  return param_2 + 1;
}


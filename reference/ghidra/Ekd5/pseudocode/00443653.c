/* Ghidra pseudocode, not original source. Address: 00443653 */

void __fastcall FUN_00443653(int param_1)

{
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_14 = *(int *)(param_1 + 0x68) + -0x78 +
             ((uint)(*(int *)(param_1 + 0x6c) - *(int *)(param_1 + 0x68)) >> 1);
  local_c = local_14 + 0xf0;
  local_10 = *(int *)(param_1 + 0x70) + -0x30 +
             ((uint)(*(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x70)) >> 1);
  local_8 = local_10 + 0x60;
  FUN_0041e5db();
  FUN_0041ecf8(local_14,local_10,local_c,local_8,0x60,3,0x1f,&DAT_0048e0f4,0);
  FUN_0041ecf8(local_14,local_10,local_c,local_8,0x60,2,0x18,&DAT_0048e0f4,0);
  FUN_0041ecf8(local_14,local_10,local_c,local_8,0x60,1,0x15,&DAT_0048e0f4,0);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_14,0x30,0x60,&DAT_0048e0f4,0,1,0);
  FUN_0041e5f6();
  return;
}


/* Ghidra pseudocode, not original source. Address: 004359f5 */

undefined1 * __cdecl FUN_004359f5(undefined1 *param_1,uint param_2)

{
  if ((DAT_004b2c48 & 1) == 0) {
    DAT_004b2c48 = DAT_004b2c48 | 1;
    FUN_0045f710(&DAT_004b2c3c);
    FUN_00481100(0x435aa8);
  }
  FUN_004065a0(&DAT_004b2c3c,param_1);
  DAT_004b2c3c = DAT_004b2c3c + (&DAT_0048df68)[(param_2 & 0xff) * 8];
  DAT_004b2c3d = DAT_004b2c3d + (&DAT_0048df6c)[(param_2 & 0xff) * 8];
  if ((DAT_004b422c <= DAT_004b2c3c) || (DAT_004b422d <= DAT_004b2c3d)) {
    DAT_004b2c3c = 0xff;
  }
  return &DAT_004b2c3c;
}


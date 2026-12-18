/* Ghidra pseudocode, not original source. Address: 00460103 */

ATOM __cdecl FUN_00460103(HINSTANCE param_1)

{
  ATOM AVar1;
  WNDCLASSA local_2c;
  
  local_2c.style = 0xb;
  local_2c.lpfnWndProc = FUN_00460769;
  local_2c.cbClsExtra = 0;
  local_2c.cbWndExtra = 0;
  local_2c.hInstance = param_1;
  local_2c.hIcon = (HICON)0x0;
  local_2c.hCursor = (HCURSOR)0x0;
  local_2c.hbrBackground = (HBRUSH)0x6;
  local_2c.lpszMenuName = (LPCSTR)0x0;
  local_2c.lpszClassName = PTR_s_TokugiEff_0048e4fc;
  AVar1 = RegisterClassA(&local_2c);
  return AVar1;
}


/* Ghidra pseudocode, not original source. Address: 10002a90 */


uint __cdecl FUN_10002a90(LPCVOID param_1,LPCVOID param_2)

{
  LPCVOID pvVar1;
  _MEMORY_BASIC_INFORMATION local_20;
  
  local_20.BaseAddress = (PVOID)0x0;
  local_20.AllocationBase = (PVOID)0x0;
  local_20.AllocationProtect = 0;
  local_20.RegionSize = 0;
  local_20.State = 0;
  local_20.Protect = 0;
  local_20.Type = 0;
  pvVar1 = (LPCVOID)VirtualQuery(param_1,&local_20,0x1c);
  if ((((pvVar1 == (LPCVOID)0x1c) && (local_20.State == 0x1000)) &&
      ((local_20.Protect & 0x101) == 0)) &&
     ((pvVar1 = (LPCVOID)(local_20.RegionSize + (int)local_20.BaseAddress), param_1 <= pvVar1 &&
      (pvVar1 = (LPCVOID)((int)pvVar1 - (int)param_1), param_2 <= pvVar1)))) {
    return CONCAT31((int3)((uint)pvVar1 >> 8),1);
  }
  return (uint)pvVar1 & 0xffffff00;
}


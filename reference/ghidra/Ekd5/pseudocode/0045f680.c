/* Ghidra pseudocode, not original source. Address: 0045f680 */

CCommandManager * __thiscall FUN_0045f680(void *this,uint param_1)

{
  CCommandManager::ClearAllCmdImages(this);
  if ((param_1 & 1) != 0) {
    FUN_00481020(this);
  }
  return this;
}


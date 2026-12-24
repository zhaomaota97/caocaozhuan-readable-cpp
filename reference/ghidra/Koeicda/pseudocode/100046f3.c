/* Ghidra pseudocode, not original source. Address: 100046f3 */


int * FUN_100046f3(void)

{
  _ptiddata p_Var1;
  
  p_Var1 = __getptd();
  return &p_Var1->_terrno;
}


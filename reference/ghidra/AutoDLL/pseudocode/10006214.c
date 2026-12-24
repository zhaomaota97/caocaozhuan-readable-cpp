/* Ghidra pseudocode, not original source. Address: 10006214 */


/* Library Function - Multiple Matches With Different Base Names
    __iswdigit_l
    _iswdigit
   
   Library: Visual Studio 2019 Release */

int __cdecl FID_conflict___iswdigit_l(wint_t _C)

{
  int iVar1;
  
  iVar1 = _iswctype(_C,4);
  return iVar1;
}


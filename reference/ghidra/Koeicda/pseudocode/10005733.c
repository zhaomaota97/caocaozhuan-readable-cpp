/* Ghidra pseudocode, not original source. Address: 10005733 */


/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* Library Function - Single Match
    ___security_error_handler
   
   Library: Visual Studio 2003 Release */

void ___security_error_handler(int param_1)

{
  DWORD DVar1;
  size_t sVar2;
  uint *_Str;
  char *pcVar3;
  uint *local_12c;
  uint local_128 [65];
  undefined1 local_24;
  undefined4 local_20;
  undefined1 *local_1c;
  undefined4 uStack_c;
  undefined *local_8;
  
  local_8 = &DAT_100070e0;
  uStack_c = 0x10005742;
  local_20 = DAT_10008550;
  if (DAT_10008cd4 == (code *)0x0) {
    if (param_1 == 1) {
      pcVar3 = "Buffer overrun detected!";
      local_12c = (uint *)0x10006f48;
    }
    else {
      pcVar3 = "Unknown security failure detected!";
      local_12c = (uint *)0x10007008;
    }
    local_24 = 0;
    DVar1 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_128,0x104);
    if (DVar1 == 0) {
      FUN_10003cb0(local_128,(uint *)"<program name unknown>");
    }
    _Str = local_128;
    sVar2 = _strlen((char *)_Str);
    if (0x3c < sVar2 + 0xb) {
      sVar2 = _strlen((char *)_Str);
      _Str = (uint *)(&stack0xfffffea7 + sVar2);
      _strncpy((char *)_Str,"...",3);
    }
    _strlen((char *)_Str);
    local_1c = &stack0xfffffec8;
    FUN_10003cb0((uint *)&stack0xfffffec8,(uint *)pcVar3);
    FUN_10003cc0((uint *)&stack0xfffffec8,(uint *)&DAT_100065f0);
    FUN_10003cc0((uint *)&stack0xfffffec8,(uint *)"Program: ");
    FUN_10003cc0((uint *)&stack0xfffffec8,_Str);
    FUN_10003cc0((uint *)&stack0xfffffec8,(uint *)&DAT_100065f0);
    FUN_10003cc0((uint *)&stack0xfffffec8,local_12c);
    ___crtMessageBoxA(&stack0xfffffec8,"Microsoft Visual C++ Runtime Library",0x12010);
  }
  else {
    local_8 = (undefined *)0x0;
    (*DAT_10008cd4)();
    local_8 = (undefined *)0xffffffff;
  }
                    /* WARNING: Subroutine does not return */
  __exit(3);
}


/* Ghidra pseudocode, not original source. Address: 1000990e */


/* WARNING: Function: __EH_prolog3 replaced with injection: EH_prolog3 */
/* WARNING: Function: __EH_epilog3 replaced with injection: EH_epilog3 */

void FUN_1000990e(void)

{
  uninitialize_environment_internal<>(&DAT_1001f400);
  uninitialize_environment_internal<>((undefined4 *)&DAT_1001f404);
  free_environment<>(DAT_1001f40c);
  free_environment<>(DAT_1001f408);
  return;
}


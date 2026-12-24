/* Ghidra pseudocode, not original source. Address: 10013980 */


/* Library Function - Single Match
    ___dcrt_lowio_ensure_console_output_initialized
   
   Libraries: Visual Studio 2019 Debug, Visual Studio 2019 Release */

bool ___dcrt_lowio_ensure_console_output_initialized(void)

{
  if (DAT_1001e8e0 == -2) {
    __dcrt_lowio_initialize_console_output();
  }
  return DAT_1001e8e0 != -1;
}


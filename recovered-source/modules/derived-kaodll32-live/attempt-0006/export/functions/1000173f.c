/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000173f FUN_1000173f
 * Signature and identifiers may be inferred. Body: 1000173f-100017bd
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000173f(uint *param_1)

{
  char *pcVar1;
  char *local_c;
  
  local_c = FUN_1000ac90(param_1);
  do {
    pcVar1 = local_c;
    local_c = pcVar1 + -1;
    if ((int)local_c < 0) {
      return 1;
    }
  } while (local_c[(int)param_1] != '\\');
  if (local_c == (char *)0x2) {
    pcVar1[(int)param_1] = '\0';
  }
  else {
    local_c[(int)param_1] = '\0';
  }
  return 0;
}


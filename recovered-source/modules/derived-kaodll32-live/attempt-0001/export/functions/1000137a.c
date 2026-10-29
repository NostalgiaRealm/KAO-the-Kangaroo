/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000137a FUN_1000137a
 * Signature and identifiers may be inferred. Body: 1000137a-10001406
 * Decompiler message: 
 */

int FUN_1000137a(void)

{
  uint local_c;
  
  local_c = 0;
  while (((FUN_10002559[local_c] != (code)0x90 || (*(char *)(local_c + 0x1000255a) != -0x34)) ||
         (*(char *)(local_c + 0x1000255b) != -0x70))) {
    local_c = (uint)(ushort)((short)local_c + 1);
  }
  return local_c + 0x1000255c;
}


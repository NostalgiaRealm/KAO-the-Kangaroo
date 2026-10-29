/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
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


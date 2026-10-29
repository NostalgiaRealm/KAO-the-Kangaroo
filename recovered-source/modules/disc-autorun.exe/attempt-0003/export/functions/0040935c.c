/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040935c FUN_0040935c
 * Signature and identifiers may be inferred. Body: 0040935c-0040936c
 * Decompiler message: 
 */

WORD FUN_0040935c(void)

{
  _SYSTEMTIME local_10;
  
  GetLocalTime(&local_10);
  return local_10.wYear;
}


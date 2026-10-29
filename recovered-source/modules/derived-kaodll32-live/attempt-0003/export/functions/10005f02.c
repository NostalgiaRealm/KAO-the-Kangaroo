/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005f02 FUN_10005f02
 * Signature and identifiers may be inferred. Body: 10005f02-10005fba;1000622c-10006230
 * Decompiler message: 
 */

uint * FUN_10005f02(void)

{
  uint *puVar1;
  uint local_84 [26];
  uint local_1c [5];
  HFILE local_8;
  
  DAT_1001592c = 0;
  if (DAT_1001687c == 0) {
    GetSystemDirectoryA((LPSTR)local_84,99);
    FUN_1000a841(local_1c);
    FUN_1000b088(local_84,(uint *)&DAT_10015fb8);
    FUN_1000b088(local_84,local_1c);
    FUN_1000b088(local_84,(uint *)&DAT_10015fbc);
    local_8 = _lopen((LPCSTR)local_84,0);
    if (local_8 != -1) {
      _lclose(local_8);
      return local_84;
    }
    puVar1 = (uint *)0x1;
  }
  else {
    puVar1 = (uint *)0x2;
  }
  return puVar1;
}


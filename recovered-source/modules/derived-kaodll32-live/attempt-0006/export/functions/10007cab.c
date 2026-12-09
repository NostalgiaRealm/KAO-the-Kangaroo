/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007cab FUN_10007cab
 * Signature and identifiers may be inferred. Body: 10007cab-10007d68
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10007cab(undefined4 param_1)

{
  uint uVar1;
  uint local_40 [13];
  int local_c;
  uint local_8;
  
  _sprintf((char *)local_40,s__Gosec__i__10016224,param_1);
  FUN_10003483(local_40);
  FUN_100072e5();
  FUN_100073c2();
  local_8 = 1;
  local_c = 0;
  while( true ) {
    if (local_8 == 0) {
      return 0;
    }
    if (local_c == 3) break;
    DAT_100158d0 = 0;
    uVar1 = FUN_100072e5();
    local_8 = uVar1 & 0xffff | (uint)DAT_100158d0;
    uVar1 = FUN_100073c2();
    local_8 = local_8 | uVar1 & 0xffff | (uint)DAT_100158d0;
    local_c = local_c + 1;
  }
  return 1;
}


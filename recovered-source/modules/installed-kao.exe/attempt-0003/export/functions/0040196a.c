/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040196a thunk_FUN_0043f6b0
 * Signature and identifiers may be inferred. Body: 0040196a-0040196e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_0043f6b0(undefined4 param_1,int param_2)

{
  thunk_FUN_0042ebd0(s_s_vStart__i__004d1fd0,param_2);
  if (DAT_005455b0 == 0) {
    thunk_FUN_0042ec60(s_EVENTSYS__vCountStart__i___alrea_004d1f9c,param_2);
  }
  if (param_2 != 0) {
    DAT_005495c8 = 0;
    _DAT_005431a8 = 0;
  }
  DAT_005455b0 = 0;
  DAT_005495c8 = DAT_00557d3c - DAT_005495c8;
  return 1;
}


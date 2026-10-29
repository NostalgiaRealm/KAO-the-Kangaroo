/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401221 thunk_FUN_0041aec0
 * Signature and identifiers may be inferred. Body: 00401221-00401225
 * Decompiler message: 
 */

void thunk_FUN_0041aec0(void)

{
  int iVar1;
  undefined1 auStack_20 [32];
  
  if (((DAT_005495d0 != 0) || (DAT_005455b0 == 0)) || (DAT_0054c064 != 0)) {
    (*DAT_005ccda8)(5,2);
    iVar1 = DAT_005495d0;
    if ((DAT_005495d0 == 0) && (iVar1 = DAT_005495c8, DAT_005455b0 == 0)) {
      iVar1 = DAT_00557d3c - DAT_005495c8;
    }
    FUN_004b364e(auStack_20,s__i__02i_004cf124,(0x1c20 - iVar1) / 0x7d,
                 (((0x1c20 - iVar1) % 0x7d) * 100) / 0x7d);
    (*DAT_005ccda8)(0x10,1);
    thunk_FUN_00457bf0(auStack_20,0x140,10,0x3f800000,0x3f800000,0,0xffffffff,1,1,0);
    (*DAT_005ccda8)(0x10,0);
  }
  return;
}


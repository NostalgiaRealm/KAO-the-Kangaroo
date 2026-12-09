/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040281f thunk_FUN_00451e10
 * Signature and identifiers may be inferred. Body: 0040281f-00402823
 * Decompiler message: 
 */

void thunk_FUN_00451e10(void)

{
  if ((((DAT_00632cb4 != 0) && ((DAT_00632cb4 & 0x18) == 0)) && (DAT_00557d40 == 0)) ||
     ((DAT_0063551c == 0 && (DAT_00557d40 != 0)))) {
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(0x10,1);
    thunk_FUN_00457bf0(s_PAUSE_004d4e58,0x140,200,0x3f800000,0x3f800000,0,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(0x10,0);
  }
  return;
}


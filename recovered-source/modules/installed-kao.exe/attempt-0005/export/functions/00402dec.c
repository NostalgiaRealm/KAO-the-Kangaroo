/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402dec reviewed_ilt_target_0046be90
 * Signature and identifiers may be inferred. Body: 00402dec-00402df0
 * Decompiler message: 
 */

void reviewed_ilt_target_0046be90(void)

{
  undefined1 auStack_40 [64];
  
  if ((((DAT_005581a8 == 0) && (DAT_005581a4 == 0)) && (DAT_00557d40 == 0)) &&
     (((DAT_00578de0 != 0 && (DAT_00578df0 == 0)) || (0 < DAT_00578de4)))) {
    (*DAT_005ccda8)(5,2);
    FUN_004b364e(auStack_40,s__4i__02i_004dc5ac,DAT_00578de4 / 0x7d,
                 ((DAT_00578de4 % 0x7d) * 100) / 0x7d);
    (*DAT_005ccda8)(0x10,1);
    thunk_FUN_00457bf0(auStack_40,0x140,10,0x3f800000,0x3f800000,0,0xffffffff,1,1,0);
    (*DAT_005ccda8)(0x10,0);
  }
  return;
}


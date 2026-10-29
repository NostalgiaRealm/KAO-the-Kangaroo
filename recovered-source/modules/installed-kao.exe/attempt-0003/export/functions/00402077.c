/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402077 thunk_FUN_00428710
 * Signature and identifiers may be inferred. Body: 00402077-0040207b
 * Decompiler message: 
 */

void thunk_FUN_00428710(void)

{
  uint uVar1;
  int iVar2;
  
  if (DAT_0055b1b4 != 0) {
    thunk_FUN_0042a2e0(&DAT_005247f8);
  }
  if (DAT_00524860 != 0) {
    uVar1 = 0;
    if (DAT_00524860 != 0) {
      iVar2 = 0;
      do {
        thunk_FUN_00450e70(iVar2 + 0x40 + DAT_0052483c);
        uVar1 = uVar1 + 1;
        iVar2 = iVar2 + 0x84;
      } while (uVar1 < DAT_00524860);
    }
    thunk_FUN_0049a740(DAT_0052483c,0x371,s_C__Tate_Tatuator_denis_asrc_cma__004cfa64);
    DAT_0052483c = 0;
    DAT_00524860 = 0;
  }
  return;
}


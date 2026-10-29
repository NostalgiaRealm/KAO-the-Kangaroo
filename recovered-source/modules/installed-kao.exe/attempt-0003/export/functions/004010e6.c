/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010e6 thunk_FUN_00493f10
 * Signature and identifiers may be inferred. Body: 004010e6-004010ea
 * Decompiler message: 
 */

void thunk_FUN_00493f10(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = 0;
  if (0 < DAT_005b4580) {
    piVar3 = &DAT_005b4554;
    do {
      iVar1 = *piVar3;
      thunk_FUN_0049a740(*(undefined4 *)(iVar1 + 0x2048),0x24,
                         s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
      if (*(int *)(iVar1 + 0x204c) == 1) {
        thunk_FUN_0049a740(*(undefined4 *)(iVar1 + 0x815c),0x26,
                           s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
        thunk_FUN_0049a740(*(undefined4 *)(iVar1 + 0x8160),0x27,
                           s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
      }
      thunk_FUN_0049a740(iVar1,0x29,s_C__Tate_Tatuator_denis_jsrc_proc_004de740);
      iVar2 = iVar2 + 1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < DAT_005b4580);
    DAT_005b457c = 0;
    DAT_005b4580 = 0;
    return;
  }
  DAT_005b457c = 0;
  DAT_005b4580 = 0;
  return;
}


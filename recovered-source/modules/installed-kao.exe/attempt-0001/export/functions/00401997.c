/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401997 thunk_FUN_004ae670
 * Signature and identifiers may be inferred. Body: 00401997-0040199b
 * Decompiler message: 
 */

void thunk_FUN_004ae670(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  
  iVar3 = 0;
  if (0 < DAT_006473c0) {
    if (DAT_006473d0 != 0) {
      thunk_FUN_00448530();
      uVar1 = thunk_FUN_004aeca0(0);
      thunk_FUN_00448550();
      thunk_FUN_00448590(uVar1);
    }
    if (0 < DAT_006473c0) {
      puVar2 = &DAT_00645268;
      do {
        iVar5 = 3;
        puVar4 = puVar2;
        do {
          thunk_FUN_0049a740(*puVar4,0x270,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
          puVar4 = puVar4 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
        iVar3 = iVar3 + 1;
        puVar2 = puVar2 + 0x44;
      } while (iVar3 < DAT_006473c0);
    }
  }
  if (DAT_006473c8 != 0) {
    thunk_FUN_0049a740(DAT_006473c8,0x275,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
    DAT_006473c8 = 0;
  }
  DAT_006473dc = 0;
  DAT_006473e0 = 0;
  DAT_006473e4 = 0;
  DAT_006473e8 = 0;
  DAT_006473ec = 0;
  DAT_006473f0 = 0;
  DAT_006473f4 = 0;
  DAT_006473f8 = 0;
  DAT_006473c0 = 0;
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040286a thunk_FUN_004af8c0
 * Signature and identifiers may be inferred. Body: 0040286a-0040286e
 * Decompiler message: 
 */

void thunk_FUN_004af8c0(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  bool bVar5;
  undefined4 *puStack_404;
  undefined1 auStack_400 [1024];
  
  if (DAT_005581c0 != DAT_006473c0) {
    thunk_FUN_0042ec60(s_numlevels__NumMapPictures_004e03d0);
  }
  uVar4 = 0;
  if (DAT_005581c0 != 0) {
    puStack_404 = &DAT_00557760;
    puVar3 = &DAT_0064535c;
    do {
      puVar3[-1] = 0;
      *puVar3 = 0;
      puVar1 = puVar3 + -0x34;
      iVar2 = 3;
      do {
        puVar1[3] = 0;
        *puVar1 = 0;
        puVar1[-3] = 0;
        puVar1[0x15] = 0;
        puVar1[0x12] = 0;
        puVar1[0xf] = 0;
        puVar1[0xc] = 0;
        puVar1[9] = 0;
        puVar1[6] = 0;
        puVar1 = puVar1 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      FUN_004b364e(auStack_400,s_world__s_bonus_def_004e03b8,*puStack_404);
      FUN_004af9d0(puVar3 + -0x43,auStack_400,0,0);
      uVar4 = uVar4 + 1;
      puStack_404 = puStack_404 + 1;
      bVar5 = uVar4 < DAT_005581c0;
      puVar3[-0x3a] = 0;
      puVar3[-0x39] = 0;
      puVar3[-0x38] = 0;
      puVar3 = puVar3 + 0x44;
    } while (bVar5);
  }
  return;
}


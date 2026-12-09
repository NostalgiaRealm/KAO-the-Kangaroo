/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e4c thunk_FUN_0044a450
 * Signature and identifiers may be inferred. Body: 00401e4c-00401e50
 * Decompiler message: 
 */

void thunk_FUN_0044a450(void)

{
  DWORD DVar1;
  undefined4 *puVar2;
  int iVar3;
  DWORD DVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  
  iVar7 = 6;
  do {
    DVar1 = timeGetTime();
    (*DAT_005ccd88)(0,0xff000000,0xff000000);
    puVar2 = (undefined4 *)(*DAT_005ccd48)();
    iVar3 = (*DAT_005ccd60)();
    uVar5 = iVar3 * DAT_00628c74;
    for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined1 *)puVar2 = 0;
      puVar2 = (undefined4 *)((int)puVar2 + 1);
    }
    (*DAT_005ccd4c)();
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccd90)();
    thunk_FUN_004938b0(0,0,0x280,0x1e0,0xff000000,0,0,0,0x3f800000,0x3f800000);
    (*DAT_005ccd94)();
    do {
      DVar4 = timeGetTime();
    } while (DVar4 - DVar1 < 0x28);
    (*DAT_005ccd50)();
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  return;
}


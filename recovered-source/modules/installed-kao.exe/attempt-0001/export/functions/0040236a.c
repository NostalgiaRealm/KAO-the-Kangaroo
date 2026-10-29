/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040236a thunk_FUN_00499720
 * Signature and identifiers may be inferred. Body: 0040236a-0040236e
 * Decompiler message: 
 */

void thunk_FUN_00499720(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  
  if (DAT_004dfa44 != 0) {
    uVar4 = 0;
    if (DAT_00635738 != 0) {
      iVar1 = 0;
      iVar7 = DAT_0063573c;
      do {
        if (*(int *)(iVar1 + 0x5c + iVar7) != 0) {
          puVar5 = *(undefined4 **)(iVar1 + 0x118 + iVar7);
          puVar6 = *(undefined4 **)(iVar1 + 0x11c + iVar7);
          for (uVar2 = *(uint *)(iVar1 + 0x44 + iVar7) & 0x3fffffff; uVar2 != 0; uVar2 = uVar2 - 1)
          {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          for (iVar3 = 0; iVar7 = DAT_0063573c, iVar3 != 0; iVar3 = iVar3 + -1) {
            *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
            puVar5 = (undefined4 *)((int)puVar5 + 1);
            puVar6 = (undefined4 *)((int)puVar6 + 1);
          }
        }
        uVar4 = uVar4 + 1;
        iVar1 = iVar1 + 0x200;
      } while (uVar4 < DAT_00635738);
    }
    uVar4 = 0;
    if (DAT_00635740 != 0) {
      iVar1 = 0;
      iVar7 = DAT_00635744;
      do {
        if (*(int *)(iVar1 + 0x5c + iVar7) != 0) {
          puVar5 = *(undefined4 **)(iVar1 + 0x118 + iVar7);
          puVar6 = *(undefined4 **)(iVar1 + 0x11c + iVar7);
          for (uVar2 = *(uint *)(iVar1 + 0x44 + iVar7) & 0x3fffffff; uVar2 != 0; uVar2 = uVar2 - 1)
          {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          for (iVar3 = 0; iVar7 = DAT_00635744, iVar3 != 0; iVar3 = iVar3 + -1) {
            *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
            puVar5 = (undefined4 *)((int)puVar5 + 1);
            puVar6 = (undefined4 *)((int)puVar6 + 1);
          }
        }
        uVar4 = uVar4 + 1;
        iVar1 = iVar1 + 0x200;
      } while (uVar4 < DAT_00635740);
    }
    uVar4 = 0;
    if (DAT_00635748 != 0) {
      iVar1 = 0;
      iVar7 = DAT_0063574c;
      do {
        if (*(int *)(iVar1 + 0x5c + iVar7) != 0) {
          puVar5 = *(undefined4 **)(iVar1 + 0x118 + iVar7);
          puVar6 = *(undefined4 **)(iVar1 + 0x11c + iVar7);
          for (uVar2 = *(uint *)(iVar1 + 0x44 + iVar7) & 0x3fffffff; uVar2 != 0; uVar2 = uVar2 - 1)
          {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          for (iVar3 = 0; iVar7 = DAT_0063574c, iVar3 != 0; iVar3 = iVar3 + -1) {
            *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
            puVar5 = (undefined4 *)((int)puVar5 + 1);
            puVar6 = (undefined4 *)((int)puVar6 + 1);
          }
        }
        uVar4 = uVar4 + 1;
        iVar1 = iVar1 + 0x200;
      } while (uVar4 < DAT_00635748);
    }
    uVar4 = 0;
    if (DAT_00635750 != 0) {
      iVar1 = 0;
      iVar7 = DAT_00635754;
      do {
        if (*(int *)(iVar1 + 0x5c + iVar7) != 0) {
          puVar5 = *(undefined4 **)(iVar1 + 0x118 + iVar7);
          puVar6 = *(undefined4 **)(iVar1 + 0x11c + iVar7);
          for (uVar2 = *(uint *)(iVar1 + 0x44 + iVar7) & 0x3fffffff; uVar2 != 0; uVar2 = uVar2 - 1)
          {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          for (iVar3 = 0; iVar7 = DAT_00635754, iVar3 != 0; iVar3 = iVar3 + -1) {
            *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
            puVar5 = (undefined4 *)((int)puVar5 + 1);
            puVar6 = (undefined4 *)((int)puVar6 + 1);
          }
        }
        uVar4 = uVar4 + 1;
        iVar1 = iVar1 + 0x200;
      } while (uVar4 < DAT_00635750);
    }
    uVar4 = 0;
    if (DAT_00635760 != 0) {
      iVar7 = 0;
      do {
        iVar1 = iVar7 + DAT_00635764;
        iVar3 = thunk_FUN_004a5800(iVar1 + 4,*(undefined4 *)(iVar7 + 0x28 + DAT_00635764));
        if (iVar3 != 0) {
          FUN_00499a60(iVar1,0);
        }
        uVar4 = uVar4 + 1;
        iVar7 = iVar7 + 0xa0;
      } while (uVar4 < DAT_00635760);
    }
    uVar4 = 0;
    if (DAT_00635768 != 0) {
      iVar7 = 0;
      do {
        iVar1 = iVar7 + DAT_0063576c;
        if ((*(int *)(iVar7 + 0x34 + DAT_0063576c) != 0) &&
           (iVar3 = thunk_FUN_004a5800(iVar1 + 4,*(undefined4 *)(iVar1 + 0x28)), iVar3 != 0)) {
          FUN_00499a60(iVar1,1);
        }
        uVar4 = uVar4 + 1;
        iVar7 = iVar7 + 0xa0;
      } while (uVar4 < DAT_00635768);
    }
    uVar4 = 0;
    if (DAT_00635770 != 0) {
      iVar7 = 0;
      do {
        iVar1 = iVar7 + DAT_00635774;
        iVar3 = thunk_FUN_004a5800(iVar1 + 4,*(undefined4 *)(iVar7 + 0x28 + DAT_00635774));
        if (iVar3 != 0) {
          thunk_FUN_00499640(iVar1);
          FUN_00499a60(iVar1,1);
        }
        uVar4 = uVar4 + 1;
        iVar7 = iVar7 + 0xa0;
      } while (uVar4 < DAT_00635770);
    }
    uVar4 = 0;
    if (DAT_006357ac != 0) {
      puVar5 = &DAT_0063d4d8;
      do {
        if ((puVar5[3] != 0) && (iVar7 = thunk_FUN_004a5800(puVar5 + -9,*puVar5), iVar7 != 0)) {
          FUN_00499a60(puVar5 + -10,1);
        }
        uVar4 = uVar4 + 1;
        puVar5 = puVar5 + 0x28;
      } while (uVar4 < DAT_006357ac);
    }
  }
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040197e reviewed_ilt_target_004190a0
 * Signature and identifiers may be inferred. Body: 0040197e-00401982
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_004190a0(void)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  
  puVar1 = (undefined4 *)(*DAT_005ccd48)();
  puVar6 = DAT_00522d70;
  iVar2 = (*DAT_005ccd60)();
  uVar5 = 0;
  if (DAT_00628c74 != 0) {
    do {
      uVar4 = _DAT_00632c8c;
      puVar7 = puVar6;
      puVar8 = puVar1;
      for (uVar3 = _DAT_00632c8c >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar8 = *puVar7;
        puVar7 = puVar7 + 1;
        puVar8 = puVar8 + 1;
      }
      for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined1 *)puVar8 = *(undefined1 *)puVar7;
        puVar7 = (undefined4 *)((int)puVar7 + 1);
        puVar8 = (undefined4 *)((int)puVar8 + 1);
      }
      puVar6 = (undefined4 *)((int)puVar6 + _DAT_00632c8c);
      puVar1 = (undefined4 *)((int)puVar1 + iVar2);
      uVar5 = uVar5 + 1;
    } while (uVar5 < DAT_00628c74);
  }
  (*DAT_005ccd4c)();
  return;
}


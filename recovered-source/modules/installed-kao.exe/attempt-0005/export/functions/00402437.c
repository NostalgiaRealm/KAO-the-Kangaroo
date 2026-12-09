/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402437 thunk_FUN_0045c630
 * Signature and identifiers may be inferred. Body: 00402437-0040243b
 * Decompiler message: 
 */

bool thunk_FUN_0045c630(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  uVar1 = DAT_00563d24 + 1;
  DAT_00563d24 = uVar1 % DAT_0055b2d0;
  DAT_00563d20 = &DAT_0055b2d8 + DAT_00563d24 * 0x229;
  uVar3 = __ftol();
  uVar3 = (*DAT_005ccd64)(uVar3);
  uVar3 = (*DAT_005ccd5c)(uVar3);
  uVar3 = (*DAT_005ccd58)(uVar3);
  thunk_FUN_00495230(uVar3);
  puVar2 = DAT_00563d20;
  DAT_005a95a8 = DAT_00563d20[0x202];
  puVar6 = (undefined4 *)DAT_00563d20[0x201];
  puVar7 = &DAT_0057fe00;
  for (uVar4 = (uint)(DAT_00563d20[0x202] * 0x8c) >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  for (iVar5 = 0; iVar5 != 0; iVar5 = iVar5 + -1) {
    *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
    puVar6 = (undefined4 *)((int)puVar6 + 1);
    puVar7 = (undefined4 *)((int)puVar7 + 1);
  }
  puVar6 = puVar2 + 0x203;
  puVar7 = &DAT_00635728;
  for (iVar5 = 0x21; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  thunk_FUN_00429eb0(puVar2 + 0x224);
  return DAT_0055b2d0 <= uVar1;
}


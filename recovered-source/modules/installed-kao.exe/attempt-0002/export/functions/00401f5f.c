/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f5f reviewed_ilt_target_0045c550
 * Signature and identifiers may be inferred. Body: 00401f5f-00401f63
 * Decompiler message: 
 */

void reviewed_ilt_target_0045c550(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  DAT_00563d24 = param_1;
  DAT_00563d20 = &DAT_0055b2d8 + param_1 * 0x229;
  uVar2 = __ftol();
  uVar2 = (*DAT_005ccd64)(uVar2);
  uVar2 = (*DAT_005ccd5c)(uVar2);
  uVar2 = (*DAT_005ccd58)(uVar2);
  thunk_FUN_00495230(uVar2);
  puVar1 = DAT_00563d20;
  DAT_005a95a8 = DAT_00563d20[0x202];
  puVar5 = (undefined4 *)DAT_00563d20[0x201];
  puVar6 = &DAT_0057fe00;
  for (uVar3 = (uint)(DAT_00563d20[0x202] * 0x8c) >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *puVar6 = *puVar5;
    puVar5 = puVar5 + 1;
    puVar6 = puVar6 + 1;
  }
  for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
    puVar6 = (undefined4 *)((int)puVar6 + 1);
  }
  puVar5 = puVar1 + 0x203;
  puVar6 = &DAT_00635728;
  for (iVar4 = 0x21; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar5 = puVar5 + 1;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_00429eb0(puVar1 + 0x224);
  return;
}


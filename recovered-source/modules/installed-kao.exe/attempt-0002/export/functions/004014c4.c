/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014c4 thunk_FUN_0041b220
 * Signature and identifiers may be inferred. Body: 004014c4-004014c8
 * Decompiler message: 
 */

void thunk_FUN_0041b220(void)

{
  undefined4 *puVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uVar3 = 0;
  if (DAT_0063578c != 0) {
    iVar4 = 0;
    do {
      puVar1 = (undefined4 *)(iVar4 + DAT_00635790);
      uStack_c = *puVar1;
      uStack_8 = puVar1[1];
      uStack_4 = puVar1[2];
      uVar2 = thunk_FUN_00444650(&uStack_c);
      *(undefined1 *)(puVar1 + 10) = uVar2;
      puVar1[9] = uStack_8;
      puVar1[8] = 0;
      *(undefined1 *)((int)puVar1 + 0x2b) = 0;
      *(undefined1 *)(puVar1 + 0xb) = 0xff;
      uVar3 = uVar3 + 1;
      iVar4 = iVar4 + 0x30;
    } while (uVar3 < DAT_0063578c);
  }
  return;
}


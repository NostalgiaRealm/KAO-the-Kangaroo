/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020f4 thunk_FUN_0041e800
 * Signature and identifiers may be inferred. Body: 004020f4-004020f8
 * Decompiler message: 
 */

void thunk_FUN_0041e800(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 auStack_e4 [24];
  undefined4 uStack_84;
  int iStack_80;
  undefined4 *puStack_7c;
  undefined4 auStack_68 [26];
  
  if (DAT_004cf1b0 != -1) {
    puStack_7c = auStack_68;
    iStack_80 = DAT_004cf1b0;
    uStack_84 = 0x41e822;
    iVar1 = thunk_FUN_00477220();
    if (iVar1 == 0) {
      DAT_004cf1b0 = -1;
    }
    else {
      puStack_7c = (undefined4 *)0x0;
      iStack_80 = param_1;
      uStack_84 = 0x41e830;
      thunk_FUN_00408660();
      puStack_7c = (undefined4 *)0x0;
      auStack_68[0] = *(undefined4 *)(param_1 + 0x178);
      auStack_68[1] = *(undefined4 *)(param_1 + 0x17c);
      auStack_68[2] = *(undefined4 *)(param_1 + 0x180);
      puVar2 = auStack_68;
      puVar3 = auStack_e4;
      for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar3 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar3 = puVar3 + 1;
      }
      thunk_FUN_00477190(DAT_004cf1b0);
    }
  }
  if ((*(char *)(param_1 + 0x60) == '\x02') || (*(char *)(param_1 + 0x60) == '\x04')) {
    *(int *)(param_1 + 0x254) = *(int *)(param_1 + 0x254) + 1;
  }
  else {
    *(undefined4 *)(param_1 + 0x254) = 0;
  }
  if (*(int *)(param_1 + 0x114) < *(int *)(param_1 + 0x254)) {
    *(undefined1 *)(param_1 + 0x60) = 1;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
    *(undefined4 *)(param_1 + 0x228) = 0;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x58) = 200;
  }
  if (*(int *)(param_1 + 0x30) != *(int *)(param_1 + 0x94)) {
    DAT_005238ac = 0;
  }
  if (*(int *)(param_1 + 0x114) < *(int *)(param_1 + 0x254)) {
    *(undefined1 *)(param_1 + 0x60) = 0x42;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x98);
    *(undefined4 *)(param_1 + 0x228) = 5;
    *(undefined4 *)(param_1 + 0x34) = 0;
  }
  return;
}


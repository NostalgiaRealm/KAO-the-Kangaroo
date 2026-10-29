/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c70 thunk_FUN_00465c30
 * Signature and identifiers may be inferred. Body: 00402c70-00402c74
 * Decompiler message: 
 */

void thunk_FUN_00465c30(char param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 auStack_dc [26];
  undefined4 uStack_74;
  undefined4 auStack_68 [18];
  int iStack_20;
  
  auStack_68[2] = DAT_00565920;
  auStack_68[0] = DAT_00565918;
  uStack_74 = 0;
  auStack_68[1] = DAT_0056591c;
  iStack_20 = (param_1 != '\0') + 1;
  puVar2 = auStack_68;
  puVar3 = auStack_dc;
  for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  thunk_FUN_00477190(DAT_00565960);
  return;
}


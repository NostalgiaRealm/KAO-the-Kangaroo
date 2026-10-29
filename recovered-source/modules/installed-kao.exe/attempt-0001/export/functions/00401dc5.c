/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401dc5 thunk_FUN_0040ef50
 * Signature and identifiers may be inferred. Body: 00401dc5-00401dc9
 * Decompiler message: 
 */

void thunk_FUN_0040ef50(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = 0;
  if (0 < DAT_00513c30) {
    puVar2 = &DAT_00513e8c;
    do {
      thunk_FUN_00418140(puVar2 + -0x93,0x2e0);
      if ((*param_1 == 1) && (puVar2[-0xf] == 4)) {
        *puVar2 = 0xffffffff;
        puVar2[1] = 0xffffffff;
      }
      iVar1 = iVar1 + 1;
      puVar2 = puVar2 + 0xb8;
    } while (iVar1 < DAT_00513c30);
  }
  thunk_FUN_00418140(&DAT_0051f444,4);
  return;
}


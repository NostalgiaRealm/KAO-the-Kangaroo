/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040253b thunk_FUN_00419840
 * Signature and identifiers may be inferred. Body: 0040253b-0040253f
 * Decompiler message: 
 */

void thunk_FUN_00419840(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  iVar1 = DAT_00635790;
  if (DAT_0063578c != 0) {
    do {
      FUN_00419890(iVar1);
      iVar1 = iVar1 + 0x30;
      uVar2 = uVar2 + 1;
    } while (uVar2 < DAT_0063578c);
  }
  FUN_00419890(&DAT_00523618);
  return;
}


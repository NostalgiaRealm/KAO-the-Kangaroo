/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be037 FUN_004be037
 * Signature and identifiers may be inferred. Body: 004be037-004be09e
 * Decompiler message: 
 */

int FUN_004be037(undefined1 *param_1,ushort param_2)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = param_1;
  if (param_1 == (undefined1 *)0x0) {
    return 0;
  }
  if (DAT_00647c9c == 0) {
    if (param_2 < 0x100) {
      *param_1 = (char)param_2;
      return 1;
    }
  }
  else {
    param_1 = (undefined1 *)0x0;
    iVar2 = CallDLL(DAT_00647cac,0x220,&param_2,1,puVar1,DAT_004e0afc,0,&param_1);
    if ((iVar2 != 0) && (param_1 == (undefined1 *)0x0)) {
      return iVar2;
    }
  }
  DAT_00647bbc = 0x2a;
  return -1;
}


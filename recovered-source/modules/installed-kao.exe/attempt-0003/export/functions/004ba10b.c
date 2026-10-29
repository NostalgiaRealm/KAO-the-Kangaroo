/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba10b FUN_004ba10b
 * Signature and identifiers may be inferred. Body: 004ba10b-004ba137
 * Decompiler message: 
 */

void FUN_004ba10b(undefined4 *param_1)

{
  int iVar1;
  short *psVar2;
  
  *param_1 = 0;
  psVar2 = (short *)CallDLL(0);
  if ((*psVar2 == 0x5a4d) && (iVar1 = *(int *)(psVar2 + 0x1e), iVar1 != 0)) {
    *(undefined1 *)param_1 = *(undefined1 *)((int)psVar2 + iVar1 + 0x1a);
    *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)psVar2 + iVar1 + 0x1b);
  }
  return;
}


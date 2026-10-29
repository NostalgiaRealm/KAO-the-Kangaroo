/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401960 thunk_FUN_0041b0f0
 * Signature and identifiers may be inferred. Body: 00401960-00401964
 * Decompiler message: 
 */

void thunk_FUN_0041b0f0(int *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  if (DAT_0063578c != 0) {
    iVar3 = 0;
    do {
      iVar1 = DAT_00635790 + iVar3;
      thunk_FUN_00418140(iVar1 + 0x29,1);
      thunk_FUN_00418140(iVar1 + 0x2a,1);
      thunk_FUN_00418140(iVar1 + 0x2b,1);
      thunk_FUN_00418140(&DAT_00523644,1);
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 0x30;
    } while (uVar2 < DAT_0063578c);
  }
  thunk_FUN_00418140(&DAT_00523618,0xc);
  thunk_FUN_00418140(&DAT_00523641,1);
  thunk_FUN_00418140(&DAT_00523640,1);
  thunk_FUN_00418140(&DAT_0052363c,4);
  thunk_FUN_00418140(&DAT_00523628,4);
  if (*param_1 == 1) {
    uVar2 = 0;
    iVar3 = DAT_00635790;
    if (DAT_0063578c != 0) {
      do {
        FUN_00419890(iVar3);
        iVar3 = iVar3 + 0x30;
        uVar2 = uVar2 + 1;
      } while (uVar2 < DAT_0063578c);
    }
    FUN_00419890(&DAT_00523618);
  }
  return;
}


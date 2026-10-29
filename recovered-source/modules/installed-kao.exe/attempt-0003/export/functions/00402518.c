/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402518 thunk_FUN_0049fe20
 * Signature and identifiers may be inferred. Body: 00402518-0040251c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0049fe20(float param_1)

{
  int iVar1;
  int *piVar2;
  
  if (0.1 <= param_1) {
    _DAT_004df0d4 = param_1 * 0.8 + 0.2;
  }
  else {
    _DAT_004df0d4 = 0.0;
  }
  piVar2 = &DAT_005e7d70;
  do {
    if (((piVar2[-0xe] != 0) && (iVar1 = *piVar2, iVar1 != -1)) && ((&DAT_005ccf9c)[iVar1 * 9] != 0)
       ) {
      thunk_FUN_0049df90(iVar1,(&DAT_005ccfa4)[iVar1 * 9],1);
    }
    piVar2 = piVar2 + 0x15;
  } while ((int)piVar2 < 0x5edfe0);
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bd246 FUN_004bd246
 * Signature and identifiers may be inferred. Body: 004bd246-004bd398
 * Decompiler message: 
 */

void FUN_004bd246(int param_1)

{
  int *piVar1;
  size_t sVar2;
  int iVar3;
  char local_1a8 [260];
  undefined1 local_a4 [160];
  
  iVar3 = 0;
  piVar1 = &DAT_004e3228;
  do {
    if (param_1 == *piVar1) break;
    piVar1 = piVar1 + 2;
    iVar3 = iVar3 + 1;
  } while (piVar1 < &DAT_004e32b8);
  if (param_1 == (&DAT_004e3228)[iVar3 * 2]) {
    if ((DAT_00647c38 == 1) || ((DAT_00647c38 == 0 && (DAT_004e073c == 1)))) {
      _strlen(*(char **)(iVar3 * 8 + 0x4e322c));
      CallDLL();
      CallDLL();
    }
    else if (param_1 != 0xfc) {
      iVar3 = CallDLL();
      if (iVar3 == 0) {
        FUN_004b9910();
      }
      sVar2 = _strlen(local_1a8);
      if (0x3c < sVar2 + 1) {
        sVar2 = _strlen(local_1a8);
        _strncpy(&stack0xfffffe1d + sVar2,"...",3);
      }
      FUN_004b9910();
      FUN_004b9920();
      FUN_004b9920();
      FUN_004b9920();
      FUN_004bfcfc(local_a4,"Microsoft Visual C++ Runtime Library");
    }
  }
  return;
}


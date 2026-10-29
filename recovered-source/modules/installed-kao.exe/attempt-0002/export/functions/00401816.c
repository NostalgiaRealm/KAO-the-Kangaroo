/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401816 thunk_FUN_00406540
 * Signature and identifiers may be inferred. Body: 00401816-0040181a
 * Decompiler message: 
 */

void thunk_FUN_00406540(void)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  piVar3 = &DAT_004ccd70;
  do {
    if ((DAT_00557d44 == 0) || (piVar3[-3] != 0)) {
      cVar1 = *(char *)((int)&DAT_0055a6b4 + *piVar3);
      if (((cVar1 != '\0') && ((piVar3[-2] == 0 || (DAT_004cf680 == 0)))) &&
         ((piVar3[-1] == 0 || (*(char *)((int)&DAT_004e4710 + *piVar3) != cVar1)))) {
        (*(code *)piVar3[-4])();
      }
    }
    piVar3 = piVar3 + 5;
  } while (piVar3 < &DAT_004cd248);
  puVar4 = &DAT_0055a6b4;
  puVar5 = &DAT_004e4710;
  for (iVar2 = 0x45; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  return;
}


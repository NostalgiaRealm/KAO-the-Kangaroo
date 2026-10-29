/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b5760 FUN_004b5760
 * Signature and identifiers may be inferred. Body: 004b5760-004b57b9
 * Decompiler message: 
 */

void FUN_004b5760(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = FUN_004b4765((int)*param_1);
  if (iVar3 != 0x65) {
    do {
      param_1 = param_1 + 1;
      if (DAT_004e0afc < 2) {
        uVar4 = (byte)PTR_DAT_004e08f0[*param_1 * 2] & 4;
      }
      else {
        uVar4 = FUN_004b6f3b((int)*param_1,4);
      }
    } while (uVar4 != 0);
  }
  cVar2 = *param_1;
  *param_1 = DAT_004e0b00;
  do {
    param_1 = param_1 + 1;
    cVar1 = *param_1;
    *param_1 = cVar2;
    cVar2 = cVar1;
  } while (*param_1 != '\0');
  return;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bce8e FUN_004bce8e
 * Signature and identifiers may be inferred. Body: 004bce8e-004bcf26
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004bce8e(void)

{
  void *pvVar1;
  char *pcVar2;
  int local_c;
  int local_8;
  
  if (DAT_006495fc == 0) {
    FUN_004beec7();
  }
  CallDLL(0,&DAT_00647cc4,0x104);
  _DAT_00647bf4 = &DAT_00647cc4;
  pcVar2 = &DAT_00647cc4;
  if (*DAT_006495e0 != '\0') {
    pcVar2 = DAT_006495e0;
  }
  FUN_004bcf27(pcVar2,0,0,&local_8,&local_c);
  pvVar1 = _malloc(local_c + local_8 * 4);
  if (pvVar1 == (void *)0x0) {
    __amsg_exit(8);
  }
  FUN_004bcf27(pcVar2,pvVar1,(void *)((int)pvVar1 + local_8 * 4),&local_8,&local_c);
  _DAT_00647bdc = pvVar1;
  _DAT_00647bd8 = local_8 + -1;
  return;
}


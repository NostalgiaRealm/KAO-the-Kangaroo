/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b41ac FUN_004b41ac
 * Signature and identifiers may be inferred. Body: 004b41ac-004b4228
 * Decompiler message: 
 */

int FUN_004b41ac(uchar *param_1)

{
  int iVar1;
  size_t _MaxCount;
  size_t sVar2;
  int *piVar3;
  
  if (((DAT_006495ec != 0) &&
      ((DAT_00647be4 != (int *)0x0 ||
       (((DAT_00647bec != 0 && (iVar1 = FUN_004b9895(), iVar1 == 0)) && (DAT_00647be4 != (int *)0x0)
        ))))) && (piVar3 = DAT_00647be4, param_1 != (uchar *)0x0)) {
    _MaxCount = _strlen((char *)param_1);
    for (; (char *)*piVar3 != (char *)0x0; piVar3 = piVar3 + 1) {
      sVar2 = _strlen((char *)*piVar3);
      if (((_MaxCount < sVar2) && (((uchar *)*piVar3)[_MaxCount] == '=')) &&
         (iVar1 = __mbsnbicoll((uchar *)*piVar3,param_1,_MaxCount), iVar1 == 0)) {
        return *piVar3 + 1 + _MaxCount;
      }
    }
  }
  return 0;
}


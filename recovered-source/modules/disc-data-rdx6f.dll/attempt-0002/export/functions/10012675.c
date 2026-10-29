/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10012675 FUN_10012675
 * Signature and identifiers may be inferred. Body: 10012675-100126f1
 * Decompiler message: 
 */

int __cdecl FUN_10012675(uchar *param_1)

{
  int iVar1;
  size_t _MaxCount;
  size_t sVar2;
  int *piVar3;
  
  if (((DAT_100e0660 != 0) &&
      ((DAT_100debf8 != (int *)0x0 ||
       (((DAT_100dec00 != 0 && (iVar1 = FUN_10012731(), iVar1 == 0)) && (DAT_100debf8 != (int *)0x0)
        ))))) && (piVar3 = DAT_100debf8, param_1 != (uchar *)0x0)) {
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


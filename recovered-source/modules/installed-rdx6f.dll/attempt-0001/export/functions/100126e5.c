/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100126e5 FUN_100126e5
 * Signature and identifiers may be inferred. Body: 100126e5-10012761
 * Decompiler message: 
 */

int __cdecl FUN_100126e5(uchar *param_1)

{
  int iVar1;
  size_t _MaxCount;
  size_t sVar2;
  int *piVar3;
  
  if (((DAT_100e0640 != 0) &&
      ((DAT_100debf0 != (int *)0x0 ||
       (((DAT_100debf8 != 0 && (iVar1 = FUN_100127a1(), iVar1 == 0)) && (DAT_100debf0 != (int *)0x0)
        ))))) && (piVar3 = DAT_100debf0, param_1 != (uchar *)0x0)) {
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


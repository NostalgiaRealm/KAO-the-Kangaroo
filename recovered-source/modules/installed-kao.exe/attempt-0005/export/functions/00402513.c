/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402513 thunk_FUN_00495f40
 * Signature and identifiers may be inferred. Body: 00402513-00402517
 * Decompiler message: 
 */

undefined4 thunk_FUN_00495f40(void)

{
  UINT UVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  CHAR aCStack_480 [128];
  undefined1 auStack_400 [1024];
  
  iVar4 = 0x43;
  do {
    FUN_004b364e(aCStack_480,&DAT_004de854,iVar4);
    UVar1 = GetDriveTypeA(aCStack_480);
    if (UVar1 == 5) {
      FUN_004b364e(auStack_400,s__sDATA_kao_dat_004de840,aCStack_480);
      iVar2 = FUN_004b4199(auStack_400,&DAT_004d30f8);
      if (iVar2 != 0) {
        iVar3 = thunk_FUN_0042ee80(iVar2);
        FUN_004b40cc(iVar2);
        if (iVar3 == 0x29a) {
          return 1;
        }
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x5b);
  return 0;
}


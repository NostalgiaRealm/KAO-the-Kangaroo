/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004c046f FUN_004c046f
 * Signature and identifiers may be inferred. Body: 004c046f-004c05b4
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

int FUN_004c046f(uint param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined1 local_1004 [4092];
  undefined4 uStack_8;
  
  uStack_8 = 0x4c047c;
  iVar5 = 0;
  if ((param_1 < DAT_006495dc) &&
     ((*(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 8) & 1) != 0)) {
    iVar1 = FUN_004b9a00(param_1,0,1);
    if ((iVar1 != -1) && (iVar2 = FUN_004b9a00(param_1,0,2), iVar2 != -1)) {
      iVar2 = param_2 - iVar2;
      if (iVar2 < 1) {
        if (iVar2 < 0) {
          FUN_004b9a00(param_1,param_2,0);
          uVar3 = FUN_004be4a1(param_1);
          iVar5 = CallDLL(uVar3);
          iVar5 = (iVar5 != 0) - 1;
          if (iVar5 == -1) {
            DAT_00647bbc = 0xd;
            DAT_00647bc0 = CallDLL();
          }
        }
      }
      else {
        _memset(local_1004,0,0x1000);
        uVar3 = FUN_004c0d75(param_1,0x8000);
        do {
          iVar4 = 0x1000;
          if (iVar2 < 0x1000) {
            iVar4 = iVar2;
          }
          iVar4 = FUN_004b8e2c(param_1,local_1004,iVar4);
          if (iVar4 == -1) {
            if (DAT_00647bc0 == 5) {
              DAT_00647bbc = 0xd;
            }
            iVar5 = -1;
            break;
          }
          iVar2 = iVar2 - iVar4;
        } while (0 < iVar2);
        FUN_004c0d75(param_1,uVar3);
      }
      FUN_004b9a00(param_1,iVar1,0);
      return iVar5;
    }
  }
  else {
    DAT_00647bbc = 9;
  }
  return -1;
}


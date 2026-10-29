/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043f1dc FUN_0043f1dc
 * Signature and identifiers may be inferred. Body: 0043f1dc-0043f271
 * Decompiler message: 
 */

void FUN_0043f1dc(undefined4 *param_1,int *param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  FUN_00403b3c(param_2,param_1);
  iVar3 = 1;
  do {
    iVar2 = FUN_00403d68(*param_2);
    if (iVar2 < iVar3) {
      return;
    }
    bVar1 = *(byte *)(*param_2 + -1 + iVar3);
    if (((byte)PTR_DAT_0047cdd0[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) == 0) {
      if (bVar1 == 0x26) {
        if ((PTR_DAT_0047cde8[8] != '\0') && (1 < iVar3)) {
          iVar2 = FUN_00403d68(*param_2);
          if ((1 < iVar2 - iVar3) &&
             ((*(char *)(*param_2 + -2 + iVar3) == '(' && (*(char *)(*param_2 + 1 + iVar3) == ')')))
             ) {
            FUN_00403fb0(param_2,iVar3 + -1,4);
            goto LAB_0043f263;
          }
        }
        FUN_00403fb0(param_2,iVar3,1);
      }
    }
    else {
      iVar3 = iVar3 + 1;
    }
LAB_0043f263:
    iVar3 = iVar3 + 1;
  } while( true );
}


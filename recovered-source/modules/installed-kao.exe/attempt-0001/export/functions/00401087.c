/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401087 thunk_FUN_004a69a0
 * Signature and identifiers may be inferred. Body: 00401087-0040108b
 * Decompiler message: 
 */

int thunk_FUN_004a69a0(int param_1,int param_2,int param_3,int param_4,int param_5,uint *param_6)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  int iStack_c;
  uint uStack_8;
  undefined1 auStack_4 [4];
  
  uVar1 = (*DAT_005ccd78)();
  uStack_8 = uVar1;
  if (*param_6 < uVar1) {
    iVar2 = (*DAT_005ccd70)(*param_6);
    iVar6 = 0;
    if (0 < iVar2) {
      do {
        (*DAT_005ccd7c)(&iStack_24,&iStack_20,&iStack_1c,&iStack_c,&iStack_28,&iStack_18,iVar6,
                        *param_6);
        if (((((param_4 == iStack_28) && (param_1 == iStack_24)) && (param_2 == iStack_20)) &&
            (param_3 == iStack_1c)) && (((param_4 != 0 || (param_5 == 0)) || (iStack_18 != 0)))) {
          return iVar6;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < iVar2);
    }
  }
  uVar5 = 0;
  iStack_28 = -1;
  iVar2 = 0x7fffffff;
  if (uVar1 != 0) {
    do {
      iStack_c = (*DAT_005ccd70)(*param_6);
      iVar6 = 0;
      if (0 < iStack_c) {
        do {
          (*DAT_005ccd7c)(&iStack_1c,&iStack_20,&iStack_24,auStack_4,&iStack_14,&iStack_18,iVar6,
                          uVar5);
          if (((param_4 == 0) && (param_5 != 0)) && (iStack_18 == 0)) {
            iVar3 = 1;
          }
          else {
            iVar3 = 0;
          }
          uVar1 = param_1 - iStack_1c >> 0x1f;
          uVar4 = param_2 - iStack_20 >> 0x1f;
          iStack_10 = ((param_1 - iStack_1c ^ uVar1) - uVar1) +
                      ((param_2 - iStack_20 ^ uVar4) - uVar4);
          uVar1 = param_3 - iStack_24 >> 0x1f;
          uVar4 = param_4 - iStack_14 >> 0x1f;
          iVar3 = ((param_4 - iStack_14 ^ uVar4) - uVar4) +
                  ((param_3 - iStack_24 ^ uVar1) - uVar1) + iVar3 + iStack_10;
          if (iVar3 < iVar2) {
            *param_6 = uVar5;
            iVar2 = iVar3;
            iStack_28 = iVar6;
          }
          iVar6 = iVar6 + 1;
          uVar1 = uStack_8;
        } while (iVar6 < iStack_c);
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 < uVar1);
  }
  return iStack_28;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004c05b5 FUN_004c05b5
 * Signature and identifiers may be inferred. Body: 004c05b5-004c0854
 * Decompiler message: 
 */

void * __thiscall FUN_004c05b5(undefined4 param_1,void *param_2,uint param_3)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  uint uVar6;
  undefined4 local_8;
  
  local_8 = param_1;
  if (param_2 == (void *)0x0) {
    pvVar1 = _malloc(param_3);
  }
  else {
    if (param_3 == 0) {
      FUN_004b5353(param_2);
    }
    else {
      uVar6 = param_3;
      if (DAT_00648128 == 3) {
        do {
          if (uVar6 < 0xffffffe1) {
            iVar2 = FUN_004ba49f(param_2);
            if (iVar2 == 0) {
LAB_004c06ac:
              if (uVar6 == 0) {
                uVar6 = 1;
              }
              uVar6 = uVar6 + 0xf & 0xfffffff0;
              pvVar1 = (void *)CallDLL(DAT_00648118,0,param_2,uVar6);
            }
            else {
              if (DAT_00648114 < uVar6) {
LAB_004c0665:
                if (uVar6 == 0) {
                  uVar6 = 1;
                }
                uVar6 = uVar6 + 0xf & 0xfffffff0;
                pvVar1 = (void *)CallDLL(DAT_00648118,0,uVar6);
                if (pvVar1 != (void *)0x0) {
                  uVar4 = *(int *)((int)param_2 + -4) - 1;
                  if (uVar6 <= uVar4) {
                    uVar4 = uVar6;
                  }
                  FUN_004b90f0(pvVar1,param_2,uVar4);
                  FUN_004ba4ca(iVar2,param_2);
                }
              }
              else {
                iVar3 = FUN_004baca8(iVar2,param_2,uVar6);
                pvVar1 = param_2;
                if (iVar3 == 0) {
                  pvVar1 = (void *)FUN_004ba7f3(uVar6);
                  if (pvVar1 == (void *)0x0) goto LAB_004c0665;
                  uVar4 = *(int *)((int)param_2 + -4) - 1;
                  if (uVar6 <= uVar4) {
                    uVar4 = uVar6;
                  }
                  FUN_004b90f0(pvVar1,param_2,uVar4);
                  iVar2 = FUN_004ba49f(param_2);
                  FUN_004ba4ca(iVar2,param_2);
                }
                if (pvVar1 == (void *)0x0) goto LAB_004c0665;
              }
              if (iVar2 == 0) goto LAB_004c06ac;
            }
            if (pvVar1 != (void *)0x0) {
              return pvVar1;
            }
          }
          if (DAT_00647cb4 == 0) {
            return (void *)0x0;
          }
          iVar2 = FUN_004ba0f0(uVar6);
        } while (iVar2 != 0);
      }
      else if (DAT_00648128 == 2) {
        if (param_3 < 0xffffffe1) {
          if (param_3 == 0) {
            uVar6 = 0x10;
          }
          else {
            uVar6 = param_3 + 0xf & 0xfffffff0;
          }
        }
        do {
          if (uVar6 < 0xffffffe1) {
            pbVar5 = (byte *)FUN_004bb61c(param_2,&local_8,&param_3);
            if (pbVar5 == (byte *)0x0) {
              pvVar1 = (void *)CallDLL(DAT_00648118,0,param_2,uVar6);
            }
            else {
              if (uVar6 < DAT_004e2eac) {
                iVar2 = FUN_004bb9e4(local_8,param_3,pbVar5,uVar6 >> 4);
                pvVar1 = param_2;
                if (iVar2 == 0) {
                  pvVar1 = (void *)FUN_004bb6b8(uVar6 >> 4);
                  if (pvVar1 == (void *)0x0) goto LAB_004c079a;
                  uVar4 = (uint)*pbVar5 << 4;
                  if (uVar6 <= (uint)*pbVar5 << 4) {
                    uVar4 = uVar6;
                  }
                  FUN_004b90f0(pvVar1,param_2,uVar4);
                  FUN_004bb673(local_8,param_3,pbVar5);
                }
                if (pvVar1 != (void *)0x0) {
                  return pvVar1;
                }
              }
LAB_004c079a:
              pvVar1 = (void *)CallDLL(DAT_00648118,0,uVar6);
              if (pvVar1 == (void *)0x0) goto LAB_004c07f2;
              uVar4 = (uint)*pbVar5 << 4;
              if (uVar6 <= (uint)*pbVar5 << 4) {
                uVar4 = uVar6;
              }
              FUN_004b90f0(pvVar1,param_2,uVar4);
              FUN_004bb673(local_8,param_3,pbVar5);
            }
            if (pvVar1 != (void *)0x0) {
              return pvVar1;
            }
          }
LAB_004c07f2:
          if (DAT_00647cb4 == 0) {
            return (void *)0x0;
          }
          iVar2 = FUN_004ba0f0(uVar6);
        } while (iVar2 != 0);
      }
      else {
        do {
          if (uVar6 < 0xffffffe1) {
            if (uVar6 == 0) {
              uVar6 = 1;
            }
            uVar6 = uVar6 + 0xf & 0xfffffff0;
            pvVar1 = (void *)CallDLL(DAT_00648118,0,param_2,uVar6);
            if (pvVar1 != (void *)0x0) {
              return pvVar1;
            }
          }
          if (DAT_00647cb4 == 0) {
            return (void *)0x0;
          }
          iVar2 = FUN_004ba0f0(uVar6);
        } while (iVar2 != 0);
      }
    }
    pvVar1 = (void *)0x0;
  }
  return pvVar1;
}


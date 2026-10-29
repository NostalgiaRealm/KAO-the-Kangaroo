/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c4e thunk_FUN_0045ada0
 * Signature and identifiers may be inferred. Body: 00401c4e-00401c52
 * Decompiler message: 
 */

void thunk_FUN_0045ada0(int *param_1,int param_2,int param_3,float param_4,int param_5,float param_6
                       ,undefined4 param_7,uint param_8)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  undefined4 unaff_EBX;
  int *piVar7;
  undefined4 unaff_EDI;
  uint uVar8;
  undefined8 uVar9;
  
  if (param_1[8] == 0) {
    if (param_8 != 0) {
      param_3 = param_5;
      param_4 = param_6;
    }
    FUN_004b49eb((double)param_4);
    uVar3 = __ftol();
    uVar9 = CONCAT44(unaff_EBX,unaff_EDI);
    uVar4 = thunk_FUN_00413dd0(*(undefined4 *)(*param_1 + 4),param_3);
    if (uVar4 <= uVar3) {
      uVar3 = uVar3 - uVar4;
    }
    if ((param_1[6] != 0) && (param_2 != 0)) {
      thunk_FUN_0049ea50(param_1[5],param_2,param_1[3],param_1[4],0,uVar9);
    }
    iVar1 = *param_1;
    param_8 = 0;
    if (*(int *)(iVar1 + 8) != 0) {
      piVar7 = (int *)(*(int *)(iVar1 + 0x10) + 0xc);
      do {
        iVar5 = *(int *)(param_1[7] + param_8 * 4);
        if ((-1 < iVar5) && (param_2 != 0)) {
          thunk_FUN_0049ea50(iVar5,param_2,param_1[3],param_1[4],0);
        }
        if (((piVar7[3] == uVar3) && (piVar7[2] == param_3)) &&
           ((param_3 != param_1[1] || (uVar3 != param_1[2])))) {
          if (piVar7[1] == 0) {
            if (param_1[6] != 0) {
              thunk_FUN_0049f840(param_1[5],0);
            }
            iVar5 = thunk_FUN_0049e620(*piVar7,param_2,param_1[3],param_1[4],param_1 + 6,0);
            param_1[5] = iVar5;
          }
          else {
            piVar2 = (int *)param_1[7];
            if (piVar2[param_8] < 0) {
              uVar8 = 0;
              uVar4 = *(uint *)(iVar1 + 8);
              if (uVar4 != 0) {
                iVar5 = 0;
                piVar6 = piVar2;
                do {
                  if (((param_8 != uVar8) &&
                      (*(int *)(*(int *)(iVar1 + 0x10) + 0xc + iVar5) == *piVar7)) && (-1 < *piVar6)
                     ) break;
                  uVar8 = uVar8 + 1;
                  iVar5 = iVar5 + 0x1c;
                  piVar6 = piVar6 + 1;
                } while (uVar8 < uVar4);
              }
              if (uVar8 == uVar4) {
                iVar5 = thunk_FUN_0049e620(*piVar7,param_2,param_1[3],param_1[4],0);
                piVar2[param_8] = iVar5;
              }
              else {
                thunk_FUN_0049e950(piVar2[uVar8],0);
                *(undefined4 *)(param_1[7] + uVar8 * 4) = 0xffffffff;
              }
            }
          }
        }
        piVar7 = piVar7 + 7;
        param_8 = param_8 + 1;
      } while (param_8 < *(uint *)(iVar1 + 8));
    }
    param_1[2] = uVar3;
    param_1[1] = param_3;
  }
  return;
}


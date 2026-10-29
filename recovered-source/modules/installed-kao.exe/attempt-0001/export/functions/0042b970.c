/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042b970 FUN_0042b970
 * Signature and identifiers may be inferred. Body: 0042b970-0042bbe3
 * Decompiler message: 
 */

void FUN_0042b970(int param_1,int param_2,char *param_3,int param_4)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  byte *pbVar4;
  byte *pbVar5;
  int iVar6;
  undefined **ppuVar7;
  byte *pbVar8;
  char *pcVar9;
  bool bVar10;
  int local_40c;
  int local_408;
  byte local_400 [1024];
  
  cVar1 = *param_3;
  do {
    if (cVar1 == '\0') {
      return;
    }
    pcVar3 = _strchr(param_3,0x2c);
    if (pcVar3 != (char *)0x0) {
      *pcVar3 = '\0';
    }
    pbVar4 = (byte *)thunk_FUN_0042ef00(param_3);
    pbVar5 = &DAT_004d0458;
    pbVar8 = pbVar4;
    do {
      bVar2 = *pbVar5;
      bVar10 = bVar2 < *pbVar8;
      if (bVar2 != *pbVar8) {
LAB_0042b9d6:
        iVar6 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
        goto LAB_0042b9db;
      }
      if (bVar2 == 0) break;
      bVar2 = pbVar5[1];
      bVar10 = bVar2 < pbVar8[1];
      if (bVar2 != pbVar8[1]) goto LAB_0042b9d6;
      pbVar5 = pbVar5 + 2;
      pbVar8 = pbVar8 + 2;
    } while (bVar2 != 0);
    iVar6 = 0;
LAB_0042b9db:
    if (iVar6 == 0) {
      *(undefined4 *)(param_1 + 0x178 + param_2 * 4) = 1;
    }
    else {
      local_40c = 0;
      ppuVar7 = &PTR_DAT_004cfda4;
      do {
        local_408 = 0;
        do {
          pcVar9 = &DAT_00522c90;
          if (local_408 != 0) {
            pcVar9 = s_object__004d044c;
          }
          FUN_004b364e(local_400,s_1__s_s_004d0444,pcVar9,*ppuVar7);
          pbVar8 = local_400;
          pbVar5 = pbVar4;
          do {
            bVar2 = *pbVar8;
            bVar10 = bVar2 < *pbVar5;
            if (bVar2 != *pbVar5) {
LAB_0042ba65:
              iVar6 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
              goto LAB_0042ba6a;
            }
            if (bVar2 == 0) break;
            bVar2 = pbVar8[1];
            bVar10 = bVar2 < pbVar5[1];
            if (bVar2 != pbVar5[1]) goto LAB_0042ba65;
            pbVar8 = pbVar8 + 2;
            pbVar5 = pbVar5 + 2;
          } while (bVar2 != 0);
          iVar6 = 0;
LAB_0042ba6a:
          if (iVar6 == 0) {
            *(undefined4 *)(param_1 + 0x28 + (param_2 + local_40c * 6) * 4) = 1;
            goto LAB_0042bba5;
          }
          FUN_004b364e(local_400,s_2__s_s_004d043c,pcVar9,*ppuVar7);
          pbVar8 = local_400;
          pbVar5 = pbVar4;
          do {
            bVar2 = *pbVar8;
            bVar10 = bVar2 < *pbVar5;
            if (bVar2 != *pbVar5) {
LAB_0042bab3:
              iVar6 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
              goto LAB_0042bab8;
            }
            if (bVar2 == 0) break;
            bVar2 = pbVar8[1];
            bVar10 = bVar2 < pbVar5[1];
            if (bVar2 != pbVar5[1]) goto LAB_0042bab3;
            pbVar8 = pbVar8 + 2;
            pbVar5 = pbVar5 + 2;
          } while (bVar2 != 0);
          iVar6 = 0;
LAB_0042bab8:
          if (iVar6 == 0) {
            *(undefined4 *)(param_1 + 0xd0 + (param_2 + local_40c * 6) * 4) = 1;
            goto LAB_0042bba5;
          }
          FUN_004b364e(local_400,&DAT_004cdbf4,pcVar9,*ppuVar7);
          pbVar8 = local_400;
          pbVar5 = pbVar4;
          do {
            bVar2 = *pbVar8;
            bVar10 = bVar2 < *pbVar5;
            if (bVar2 != *pbVar5) {
LAB_0042bb01:
              iVar6 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
              goto LAB_0042bb06;
            }
            if (bVar2 == 0) break;
            bVar2 = pbVar8[1];
            bVar10 = bVar2 < pbVar5[1];
            if (bVar2 != pbVar5[1]) goto LAB_0042bb01;
            pbVar8 = pbVar8 + 2;
            pbVar5 = pbVar5 + 2;
          } while (bVar2 != 0);
          iVar6 = 0;
LAB_0042bb06:
          if (iVar6 == 0) {
            iVar6 = param_2 + local_40c * 6;
            *(undefined4 *)(param_1 + 0x28 + iVar6 * 4) = 1;
            *(undefined4 *)(param_1 + 0xd0 + iVar6 * 4) = 1;
            goto LAB_0042bba5;
          }
          local_408 = local_408 + 1;
        } while (local_408 < 2);
        ppuVar7 = ppuVar7 + 1;
        local_40c = local_40c + 1;
      } while ((int)ppuVar7 < 0x4cfdc0);
LAB_0042bba5:
      if (local_40c == 7) {
        thunk_FUN_0042ec60(s__s__anim___s__not_found__004cd6c0,*(undefined4 *)(param_4 + 0xc),pbVar4
                          );
      }
    }
    if (pcVar3 == (char *)0x0) {
      return;
    }
    cVar1 = pcVar3[1];
    param_3 = pcVar3 + 1;
  } while( true );
}


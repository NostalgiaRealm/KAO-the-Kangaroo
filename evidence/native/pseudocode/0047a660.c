// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047a660

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047a660(uint *param_1)

{
  byte bVar1;
  float fVar2;
  float fVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  float *pfVar7;
  float local_c;
  float local_4;
  
  puVar4 = param_1;
  if ((int)*param_1 < (int)param_1[1]) {
    thunk_FUN_0047a390(*param_1 * 0x60 + param_1[5],param_1 + 7);
    DAT_0058d5a8 = DAT_0058d5a8 + 1;
  }
  uVar6 = 0;
  if (*param_1 != 0) {
    param_1 = (uint *)0x0;
    do {
      pfVar7 = (float *)((int)param_1 + puVar4[5]);
      *pfVar7 = *pfVar7 + pfVar7[3];
      pfVar7[1] = pfVar7[4] + pfVar7[1];
      pfVar7[2] = pfVar7[5] + pfVar7[2];
      pfVar7[3] = pfVar7[3] + pfVar7[6];
      pfVar7[4] = pfVar7[4] + pfVar7[7];
      pfVar7[5] = pfVar7[5] + pfVar7[8];
      *(int *)(puVar4[5] + 0x48 + (int)param_1) = *(int *)(puVar4[5] + 0x48 + (int)param_1) + 1;
      puVar4[0x16] = puVar4[0x16] + 1;
      if (pfVar7[0xd] < pfVar7[1]) {
        local_c = *pfVar7;
        fVar2 = pfVar7[1];
        local_4 = pfVar7[2];
        if ((uVar6 & 1) == 0) {
          local_4 = (float)(&DAT_0058abe8)[((uint)pfVar7[0x12] & 0x7f) * 0x10] * _DAT_004c7114 +
                    local_4;
        }
        else {
          local_c = (float)(&DAT_0058abe8)[((uint)pfVar7[0x12] & 0x7f) * 0x10] * _DAT_004c7114 +
                    local_c;
        }
        if ((*(byte *)((int)param_1 + 0x48 + puVar4[5]) & 3) == 0) {
          if (pfVar7[1] - pfVar7[0xd] <= _DAT_004c74ec) {
            iVar5 = __ftol();
          }
          else {
            iVar5 = __ftol();
          }
          if ((float)_DAT_004c7070 <= pfVar7[0x10]) {
            pfVar7[0x10] = 1.0;
          }
          else {
            pfVar7[0x10] = pfVar7[0x10] + (float)_DAT_004c7470;
          }
          *(uint *)((int)pfVar7[0x15] + 0x34) = iVar5 << 0x18 | puVar4[0x18];
        }
        bVar1 = *(byte *)(pfVar7 + 0x12);
        fVar3 = pfVar7[0x15];
        *(ushort *)((int)fVar3 + 0x3c) = (ushort)bVar1 << 8;
        *(float *)((int)fVar3 + 0xc) = local_c;
        *(float *)((int)fVar3 + 0x10) = fVar2;
        *(float *)((int)fVar3 + 0x14) = local_4;
        *(undefined2 *)((int)fVar3 + 0x38) = 0;
        *(undefined2 *)((int)fVar3 + 0x3a) = 0;
        *(byte *)((int)fVar3 + 0x3f) =
             (bVar1 == 0xffff00) << 4 | *(byte *)((int)fVar3 + 0x3f) & 0xef | 0xc;
      }
      else {
        thunk_FUN_0047a390(pfVar7,puVar4 + 7);
      }
      uVar6 = uVar6 + 1;
      param_1 = (uint *)((int)param_1 + 0x60);
    } while (uVar6 < *puVar4);
  }
  return;
}



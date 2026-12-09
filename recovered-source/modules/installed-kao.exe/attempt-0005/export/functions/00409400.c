/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00409400 FUN_00409400
 * Signature and identifiers may be inferred. Body: 00409400-0040950b
 * Decompiler message: 
 */

void FUN_00409400(void)

{
  float *pfVar1;
  short sVar2;
  float fVar3;
  uint uVar4;
  undefined4 uVar5;
  float *pfVar6;
  float *pfVar7;
  int local_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_58 [22];
  
  local_7c = 0;
  if (0 < DAT_00513c30) {
    pfVar7 = (float *)&DAT_00513c50;
    do {
      if (((uint)pfVar7[0x4c] & 1) != 0) {
        thunk_FUN_004a3d00(local_7c);
        uVar4 = thunk_FUN_0043c500(pfVar7[-4],pfVar7[8]);
        uVar5 = thunk_FUN_0043c540(pfVar7[-4],&local_6c,&local_78,pfVar7[8],(uint)pfVar7[9] % uVar4)
        ;
        uVar4 = 0;
        pfVar6 = local_58;
        do {
          fVar3 = local_6c;
          if ((uVar4 & 1) != 0) {
            fVar3 = local_78;
          }
          pfVar6[-2] = fVar3;
          pfVar1 = pfVar6 + -2;
          fVar3 = local_68;
          if ((uVar4 & 2) != 0) {
            fVar3 = local_74;
          }
          pfVar6[-1] = fVar3;
          fVar3 = local_64;
          if ((uVar4 & 4) != 0) {
            fVar3 = local_70;
          }
          sVar2 = *(short *)(pfVar7 + 2);
          *pfVar6 = fVar3;
          uVar5 = thunk_FUN_00466840(pfVar1,pfVar1,
                                     CONCAT22((short)((uint)uVar5 >> 0x10),sVar2 + 0x1000) << 3);
          uVar4 = uVar4 + 1;
          *pfVar1 = pfVar7[-2] + *pfVar1;
          pfVar6[-1] = pfVar7[-1] + pfVar6[-1];
          *pfVar6 = *pfVar7 + *pfVar6;
          pfVar6 = pfVar6 + 3;
        } while ((int)uVar4 < 8);
        thunk_FUN_0043c600(pfVar7[-4]);
      }
      local_7c = local_7c + 1;
      pfVar7 = pfVar7 + 0xb8;
    } while (local_7c < DAT_00513c30);
  }
  return;
}


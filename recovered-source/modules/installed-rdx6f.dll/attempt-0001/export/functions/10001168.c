/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001168 thunk_FUN_10001d80
 * Signature and identifiers may be inferred. Body: 10001168-1000116c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10001d80(void)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  float10 fVar4;
  float10 extraout_ST0;
  float10 fVar5;
  longlong lVar6;
  int iStack_604;
  undefined2 uStack_600;
  undefined2 auStack_5fe [255];
  undefined2 uStack_400;
  undefined2 auStack_3fe [255];
  undefined2 uStack_200;
  undefined2 auStack_1fe [255];
  
  fVar4 = (float10)1.0 / (float10)_DAT_10025d14;
  uStack_600 = 0;
  uStack_400 = 0;
  uStack_200 = 0;
  iStack_604 = 1;
  puVar2 = auStack_3fe;
  iVar3 = 0xff;
  do {
    fVar5 = (float10)log2((float10)iStack_604 * (float10)0.00390625);
    fVar5 = (float10)1.4426950408889634 * (float10)0.6931471805599453 * fVar5 * fVar4;
    fVar4 = ROUND(fVar5);
    fVar5 = (float10)f2xm1(fVar5 - fVar4);
    fscale((float10)1 + fVar5,fVar4);
    lVar6 = __ftol();
    uVar1 = (undefined2)lVar6;
    puVar2[-0x100] = uVar1;
    *puVar2 = uVar1;
    puVar2[0x100] = uVar1;
    iStack_604 = iStack_604 + 1;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + -1;
    fVar4 = extraout_ST0;
  } while (iVar3 != 0);
  (**(code **)(*DAT_100bed50 + 0x10))(DAT_100bed50,0,&uStack_600);
  return;
}


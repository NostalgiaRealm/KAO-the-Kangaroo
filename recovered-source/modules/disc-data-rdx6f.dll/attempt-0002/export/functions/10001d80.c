/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001d80 FUN_10001d80
 * Signature and identifiers may be inferred. Body: 10001d80-10001e32
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10001d80(void)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  int iVar3;
  float10 fVar4;
  float10 extraout_ST0;
  float10 fVar5;
  longlong lVar6;
  int local_604;
  undefined2 local_600;
  undefined2 local_5fe [255];
  undefined2 local_400;
  undefined2 local_3fe [255];
  undefined2 local_200;
  undefined2 local_1fe [255];
  
  fVar4 = (float10)1.0 / (float10)_DAT_10025d14;
  local_600 = 0;
  local_400 = 0;
  local_200 = 0;
  local_604 = 1;
  puVar2 = local_3fe;
  iVar3 = 0xff;
  do {
    fVar5 = (float10)log2((float10)local_604 * (float10)0.00390625);
    fVar5 = (float10)1.4426950408889634 * (float10)0.6931471805599453 * fVar5 * fVar4;
    fVar4 = ROUND(fVar5);
    fVar5 = (float10)f2xm1(fVar5 - fVar4);
    fscale((float10)1 + fVar5,fVar4);
    lVar6 = __ftol();
    uVar1 = (undefined2)lVar6;
    puVar2[-0x100] = uVar1;
    *puVar2 = uVar1;
    puVar2[0x100] = uVar1;
    local_604 = local_604 + 1;
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + -1;
    fVar4 = extraout_ST0;
  } while (iVar3 != 0);
  (**(code **)(*DAT_100bed50 + 0x10))(DAT_100bed50,0,&local_600);
  return;
}


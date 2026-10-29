/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041cfac FUN_0041cfac
 * Signature and identifiers may be inferred. Body: 0041cfac-0041d018
 * Decompiler message: 
 */

void FUN_0041cfac(int param_1,int *param_2,int param_3)

{
  short local_70 [7];
  undefined4 local_62 [21];
  
  FUN_0041c734(param_1);
  if (param_3 == 0) {
    FUN_00402abc(local_62,0x54,0);
    FUN_0041c974(param_1,0,0,(int *)0x0,0,local_62);
  }
  else {
    FUN_004113d4(param_2,local_70,0xe);
    if (local_70[0] != 0x4d42) {
      FUN_004181fc();
    }
    FUN_0041ca9c(param_1,param_2,param_3 + -0xe);
  }
  return;
}


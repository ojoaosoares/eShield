/* Auto-generated integer ML models (DT, RF, MLP) for XDP tail calls. */
#ifndef ESHIELD_ML_MODELS_H
#define ESHIELD_ML_MODELS_H

#define ESHIELD_DT_NFEAT 21

struct eshield_nn_scratch {
    __s64 f[21];
    __s64 x[21];
    __s64 h1[32];
    __s64 h2[16];
};

static __always_inline int eshield_dt_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[19] <= 95500LL) {
        if (f[1] <= 20500LL) {
            if (f[0] <= 20500LL) {
                if (f[0] <= 2500LL) {
                    if (f[17] <= 52000LL) {
                        if (f[19] <= 17500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[5] <= 1129000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[1] <= 8500LL) {
                        if (f[1] <= 2500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[5] <= 1130500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (f[5] <= 1130500LL) {
                    if (f[1] <= 500LL) {
                        if (f[0] <= 72500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[8] <= 500LL) {
                        return 0;
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            if (f[17] <= 1088000LL) {
                if (f[18] <= 73500LL) {
                    if (f[18] <= 72500LL) {
                        if (f[0] <= 18500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[1] <= 45000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[17] <= 319500LL) {
                        if (f[18] <= 318500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[17] <= 320500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                return 0;
            }
        }
    } else {
        if (f[5] <= 1024500LL) {
            if (f[17] <= 272500LL) {
                if (f[1] <= 1500LL) {
                    if (f[19] <= 240500LL) {
                        if (f[5] <= 164500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 251500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[16] <= 248500LL) {
                        if (f[0] <= 101500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[17] <= 249500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                if (f[17] <= 350500LL) {
                    if (f[0] <= 201500LL) {
                        if (f[19] <= 349500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[10] <= 500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[1] <= 1500LL) {
                        if (f[16] <= 395500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 38500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            if (f[19] <= 96500LL) {
                return 0;
            } else {
                return 0;
            }
        }
    }
}

static __always_inline int eshield_rf_tree_0(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[5] <= 1024500LL) {
        if (f[19] <= 32500LL) {
            if (f[1] <= 3500LL) {
                if (f[0] <= 20500LL) {
                    if (f[18] <= 177000LL) {
                        if (f[17] <= 169500LL) {
                            if (f[6] <= 24774474LL) {
                                if (f[5] <= 70000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[6] <= 24821502LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 9747345LL) {
                                if (f[2] <= 4500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 9000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[0] <= 7500LL) {
                            return 1;
                        } else {
                            if (f[1] <= 2500LL) {
                                if (f[5] <= 250000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[9] <= 500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (f[6] <= 394609LL) {
                    if (f[17] <= 80000LL) {
                        if (f[0] <= 8000LL) {
                            if (f[19] <= 25000LL) {
                                if (f[1] <= 10500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[5] <= 426000LL) {
                            if (f[1] <= 13500LL) {
                                return 1;
                            } else {
                                if (f[5] <= 419000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            if (f[0] <= 3500LL) {
                if (f[1] <= 8500LL) {
                    if (f[0] <= 2500LL) {
                        return 1;
                    } else {
                        if (f[19] <= 249000LL) {
                            if (f[16] <= 55000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 132500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[1] <= 23500LL) {
                        if (f[1] <= 22500LL) {
                            return 1;
                        } else {
                            if (f[5] <= 584500LL) {
                                return 1;
                            } else {
                                if (f[16] <= 708000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                if (f[5] <= 272500LL) {
                    if (f[9] <= 500LL) {
                        if (f[5] <= 248500LL) {
                            if (f[19] <= 201500LL) {
                                if (f[19] <= 200500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 243500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[17] <= 250500LL) {
                                if (f[16] <= 249500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 251500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[1] <= 111500LL) {
                            if (f[19] <= 167500LL) {
                                return 1;
                            } else {
                                if (f[0] <= 83500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 268500LL) {
                                if (f[0] <= 51500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 269500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[5] <= 350500LL) {
                        if (f[1] <= 500LL) {
                            if (f[5] <= 305500LL) {
                                if (f[9] <= 500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 57500LL) {
                                if (f[19] <= 33500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 349500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[0] <= 38500LL) {
                            if (f[17] <= 668500LL) {
                                return 1;
                            } else {
                                if (f[17] <= 669500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[17] <= 747500LL) {
                                if (f[9] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 763500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[5] <= 6973500LL) {
            if (f[20] <= 500LL) {
                if (f[5] <= 2008500LL) {
                    return 0;
                } else {
                    if (f[12] <= 5500LL) {
                        if (f[19] <= 32450LL) {
                            if (f[18] <= 893500LL) {
                                if (f[6] <= 1584296LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 1355500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 3000000LL) {
                                if (f[8] <= 1500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[3] <= 8500LL) {
                            return 0;
                        } else {
                            if (f[7] <= 89038LL) {
                                if (f[6] <= 62957400LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                }
            } else {
                if (f[13] <= 550LL) {
                    if (f[13] <= 464LL) {
                        if (f[9] <= 1500LL) {
                            if (f[16] <= 1348000LL) {
                                if (f[7] <= 2515612LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 42530LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 166581680LL) {
                                if (f[16] <= 733375LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 237034LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 3000LL) {
                            if (f[0] <= 10500LL) {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 1187750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[12] <= 1500LL) {
                        if (f[19] <= 88000LL) {
                            if (f[0] <= 19500LL) {
                                if (f[0] <= 9500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[19] <= 92500LL) {
                                if (f[19] <= 91000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            if (f[5] <= 6999500LL) {
                if (f[6] <= 200068512000LL) {
                    if (f[3] <= 7500LL) {
                        if (f[1] <= 12500LL) {
                            if (f[7] <= 164510625LL) {
                                if (f[18] <= 193500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 1163917LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    if (f[5] <= 6997500LL) {
                        if (f[7] <= 174176719LL) {
                            return 1;
                        } else {
                            if (f[7] <= 189955094LL) {
                                if (f[7] <= 184387281LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[6] <= 7334264832000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                if (f[7] <= 5662310500LL) {
                    if (f[7] <= 109366LL) {
                        if (f[6] <= 5323442LL) {
                            return 0;
                        } else {
                            if (f[7] <= 108863LL) {
                                if (f[6] <= 6306698LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[9] <= 6500LL) {
                            if (f[5] <= 7036500LL) {
                                if (f[16] <= 1167500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[2] <= 7500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 7333000LL) {
                                if (f[5] <= 7329000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    return 1;
                }
            }
        }
    }
}


static __always_inline int eshield_rf_tree_1(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[1] <= 8500LL) {
        if (f[5] <= 1028500LL) {
            if (f[1] <= 3500LL) {
                if (f[0] <= 20500LL) {
                    if (f[9] <= 500LL) {
                        if (f[10] <= 500LL) {
                            if (f[1] <= 500LL) {
                                if (f[5] <= 71500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[18] <= 266000LL) {
                                if (f[0] <= 11500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[16] <= 867000LL) {
                            if (f[6] <= 22064892LL) {
                                if (f[1] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 73750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[18] <= 998000LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[0] <= 52500LL) {
                        return 1;
                    } else {
                        if (f[5] <= 251500LL) {
                            if (f[17] <= 248000LL) {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 108000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[0] <= 53500LL) {
                                if (f[17] <= 441500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[2] <= 1500LL) {
                    if (f[16] <= 88500LL) {
                        if (f[16] <= 86500LL) {
                            if (f[5] <= 69500LL) {
                                if (f[18] <= 19500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    return 0;
                }
            }
        } else {
            if (f[5] <= 6972000LL) {
                if (f[1] <= 3500LL) {
                    if (f[5] <= 2097000LL) {
                        if (f[5] <= 1356000LL) {
                            return 0;
                        } else {
                            if (f[19] <= 20292LL) {
                                if (f[7] <= 3173LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 23500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 1343833LL) {
                            if (f[13] <= 268LL) {
                                if (f[9] <= 1500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 940500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[3] <= 2500LL) {
                                if (f[0] <= 10500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[0] <= 13500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[16] <= 476273LL) {
                        if (f[13] <= 84LL) {
                            return 0;
                        } else {
                            if (f[16] <= 475409LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[18] <= 695500LL) {
                            return 0;
                        } else {
                            if (f[18] <= 696500LL) {
                                return 1;
                            } else {
                                if (f[9] <= 1500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[12] <= 6500LL) {
                    if (f[7] <= 5662310500LL) {
                        if (f[20] <= 500LL) {
                            if (f[18] <= 215500LL) {
                                if (f[7] <= 203003008LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[16] <= 1162917LL) {
                            return 1;
                        } else {
                            if (f[18] <= 213000LL) {
                                if (f[5] <= 6988500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    if (f[3] <= 7500LL) {
                        if (f[16] <= 1005214LL) {
                            if (f[5] <= 7035500LL) {
                                if (f[6] <= 118207820LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[19] <= 20211LL) {
                            if (f[18] <= 43500LL) {
                                if (f[7] <= 15355LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[5] <= 10914000LL) {
                                if (f[13] <= 812LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[5] <= 1024500LL) {
            if (f[5] <= 78500LL) {
                if (f[10] <= 500LL) {
                    if (f[1] <= 28000LL) {
                        return 1;
                    } else {
                        if (f[5] <= 56500LL) {
                            if (f[1] <= 31000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 45000LL) {
                                return 1;
                            } else {
                                if (f[17] <= 70500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[1] <= 15500LL) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            } else {
                if (f[16] <= 327500LL) {
                    if (f[0] <= 201500LL) {
                        if (f[16] <= 272500LL) {
                            if (f[10] <= 500LL) {
                                if (f[18] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[9] <= 500LL) {
                                if (f[19] <= 92500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[19] <= 34000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 326500LL) {
                            if (f[10] <= 500LL) {
                                return 1;
                            } else {
                                if (f[1] <= 28000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[1] <= 25000LL) {
                                if (f[1] <= 21500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    if (f[0] <= 210500LL) {
                        if (f[16] <= 943500LL) {
                            if (f[17] <= 786500LL) {
                                if (f[16] <= 748500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 838500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[1] <= 238500LL) {
                                if (f[5] <= 944500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 239500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 347500LL) {
                            if (f[9] <= 500LL) {
                                if (f[19] <= 287000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 13500LL) {
                                if (f[16] <= 790500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 511500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (f[2] <= 1500LL) {
                return 0;
            } else {
                if (f[5] <= 9671000LL) {
                    if (f[3] <= 2500LL) {
                        if (f[19] <= 32750LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[3] <= 5500LL) {
                            if (f[7] <= 119297LL) {
                                if (f[5] <= 4322500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[5] <= 6304500LL) {
                                if (f[7] <= 76611LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[2] <= 84000LL) {
                        return 1;
                    } else {
                        return 0;
                    }
                }
            }
        }
    }
}


static __always_inline int eshield_rf_tree_2(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[0] <= 20500LL) {
        if (f[3] <= 1500LL) {
            if (f[17] <= 1031500LL) {
                if (f[18] <= 127500LL) {
                    if (f[17] <= 112500LL) {
                        if (f[16] <= 88500LL) {
                            if (f[0] <= 8500LL) {
                                if (f[19] <= 29000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 109500LL) {
                                return 1;
                            } else {
                                if (f[19] <= 24500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 24000LL) {
                            if (f[10] <= 500LL) {
                                if (f[18] <= 123500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[20] <= 500LL) {
                        if (f[1] <= 500LL) {
                            if (f[16] <= 250000LL) {
                                if (f[18] <= 235500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[19] <= 26500LL) {
                                if (f[5] <= 428500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 728500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 667500LL) {
                            return 0;
                        } else {
                            if (f[16] <= 671000LL) {
                                return 0;
                            } else {
                                return 0;
                            }
                        }
                    }
                }
            } else {
                if (f[13] <= 500LL) {
                    if (f[18] <= 1348000LL) {
                        return 0;
                    } else {
                        return 0;
                    }
                } else {
                    if (f[20] <= 500LL) {
                        return 0;
                    } else {
                        if (f[0] <= 14500LL) {
                            if (f[19] <= 91000LL) {
                                if (f[19] <= 84000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[19] <= 28500LL) {
                                return 0;
                            } else {
                                if (f[0] <= 19500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (f[5] <= 222500LL) {
                if (f[19] <= 24500LL) {
                    if (f[17] <= 142500LL) {
                        if (f[9] <= 2500LL) {
                            if (f[7] <= 5343LL) {
                                return 1;
                            } else {
                                if (f[17] <= 109500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[7] <= 0LL) {
                                if (f[3] <= 3500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 41458LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 42500LL) {
                            if (f[17] <= 176500LL) {
                                if (f[5] <= 214500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[6] <= 28971387LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[17] <= 170500LL) {
                                if (f[7] <= 334194LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[6] <= 30055202LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[3] <= 2500LL) {
                        if (f[5] <= 142500LL) {
                            if (f[7] <= 275767LL) {
                                return 0;
                            } else {
                                if (f[7] <= 280431LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[6] <= 7142120LL) {
                            return 0;
                        } else {
                            if (f[5] <= 196000LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    }
                }
            } else {
                if (f[13] <= 160LL) {
                    if (f[3] <= 4500LL) {
                        if (f[7] <= 2289LL) {
                            if (f[17] <= 752000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[18] <= 41000LL) {
                                if (f[3] <= 3500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 44000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[7] <= 20331LL) {
                            if (f[17] <= 130500LL) {
                                if (f[17] <= 111500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 20260LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[16] <= 1003357LL) {
                                if (f[13] <= 14LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[12] <= 7500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[7] <= 161839773LL) {
                        if (f[5] <= 6977000LL) {
                            if (f[0] <= 5500LL) {
                                if (f[13] <= 708LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 54750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[7] <= 262LL) {
                                if (f[18] <= 213500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[3] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 7337934848000LL) {
                            if (f[6] <= 225411576000LL) {
                                if (f[6] <= 225330912000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 1163750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                }
            }
        }
    } else {
        if (f[19] <= 1024500LL) {
            if (f[0] <= 154500LL) {
                if (f[5] <= 1089500LL) {
                    if (f[10] <= 500LL) {
                        if (f[19] <= 250500LL) {
                            if (f[5] <= 306500LL) {
                                if (f[1] <= 1500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 387500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[9] <= 500LL) {
                                if (f[18] <= 316500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[19] <= 388500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[17] <= 319500LL) {
                            if (f[0] <= 105500LL) {
                                if (f[0] <= 104500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[0] <= 106500LL) {
                                if (f[0] <= 44500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[19] <= 230500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                if (f[5] <= 1026500LL) {
                    if (f[16] <= 347500LL) {
                        if (f[17] <= 346500LL) {
                            if (f[10] <= 500LL) {
                                if (f[0] <= 155500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 210500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[17] <= 415500LL) {
                            if (f[18] <= 413500LL) {
                                if (f[18] <= 398500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 186500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 790500LL) {
                                if (f[19] <= 540500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    }
}


static __always_inline int eshield_rf_tree_3(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[1] <= 8500LL) {
        if (f[5] <= 1028500LL) {
            if (f[0] <= 20500LL) {
                if (f[19] <= 89500LL) {
                    if (f[10] <= 500LL) {
                        if (f[0] <= 500LL) {
                            return 1;
                        } else {
                            if (f[1] <= 3500LL) {
                                if (f[19] <= 32500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 84500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 92143LL) {
                            if (f[19] <= 23000LL) {
                                if (f[16] <= 61000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[19] <= 21500LL) {
                                if (f[19] <= 20500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    if (f[1] <= 500LL) {
                        if (f[16] <= 261500LL) {
                            if (f[18] <= 231500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                if (f[18] <= 395500LL) {
                    if (f[19] <= 394500LL) {
                        if (f[18] <= 305500LL) {
                            if (f[18] <= 304500LL) {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 47500LL) {
                            return 1;
                        } else {
                            if (f[1] <= 2000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    if (f[19] <= 814000LL) {
                        return 1;
                    } else {
                        if (f[0] <= 191500LL) {
                            return 1;
                        } else {
                            if (f[17] <= 815500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        } else {
            if (f[3] <= 5500LL) {
                if (f[9] <= 500LL) {
                    if (f[2] <= 1500LL) {
                        if (f[20] <= 500LL) {
                            return 0;
                        } else {
                            if (f[0] <= 14500LL) {
                                if (f[0] <= 9500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 30500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[2] <= 2500LL) {
                            if (f[19] <= 55000LL) {
                                if (f[7] <= 22052LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 56250LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[13] <= 675LL) {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 20875LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[10] <= 500LL) {
                        if (f[5] <= 6123500LL) {
                            if (f[17] <= 1356000LL) {
                                return 0;
                            } else {
                                if (f[16] <= 619208LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[7] <= 292206LL) {
                                if (f[18] <= 696500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[9] <= 1500LL) {
                            return 0;
                        } else {
                            if (f[7] <= 25128LL) {
                                return 1;
                            } else {
                                if (f[19] <= 37375LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[7] <= 168928586LL) {
                    if (f[7] <= 493LL) {
                        if (f[9] <= 2500LL) {
                            return 1;
                        } else {
                            if (f[16] <= 1166750LL) {
                                if (f[6] <= 147332LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[19] <= 32250LL) {
                            if (f[2] <= 8500LL) {
                                if (f[16] <= 1003857LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[3] <= 12500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 5681500LL) {
                                if (f[16] <= 631259LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[5] <= 7005000LL) {
                        if (f[6] <= 7338983424000LL) {
                            if (f[16] <= 1165250LL) {
                                if (f[16] <= 1165083LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 7001500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            }
        }
    } else {
        if (f[13] <= 3LL) {
            if (f[5] <= 1024500LL) {
                if (f[16] <= 272500LL) {
                    if (f[1] <= 34500LL) {
                        if (f[5] <= 248500LL) {
                            if (f[17] <= 78500LL) {
                                if (f[16] <= 77500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 201500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[16] <= 250500LL) {
                                if (f[19] <= 159000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 259500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            if (f[18] <= 74000LL) {
                                if (f[0] <= 9500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 243500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 268500LL) {
                                if (f[5] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 271500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[16] <= 350500LL) {
                        if (f[16] <= 305500LL) {
                            if (f[9] <= 500LL) {
                                if (f[1] <= 15500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[19] <= 34000LL) {
                                if (f[1] <= 15000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 306500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 719500LL) {
                            if (f[10] <= 500LL) {
                                if (f[5] <= 512500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 566500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[9] <= 500LL) {
                                if (f[18] <= 763500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 786500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                return 0;
            }
        } else {
            if (f[2] <= 5500LL) {
                if (f[5] <= 4322500LL) {
                    if (f[13] <= 583LL) {
                        if (f[9] <= 2000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    if (f[1] <= 18500LL) {
                        return 0;
                    } else {
                        if (f[19] <= 32300LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (f[16] <= 461783LL) {
                    if (f[2] <= 11000LL) {
                        if (f[16] <= 459250LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    if (f[16] <= 900643LL) {
                        if (f[2] <= 7500LL) {
                            if (f[5] <= 6094000LL) {
                                return 0;
                            } else {
                                if (f[6] <= 70825934LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                }
            }
        }
    }
}


static __always_inline int eshield_rf_tree_4(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[8] <= 500LL) {
        if (f[1] <= 3500LL) {
            if (f[0] <= 20500LL) {
                if (f[20] <= 500LL) {
                    if (f[0] <= 13500LL) {
                        if (f[18] <= 52000LL) {
                            if (f[17] <= 17500LL) {
                                if (f[17] <= 15500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 20000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[1] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 2500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            return 1;
                        } else {
                            if (f[5] <= 305500LL) {
                                if (f[0] <= 17500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    if (f[6] <= 21691043LL) {
                        if (f[12] <= 1500LL) {
                            if (f[19] <= 26000LL) {
                                if (f[5] <= 1348000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[16] <= 463333LL) {
                                if (f[9] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[7] <= 213702LL) {
                            if (f[6] <= 21817027LL) {
                                return 1;
                            } else {
                                if (f[5] <= 215500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[3] <= 3500LL) {
                                if (f[18] <= 42500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                }
            } else {
                if (f[17] <= 1130500LL) {
                    if (f[17] <= 251500LL) {
                        if (f[19] <= 249500LL) {
                            if (f[16] <= 164500LL) {
                                if (f[0] <= 64500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[17] <= 250500LL) {
                                if (f[0] <= 78500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[0] <= 197500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 395500LL) {
                            if (f[5] <= 394500LL) {
                                if (f[5] <= 305500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 2000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 814000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 816000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            if (f[7] <= 9395LL) {
                if (f[18] <= 1024500LL) {
                    if (f[5] <= 88500LL) {
                        if (f[17] <= 87500LL) {
                            if (f[19] <= 23500LL) {
                                if (f[0] <= 8000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 73500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[1] <= 11500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[18] <= 327500LL) {
                            if (f[0] <= 26500LL) {
                                if (f[9] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 27500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 719500LL) {
                                if (f[18] <= 512500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 160500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        }
    } else {
        if (f[7] <= 149133758LL) {
            if (f[10] <= 500LL) {
                if (f[1] <= 10500LL) {
                    if (f[9] <= 4500LL) {
                        if (f[16] <= 1224700LL) {
                            return 0;
                        } else {
                            if (f[16] <= 1224900LL) {
                                return 1;
                            } else {
                                if (f[3] <= 1500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 189500LL) {
                            if (f[12] <= 26500LL) {
                                if (f[13] <= 118LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[3] <= 27500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[12] <= 6500LL) {
                                if (f[5] <= 6998500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[13] <= 225LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[2] <= 4500LL) {
                        if (f[7] <= 40642111LL) {
                            return 0;
                        } else {
                            if (f[18] <= 666500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                if (f[9] <= 9500LL) {
                    if (f[6] <= 238423250LL) {
                        if (f[16] <= 732125LL) {
                            if (f[19] <= 26825LL) {
                                if (f[2] <= 7500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 148322LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[13] <= 464LL) {
                                if (f[16] <= 734875LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 49803LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[10] <= 1500LL) {
                            if (f[7] <= 347311LL) {
                                if (f[9] <= 500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 2927500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    }
                } else {
                    return 1;
                }
            }
        } else {
            if (f[18] <= 218500LL) {
                if (f[7] <= 189955094LL) {
                    if (f[5] <= 7002000LL) {
                        if (f[5] <= 6984500LL) {
                            if (f[16] <= 1163250LL) {
                                if (f[6] <= 208336192000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 6982500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[18] <= 206500LL) {
                                if (f[18] <= 202500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 212500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[10] <= 1000LL) {
                        if (f[5] <= 6977500LL) {
                            if (f[6] <= 3046281792000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[16] <= 1164583LL) {
                                if (f[6] <= 240158280000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 214181102LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                return 0;
            }
        }
    }
}


static __always_inline int eshield_rf_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])
{
    int votes = 0;
    votes += eshield_rf_tree_0(f);
    votes += eshield_rf_tree_1(f);
    votes += eshield_rf_tree_2(f);
    votes += eshield_rf_tree_3(f);
    votes += eshield_rf_tree_4(f);
    return (votes >= 3) ? 1 : 0;
}

static const __s64 nn_mean_x1000[] = { 95050LL, 94833LL, 1739LL, 1739LL, 0LL, 1173362LL, 8517264406LL, 7031992LL, 183LL, 863LL, 172LL, 0LL, 1739LL, 80LL, 0LL, 1000LL, 719501LL, 743454LL, 678121LL, 411134LL, 145LL };
static const __s64 nn_inv_std_q10[] = { 0LL, 0LL, 0LL, 0LL, 1LL, 0LL, 0LL, 0LL, 2LL, 0LL, 3LL, 1LL, 0LL, 5LL, 1LL, 1LL, 0LL, 0LL, 0LL, 0LL, 3LL };
static const __s64 nn_w0_q10[] = { -36LL, 327LL, 260LL, 103LL, -380LL, -279LL, -279LL, 282LL, 119LL, 66LL, -307LL, 403LL, 156LL, -32LL, -221LL, -72LL, -47LL, -118LL, -74LL, -142LL, 50LL, -401LL, -120LL, -71LL, -17LL, 248LL, -324LL, 79LL, 71LL, -323LL, 157LL, -203LL, -286LL, 398LL, 380LL, 140LL, -198LL, -319LL, 50LL, -36LL, -214LL, -85LL, -301LL, 302LL, -230LL, 157LL, -220LL, -5LL, 59LL, -354LL, 369LL, 179LL, 288LL, 111LL, 103LL, 270LL, -162LL, -233LL, -437LL, -120LL, -25LL, -243LL, 371LL, -75LL, -165LL, 71LL, -512LL, 208LL, -555LL, 383LL, 62LL, -324LL, -395LL, 250LL, 122LL, 69LL, 239LL, -418LL, -81LL, -514LL, 166LL, 124LL, -210LL, -284LL, 7LL, -84LL, 108LL, 53LL, 318LL, -107LL, -211LL, 4LL, 237LL, -28LL, 89LL, -45LL, 2LL, -8LL, -591LL, -270LL, -584LL, 142LL, -254LL, -111LL, 226LL, -140LL, -82LL, 87LL, -134LL, -416LL, -128LL, -483LL, 212LL, 251LL, -2LL, 273LL, 347LL, -180LL, 221LL, -15LL, 263LL, 185LL, -74LL, -411LL, -130LL, -120LL, 121LL, 208LL, -6LL, 0LL, 0LL, 0LL, -1LL, 0LL, 3LL, 0LL, 0LL, 0LL, 0LL, 5LL, 4LL, 0LL, 0LL, 0LL, 0LL, -4LL, 0LL, 0LL, -3LL, 0LL, 2LL, 0LL, -1LL, 0LL, 6LL, 0LL, 0LL, 0LL, 0LL, 0LL, -136LL, 183LL, -87LL, 19LL, -480LL, 221LL, -224LL, -364LL, -354LL, 16LL, 104LL, -431LL, 7LL, -326LL, -13LL, -382LL, 74LL, -107LL, 211LL, -182LL, -17LL, -389LL, 260LL, 259LL, -117LL, 40LL, 210LL, -94LL, 50LL, -121LL, -450LL, 249LL, 252LL, 123LL, -169LL, -139LL, 112LL, 283LL, 228LL, 149LL, 73LL, -439LL, -71LL, 234LL, 116LL, -500LL, -338LL, -121LL, -384LL, -220LL, -9LL, 153LL, 228LL, -184LL, 101LL, -202LL, -104LL, 130LL, 125LL, 186LL, 122LL, -29LL, -417LL, -94LL, -186LL, -146LL, 268LL, -109LL, 227LL, 100LL, 165LL, -42LL, 28LL, -156LL, -48LL, 113LL, -109LL, -489LL, 36LL, -455LL, 264LL, 326LL, 244LL, -69LL, -214LL, 301LL, -95LL, 301LL, 336LL, 203LL, -120LL, -133LL, 255LL, -197LL, -366LL, 36LL, 325LL, 85LL, -217LL, -308LL, -163LL, 338LL, -426LL, -128LL, 219LL, 168LL, 114LL, 48LL, -72LL, -304LL, 166LL, 26LL, 167LL, 299LL, -85LL, -37LL, 155LL, 18LL, 112LL, 191LL, 277LL, -244LL, -58LL, -466LL, 77LL, -284LL, -232LL, -5LL, -178LL, 134LL, -533LL, -263LL, 22LL, -37LL, -325LL, -74LL, 130LL, -167LL, 62LL, -368LL, -265LL, -74LL, 29LL, -52LL, 82LL, 365LL, -57LL, -8LL, 328LL, -104LL, -95LL, -320LL, -260LL, 246LL, 282LL, 59LL, -1LL, -268LL, -312LL, -209LL, -41LL, 168LL, 162LL, -52LL, 379LL, 44LL, 192LL, 120LL, -29LL, -206LL, -120LL, 146LL, -323LL, -487LL, -209LL, -553LL, 151LL, 42LL, -8LL, -337LL, -128LL, -118LL, -222LL, -48LL, -1LL, 175LL, -25LL, -544LL, -2LL, 189LL, -117LL, 268LL, 0LL, 0LL, -3LL, 0LL, -5LL, 0LL, 3LL, 0LL, 0LL, 0LL, 0LL, 0LL, 3LL, 0LL, 4LL, 2LL, 0LL, -3LL, -2LL, -5LL, -2LL, 0LL, -3LL, 0LL, 1LL, -5LL, 0LL, 0LL, -1LL, 0LL, 0LL, 1LL, 148LL, 251LL, -414LL, -222LL, -89LL, 259LL, 212LL, -177LL, -143LL, 223LL, -130LL, 208LL, 299LL, -173LL, 190LL, -74LL, -358LL, 316LL, -90LL, 242LL, 14LL, 308LL, -126LL, -379LL, 331LL, -369LL, -74LL, 168LL, 368LL, -19LL, -7LL, -76LL, -19LL, -98LL, -151LL, 144LL, -39LL, 222LL, -484LL, -155LL, -348LL, 73LL, -73LL, 171LL, -75LL, -426LL, -205LL, 5LL, -53LL, -214LL, -402LL, 123LL, -317LL, 47LL, 129LL, -393LL, -268LL, 164LL, -33LL, -283LL, 246LL, 333LL, 179LL, 135LL, 0LL, -2LL, 0LL, 0LL, 0LL, 2LL, -1LL, 0LL, -6LL, 0LL, -3LL, -1LL, -1LL, 0LL, 0LL, 0LL, 4LL, 0LL, 0LL, 1LL, 0LL, 4LL, -6LL, 5LL, -4LL, 1LL, 0LL, 6LL, -2LL, 0LL, 5LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 2LL, -4LL, 0LL, 4LL, 1LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, -2LL, 5LL, 6LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 2LL, 0LL, 4LL, 0LL, 0LL, 0LL, 232LL, 560LL, -242LL, -295LL, -116LL, 286LL, 402LL, -300LL, 72LL, -303LL, 261LL, 139LL, 172LL, 59LL, -285LL, -208LL, -325LL, 50LL, 93LL, 595LL, 583LL, -175LL, 208LL, 248LL, 509LL, -98LL, -120LL, -210LL, 427LL, 180LL, -188LL, 116LL, 32LL, 237LL, -231LL, 151LL, -48LL, 273LL, 44LL, 141LL, 28LL, -132LL, 194LL, -166LL, -293LL, -298LL, -15LL, 10LL, 86LL, -343LL, -375LL, -87LL, 183LL, -141LL, -69LL, -107LL, 527LL, -87LL, -32LL, 190LL, 44LL, 200LL, 194LL, 297LL, -260LL, 600LL, 144LL, -128LL, 10LL, 435LL, 143LL, -120LL, 133LL, -374LL, -395LL, -344LL, -334LL, -92LL, -396LL, 73LL, -180LL, -267LL, 200LL, 244LL, 308LL, -455LL, -144LL, -388LL, 8LL, -23LL, -359LL, -139LL, -93LL, 75LL, -165LL, -83LL, 32LL, 303LL, -27LL, 140LL, 181LL, -241LL, 63LL, 292LL, -221LL, -254LL, 204LL, 206LL, -295LL, -54LL, -170LL, 19LL, 157LL, -218LL, -40LL, 159LL, -62LL, -338LL, 212LL, 166LL, 74LL, 85LL, -369LL, 16LL, 60LL, -273LL, 20LL, -64LL, -311LL, -83LL, -473LL, -67LL, -531LL, 382LL, -103LL, 19LL, 116LL, 91LL, -292LL, -58LL, 199LL, 15LL, 156LL, -456LL, -261LL, 90LL, -25LL, 112LL, 14LL, 479LL, 63LL, -330LL, -142LL, -342LL, -12LL, -378LL, -199LL, -49LL, -385LL, 231LL };
static const __s64 nn_b0_q20[] = { -319814LL, -298018LL, 206237LL, 377267LL, 15749LL, 3613LL, 521830LL, 431131LL, 304458LL, -50655LL, -290680LL, 241086LL, 250489LL, 205950LL, -9902LL, 83297LL, 450001LL, -123603LL, 6644LL, -76066LL, -223159LL, -28877LL, -281731LL, 247948LL, -239715LL, 247550LL, -226129LL, 186514LL, -26859LL, -203292LL, 26815LL, -269378LL };
static const __s64 nn_w1_q10[] = { -296LL, 378LL, -141LL, 247LL, -237LL, 161LL, 179LL, 150LL, -25LL, -87LL, -117LL, 260LL, 165LL, 307LL, -243LL, 199LL, 644LL, -295LL, -567LL, 516LL, -126LL, 586LL, -390LL, 360LL, 53LL, -275LL, -373LL, 61LL, -16LL, -123LL, 130LL, 502LL, -240LL, 219LL, 249LL, -314LL, 70LL, -307LL, 289LL, -121LL, 103LL, 409LL, 53LL, 123LL, 397LL, 195LL, -358LL, 168LL, -122LL, -90LL, 50LL, 44LL, 163LL, -172LL, 375LL, 120LL, 56LL, -17LL, -95LL, 249LL, -253LL, 131LL, 117LL, 176LL, -84LL, 213LL, -64LL, 158LL, -187LL, -92LL, 303LL, -502LL, 34LL, 417LL, 245LL, 180LL, 253LL, 81LL, -197LL, -161LL, -206LL, 333LL, -79LL, -27LL, -95LL, 372LL, -282LL, 115LL, -27LL, 28LL, -415LL, 207LL, 261LL, -1LL, 188LL, 353LL, 254LL, -251LL, 262LL, 57LL, -10LL, 237LL, 405LL, 279LL, 36LL, 21LL, 466LL, 288LL, -196LL, 342LL, 260LL, 10LL, -6LL, -65LL, 32LL, -260LL, 305LL, -303LL, -20LL, -160LL, 23LL, 463LL, 19LL, -31LL, 272LL, 43LL, -263LL, -148LL, -199LL, -160LL, 208LL, 15LL, 255LL, 4LL, 245LL, 91LL, -354LL, 149LL, -183LL, 291LL, -216LL, -68LL, -220LL, 407LL, 122LL, 190LL, -582LL, 295LL, -332LL, 419LL, -329LL, -223LL, -361LL, -161LL, -206LL, -448LL, 2LL, -131LL, 121LL, 48LL, -21LL, 60LL, -271LL, -201LL, 210LL, 365LL, -109LL, -79LL, 44LL, -78LL, -365LL, -295LL, 86LL, 85LL, -309LL, -155LL, -192LL, 151LL, -205LL, -274LL, 262LL, -190LL, 172LL, -271LL, -221LL, -73LL, 233LL, 306LL, 286LL, -29LL, 98LL, -257LL, -80LL, 391LL, -336LL, -201LL, -316LL, -233LL, -158LL, 23LL, -122LL, 199LL, 106LL, -242LL, -202LL, -66LL, 166LL, -105LL, 17LL, 74LL, 336LL, -148LL, -85LL, 328LL, 319LL, -397LL, 38LL, 93LL, 353LL, 277LL, 60LL, -204LL, -155LL, -56LL, 189LL, -85LL, -344LL, 335LL, 260LL, 130LL, -224LL, -187LL, 36LL, 208LL, -503LL, -44LL, -328LL, -23LL, 190LL, 313LL, -455LL, -272LL, 65LL, 35LL, 430LL, -151LL, 281LL, -171LL, -267LL, 506LL, 144LL, 74LL, 187LL, -226LL, -430LL, -39LL, -314LL, 137LL, 146LL, -137LL, -133LL, -116LL, 295LL, -363LL, 97LL, 5LL, 280LL, 329LL, 236LL, -206LL, -333LL, -195LL, 139LL, -247LL, -22LL, 142LL, -200LL, 284LL, -332LL, -286LL, -1LL, -89LL, -1LL, -130LL, -300LL, 174LL, 284LL, 204LL, -119LL, 111LL, -15LL, -291LL, 302LL, -226LL, 349LL, -111LL, 20LL, 199LL, 295LL, 174LL, 227LL, 118LL, 132LL, 244LL, 88LL, 70LL, -353LL, 551LL, 162LL, -98LL, 82LL, 424LL, -260LL, 32LL, 211LL, -511LL, 11LL, -327LL, 441LL, 491LL, 642LL, -152LL, 37LL, 568LL, -296LL, 536LL, -372LL, 186LL, -25LL, -289LL, -324LL, 4LL, -239LL, 63LL, -107LL, 0LL, 225LL, 329LL, -273LL, 248LL, 162LL, 233LL, -242LL, -265LL, 222LL, -473LL, 87LL, -113LL, 168LL, 99LL, 474LL, -2LL, 192LL, -66LL, -31LL, 93LL, 231LL, 346LL, 155LL, -34LL, -89LL, 141LL, -239LL, -317LL, -148LL, -172LL, -135LL, -181LL, -346LL, -322LL, 571LL, -179LL, -20LL, 61LL, -133LL, 236LL, 22LL, -123LL, 15LL, 341LL, 389LL, 57LL, -13LL, -344LL, 477LL, -183LL, 158LL, 224LL, -61LL, 143LL, -309LL, 129LL, -30LL, -332LL, 89LL, -234LL, -480LL, 252LL, 382LL, 412LL, 350LL, -236LL, 110LL, 168LL, 200LL, -223LL, 324LL, -342LL, 15LL, 179LL, 159LL, 120LL, -186LL, 305LL, -154LL, -306LL, 387LL, 414LL, 308LL, 316LL, 15LL, 152LL, -223LL, -20LL, -60LL, -260LL, 5LL, -113LL, -468LL, -262LL, 214LL, -230LL, 148LL, 62LL, 360LL, -106LL, 375LL, -214LL, 298LL, -135LL, -45LL, 451LL, 406LL, 252LL, 442LL, 378LL, 38LL, 68LL, 193LL, 155LL, 9LL, 238LL, -332LL, 338LL, 221LL, -193LL, 186LL, -347LL, -164LL, 96LL, -326LL, 172LL, 297LL, 61LL, -157LL, -140LL, 71LL, 376LL, 58LL, -111LL, 242LL, 76LL, 197LL, -266LL, 369LL, -29LL, 339LL, -177LL, 146LL, 357LL, -436LL, 478LL, 274LL, -328LL, -155LL, 101LL, -277LL, -51LL, 70LL, 126LL, -269LL, 264LL, 324LL, 319LL, 144LL, -379LL, 171LL, -320LL, -540LL, -112LL, -50LL, 220LL, 144LL, -7LL, -165LL, 321LL, 6LL, -78LL, -271LL, 180LL, 171LL, -171LL };
static const __s64 nn_b1_q20[] = { -299786LL, 187569LL, 443326LL, -271273LL, 450995LL, -224905LL, 64134LL, 242265LL, -63508LL, 288026LL, 75075LL, -61194LL, 493095LL, 52113LL, 230160LL, -314517LL };
static const __s64 nn_w2_q10[] = { -662LL, -677LL, 647LL, -389LL, 569LL, -125LL, 778LL, -438LL, 393LL, 552LL, 503LL, 476LL, 500LL, 121LL, -571LL, -706LL };
static const __s64 nn_b2_q20 = 641342LL;

static __always_inline int eshield_nn_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT],
                                                 struct eshield_nn_scratch *sc)
{
    for (int i = 0; i < 21; i++)
        sc->x[i] = ((f[i] - nn_mean_x1000[i]) * nn_inv_std_q10[i]);

    for (int j = 0; j < 32; j++) {
        __s64 acc = nn_b0_q20[j];
        for (int i = 0; i < 21; i++)
            acc += (sc->x[i] * nn_w0_q10[i * 32 + j]) >> 10;
        sc->h1[j] = acc > 0 ? (acc >> 10) : 0;
    }

    for (int k = 0; k < 16; k++) {
        __s64 acc = nn_b1_q20[k];
        for (int j = 0; j < 32; j++)
            acc += sc->h1[j] * nn_w1_q10[j * 16 + k];
        sc->h2[k] = acc > 0 ? (acc >> 10) : 0;
    }

    __s64 out = nn_b2_q20;
    for (int k = 0; k < 16; k++)
        out += sc->h2[k] * nn_w2_q10[k];
    return out > 0 ? 1 : 0;
}

#endif /* ESHIELD_ML_MODELS_H */

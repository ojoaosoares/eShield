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
    if (f[7] <= 50117852LL) {
        if (f[12] <= 36000LL) {
            if (f[0] <= 16232LL) {
                if (f[5] <= 78002472LL) {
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
        return 1;
    }
}

static __always_inline int eshield_rf_tree_0(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[5] <= 1024500LL) {
        if (f[19] <= 32500LL) {
            if (f[1] <= 3500LL) {
                if (f[0] <= 20500LL) {
                    if (f[17] <= 169500LL) {
                        if (f[19] <= 8500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 130000LL) {
                                if (f[5] <= 154000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 147500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            if (f[18] <= 263500LL) {
                                if (f[0] <= 9000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 2500LL) {
                                if (f[16] <= 294000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 76026LL) {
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
                if (f[17] <= 79000LL) {
                    if (f[1] <= 10000LL) {
                        if (f[18] <= 15000LL) {
                            return 1;
                        } else {
                            if (f[5] <= 77500LL) {
                                if (f[19] <= 15500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[1] <= 13500LL) {
                        return 1;
                    } else {
                        if (f[9] <= 500LL) {
                            return 1;
                        } else {
                            if (f[19] <= 26500LL) {
                                if (f[0] <= 3500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        } else {
            if (f[1] <= 1500LL) {
                if (f[0] <= 4000LL) {
                    if (f[19] <= 247500LL) {
                        if (f[18] <= 159500LL) {
                            if (f[19] <= 73500LL) {
                                return 0;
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
                    if (f[5] <= 305500LL) {
                        if (f[1] <= 500LL) {
                            if (f[18] <= 304000LL) {
                                if (f[17] <= 165000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 214500LL) {
                                if (f[5] <= 247000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 246500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 394500LL) {
                            return 1;
                        } else {
                            if (f[19] <= 396000LL) {
                                if (f[0] <= 75000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 813500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[0] <= 3500LL) {
                    if (f[18] <= 92500LL) {
                        if (f[1] <= 9000LL) {
                            if (f[17] <= 83500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 2500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 689500LL) {
                                return 1;
                            } else {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[9] <= 500LL) {
                        if (f[1] <= 57500LL) {
                            if (f[10] <= 500LL) {
                                if (f[1] <= 12500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 85000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 727500LL) {
                                if (f[5] <= 250500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 730500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 33500LL) {
                            if (f[17] <= 244500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 4500LL) {
                                if (f[5] <= 256500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 306500LL) {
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
        if (f[14] <= 969LL) {
            if (f[8] <= 42500LL) {
                if (f[6] <= 204802296000LL) {
                    if (f[2] <= 9500LL) {
                        if (f[5] <= 6973500LL) {
                            if (f[5] <= 1348000LL) {
                                return 0;
                            } else {
                                if (f[10] <= 500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 2488930LL) {
                                if (f[0] <= 6000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 153920852LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 42500LL) {
                            if (f[9] <= 71500LL) {
                                if (f[7] <= 15624LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[2] <= 78000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[5] <= 6976500LL) {
                        return 0;
                    } else {
                        if (f[7] <= 189955094LL) {
                            if (f[6] <= 204860952000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 203000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 7337934848000LL) {
                                if (f[5] <= 6977500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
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


static __always_inline int eshield_rf_tree_1(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[17] <= 1024500LL) {
        if (f[20] <= 500LL) {
            if (f[2] <= 69000LL) {
                if (f[12] <= 1500LL) {
                    if (f[1] <= 500LL) {
                        if (f[18] <= 53500LL) {
                            if (f[9] <= 500LL) {
                                return 0;
                            } else {
                                if (f[5] <= 49000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 305500LL) {
                                if (f[5] <= 304500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 814000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 92500LL) {
                            if (f[0] <= 20000LL) {
                                if (f[5] <= 87500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[16] <= 272500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 319500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[9] <= 3500LL) {
                        if (f[1] <= 4000LL) {
                            if (f[7] <= 0LL) {
                                return 1;
                            } else {
                                return 0;
                            }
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
        } else {
            if (f[7] <= 201511LL) {
                if (f[17] <= 169500LL) {
                    if (f[16] <= 75550LL) {
                        if (f[18] <= 43500LL) {
                            if (f[9] <= 3500LL) {
                                if (f[7] <= 152981LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[17] <= 112500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[12] <= 12500LL) {
                                return 0;
                            } else {
                                if (f[5] <= 798000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 102000LL) {
                            if (f[0] <= 14000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[5] <= 113500LL) {
                                if (f[16] <= 111500LL) {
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
                    if (f[9] <= 1500LL) {
                        if (f[5] <= 521500LL) {
                            if (f[5] <= 519000LL) {
                                return 0;
                            } else {
                                return 1;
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
                    } else {
                        if (f[6] <= 14188438LL) {
                            if (f[7] <= 28965LL) {
                                if (f[9] <= 3500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 6500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[17] <= 170500LL) {
                                if (f[7] <= 158578LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 218500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[17] <= 168500LL) {
                    if (f[17] <= 108500LL) {
                        if (f[12] <= 3500LL) {
                            if (f[0] <= 14000LL) {
                                if (f[9] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[16] <= 58739LL) {
                            return 0;
                        } else {
                            if (f[16] <= 58830LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[18] <= 42500LL) {
                        if (f[3] <= 2500LL) {
                            if (f[7] <= 533843LL) {
                                if (f[5] <= 217500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[7] <= 335387LL) {
                                if (f[9] <= 4500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[5] <= 215500LL) {
                            if (f[6] <= 37479393LL) {
                                if (f[7] <= 344593LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 381865LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[0] <= 14000LL) {
                                if (f[3] <= 2500LL) {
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
            }
        }
    } else {
        if (f[1] <= 2500LL) {
            if (f[16] <= 1218500LL) {
                if (f[0] <= 28500LL) {
                    return 1;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            if (f[8] <= 42500LL) {
                if (f[16] <= 1162417LL) {
                    if (f[9] <= 1500LL) {
                        if (f[19] <= 55500LL) {
                            return 0;
                        } else {
                            if (f[10] <= 2500LL) {
                                return 0;
                            } else {
                                if (f[6] <= 459399531LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 2500LL) {
                            if (f[17] <= 1294500LL) {
                                return 0;
                            } else {
                                if (f[18] <= 42500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[3] <= 26500LL) {
                                if (f[3] <= 7500LL) {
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
                        }
                    }
                } else {
                    if (f[2] <= 5500LL) {
                        if (f[13] <= 417LL) {
                            if (f[0] <= 8500LL) {
                                if (f[16] <= 1356625LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[1] <= 4000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[10] <= 1500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 7337934848000LL) {
                            if (f[8] <= 1500LL) {
                                if (f[9] <= 5500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[8] <= 2500LL) {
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
            } else {
                return 1;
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
                            if (f[0] <= 9500LL) {
                                if (f[19] <= 26000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 92500LL) {
                                if (f[19] <= 91500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 23500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 119500LL) {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[1] <= 3500LL) {
                        if (f[18] <= 869000LL) {
                            if (f[0] <= 7500LL) {
                                if (f[17] <= 242500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 1012500LL) {
                                return 1;
                            } else {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[0] <= 8500LL) {
                            if (f[0] <= 6500LL) {
                                if (f[1] <= 23500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 728500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[0] <= 19500LL) {
                                return 1;
                            } else {
                                if (f[17] <= 351000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[20] <= 500LL) {
                    return 0;
                } else {
                    if (f[0] <= 19500LL) {
                        if (f[13] <= 500LL) {
                            if (f[5] <= 1348000LL) {
                                return 0;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 17500LL) {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[19] <= 68500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    }
                }
            }
        } else {
            if (f[1] <= 2500LL) {
                if (f[16] <= 56000LL) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (f[6] <= 273415456000LL) {
                    if (f[5] <= 62026500LL) {
                        if (f[7] <= 149133758LL) {
                            if (f[12] <= 2500LL) {
                                if (f[6] <= 9300252LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[6] <= 115907LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[18] <= 208500LL) {
                                if (f[18] <= 203500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 20183LL) {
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
                    if (f[7] <= 2572578812LL) {
                        return 1;
                    } else {
                        if (f[3] <= 5000LL) {
                            return 0;
                        } else {
                            if (f[6] <= 7338983424000LL) {
                                if (f[7] <= 5662310500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[18] <= 1024500LL) {
            if (f[10] <= 500LL) {
                if (f[5] <= 272500LL) {
                    if (f[17] <= 248500LL) {
                        if (f[19] <= 201500LL) {
                            if (f[19] <= 200500LL) {
                                if (f[1] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[9] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[17] <= 243500LL) {
                                return 1;
                            } else {
                                if (f[1] <= 111500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            if (f[16] <= 250500LL) {
                                if (f[16] <= 249500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 214000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 249500LL) {
                                if (f[0] <= 86500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 268500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[18] <= 728500LL) {
                        if (f[16] <= 327500LL) {
                            if (f[19] <= 326500LL) {
                                if (f[17] <= 293500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 25500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 540500LL) {
                                if (f[18] <= 539500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 590500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 730500LL) {
                            if (f[0] <= 22500LL) {
                                if (f[17] <= 729500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 729500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[16] <= 816000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 768500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[18] <= 319500LL) {
                    if (f[17] <= 318500LL) {
                        if (f[17] <= 304500LL) {
                            if (f[1] <= 32500LL) {
                                if (f[18] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[18] <= 309000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 222000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[1] <= 56000LL) {
                            if (f[19] <= 247000LL) {
                                if (f[1] <= 39000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[1] <= 46500LL) {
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
                    if (f[17] <= 347500LL) {
                        if (f[17] <= 346500LL) {
                            return 1;
                        } else {
                            if (f[0] <= 194000LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[0] <= 238500LL) {
                            if (f[16] <= 839500LL) {
                                if (f[17] <= 838500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[16] <= 621000LL) {
                                if (f[5] <= 619500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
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
    }
}


static __always_inline int eshield_rf_tree_3(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[17] <= 1024500LL) {
        if (f[17] <= 177500LL) {
            if (f[7] <= 7714388LL) {
                if (f[19] <= 34500LL) {
                    if (f[1] <= 4500LL) {
                        if (f[16] <= 73125LL) {
                            if (f[17] <= 172500LL) {
                                if (f[19] <= 9500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 18500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[1] <= 2500LL) {
                                return 1;
                            } else {
                                if (f[7] <= 124510LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 89500LL) {
                            if (f[5] <= 15000LL) {
                                return 1;
                            } else {
                                if (f[5] <= 77500LL) {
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
                    if (f[17] <= 92500LL) {
                        if (f[19] <= 87500LL) {
                            if (f[16] <= 73500LL) {
                                if (f[18] <= 72500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[0] <= 3500LL) {
                                if (f[19] <= 89500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[18] <= 125500LL) {
                            return 1;
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[5] <= 165000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 126500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        } else {
            if (f[9] <= 1500LL) {
                if (f[19] <= 21500LL) {
                    if (f[2] <= 32500LL) {
                        if (f[20] <= 500LL) {
                            if (f[10] <= 500LL) {
                                return 1;
                            } else {
                                if (f[0] <= 9500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[0] <= 8500LL) {
                        if (f[0] <= 6500LL) {
                            if (f[1] <= 500LL) {
                                if (f[18] <= 317500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[19] <= 26500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[0] <= 7500LL) {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 328000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 272500LL) {
                            if (f[10] <= 500LL) {
                                if (f[17] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 32500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 102500LL) {
                                if (f[17] <= 319500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 350500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[2] <= 3500LL) {
                    if (f[6] <= 1619285LL) {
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
        if (f[6] <= 251051392000LL) {
            if (f[11] <= 62000LL) {
                if (f[13] <= 161LL) {
                    if (f[2] <= 72500LL) {
                        if (f[11] <= 27000LL) {
                            if (f[18] <= 42500LL) {
                                if (f[19] <= 20007LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[12] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[2] <= 78000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[5] <= 62026500LL) {
                        if (f[13] <= 169LL) {
                            if (f[17] <= 1278500LL) {
                                return 0;
                            } else {
                                if (f[7] <= 86375105LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[7] <= 185210LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 734875LL) {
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
                return 1;
            }
        } else {
            if (f[2] <= 35000LL) {
                if (f[18] <= 192500LL) {
                    return 1;
                } else {
                    if (f[9] <= 4000LL) {
                        return 0;
                    } else {
                        if (f[7] <= 2816175656LL) {
                            if (f[5] <= 6985500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[16] <= 1166333LL) {
                                if (f[7] <= 5662310500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 217500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        }
    }
}


static __always_inline int eshield_rf_tree_4(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[5] <= 1024500LL) {
        if (f[19] <= 32500LL) {
            if (f[20] <= 500LL) {
                if (f[17] <= 80000LL) {
                    if (f[12] <= 1500LL) {
                        if (f[19] <= 26500LL) {
                            if (f[0] <= 15500LL) {
                                if (f[19] <= 8500LL) {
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
                    } else {
                        return 0;
                    }
                } else {
                    if (f[17] <= 250000LL) {
                        if (f[17] <= 248000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[17] <= 426000LL) {
                            if (f[18] <= 418500LL) {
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
                if (f[3] <= 3500LL) {
                    if (f[6] <= 12468636LL) {
                        if (f[5] <= 192500LL) {
                            if (f[18] <= 43500LL) {
                                if (f[12] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[17] <= 102000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[16] <= 111250LL) {
                                if (f[5] <= 229000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 787LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 12493790LL) {
                            return 1;
                        } else {
                            if (f[0] <= 12500LL) {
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
                } else {
                    if (f[0] <= 12500LL) {
                        if (f[18] <= 41000LL) {
                            if (f[3] <= 5500LL) {
                                if (f[6] <= 20438954LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 48056LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[6] <= 649071LL) {
                            if (f[5] <= 728500LL) {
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
        } else {
            if (f[5] <= 92500LL) {
                if (f[16] <= 87500LL) {
                    if (f[10] <= 500LL) {
                        if (f[9] <= 500LL) {
                            if (f[19] <= 73500LL) {
                                if (f[16] <= 72500LL) {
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
                    } else {
                        if (f[0] <= 16000LL) {
                            if (f[17] <= 84500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[0] <= 3500LL) {
                        if (f[1] <= 19500LL) {
                            if (f[16] <= 89000LL) {
                                return 0;
                            } else {
                                if (f[1] <= 4500LL) {
                                    return 1;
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
            } else {
                if (f[18] <= 327500LL) {
                    if (f[1] <= 500LL) {
                        if (f[5] <= 165000LL) {
                            if (f[17] <= 142000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 163500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 240500LL) {
                                return 1;
                            } else {
                                if (f[18] <= 243000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 326500LL) {
                            if (f[0] <= 31500LL) {
                                if (f[19] <= 250500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 269500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 41500LL) {
                                return 0;
                            } else {
                                if (f[1] <= 25000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[1] <= 1500LL) {
                        if (f[10] <= 500LL) {
                            if (f[16] <= 395500LL) {
                                if (f[16] <= 394500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 814500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 350500LL) {
                            if (f[19] <= 349500LL) {
                                if (f[16] <= 336500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 21500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 727500LL) {
                                if (f[17] <= 965500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 730500LL) {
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
        if (f[19] <= 17500LL) {
            if (f[6] <= 26085242000LL) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (f[7] <= 215220648LL) {
                if (f[8] <= 42500LL) {
                    if (f[7] <= 154155484LL) {
                        if (f[16] <= 1162417LL) {
                            if (f[18] <= 52500LL) {
                                if (f[19] <= 52179LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 19000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 6880000LL) {
                                if (f[19] <= 62750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 1166417LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 1165583LL) {
                            if (f[18] <= 207500LL) {
                                if (f[18] <= 196500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 190693961LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 248708008000LL) {
                                if (f[7] <= 176604445LL) {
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
                    return 1;
                }
            } else {
                if (f[12] <= 35000LL) {
                    if (f[5] <= 6200000LL) {
                        return 0;
                    } else {
                        if (f[18] <= 192500LL) {
                            return 1;
                        } else {
                            if (f[7] <= 229829672LL) {
                                return 1;
                            } else {
                                if (f[16] <= 1163750LL) {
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

static const __s64 nn_mean_x1000[] = { 12995LL, 7994LL, 64000LL, 64000LL, 0LL, 42171090LL, 574838301570LL, 104938292LL, 27384LL, 0LL, 0LL, 36616LL, 27384LL, 427875LL, 572125LL, 427875LL, 5271386LL, 790708LL, 527139LL, 60000LL, 514LL };
static const __s64 nn_std_x1000[] = { 3093LL, 4611LL, 1LL, 1LL, 1LL, 21645308LL, 749656500674LL, 111747442LL, 22815LL, 1LL, 1LL, 22815LL, 22815LL, 356482LL, 356482LL, 356482LL, 2705663LL, 405850LL, 270566LL, 1LL, 500LL };
static const __s64 nn_w0_q10[] = { -24LL, 887LL, -269LL, 55LL, -313LL, -123LL, -171LL, 1597LL, -190LL, 114LL, -80LL, 412LL, 34LL, -624LL, -27LL, -21LL, -281LL, -5LL, 8LL, -308LL, 54LL, -12LL, -205LL, -207LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, -135LL, -17LL, 226LL, -153LL, -393LL, -37LL, -237LL, -225LL, -340LL, 493LL, 232LL, -300LL, -203LL, 807LL, 1174LL, 464LL, -296LL, -1076LL, 56LL, -149LL, 847LL, 496LL, -1518LL, -1766LL, 72LL, 413LL, 1489LL, 442LL, -273LL, -816LL, -138LL, 791LL, 952LL, 654LL, -1343LL, -1461LL, 226LL, -150LL, -784LL, 126LL, -532LL, -82LL, 100LL, 128LL, 210LL, -281LL, -357LL, -117LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, -538LL, -55LL, 757LL, -623LL, 139LL, 379LL, -381LL, 292LL, 550LL, -155LL, 276LL, 166LL, 18LL, -491LL, -274LL, 471LL, -514LL, -395LL, 619LL, -107LL, -456LL, -71LL, 146LL, -565LL, 356LL, 142LL, -599LL, 668LL, -238LL, -86LL, 379LL, 152LL, -504LL, 231LL, -435LL, -614LL, -607LL, 166LL, 525LL, -891LL, 133LL, -38LL, -135LL, -405LL, 313LL, -37LL, 660LL, 24LL, 67LL, -424LL, 1LL, 798LL, -334LL, -62LL, 539LL, 168LL, -120LL, -287LL, -633LL, 7LL, 312LL, 298LL, -202LL, -160LL, -5LL, 272LL, 415LL, -244LL, 156LL, -296LL, -301LL, 311LL, 55LL, -246LL, -409LL, 114LL, -634LL, -371LL, 119LL, -321LL, 164LL, -173LL, 180LL, -266LL, -190LL, 397LL, 69LL, 276LL, -64LL, -15LL, -278LL, -604LL, -173LL, -156LL, 407LL, -130LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 101LL, 404LL, -62LL, -358LL, -263LL, 428LL, 12LL, 597LL, 61LL, 37LL, 88LL, 278LL };
static const __s64 nn_b0_q20[] = { 105917LL, 282391LL, 921834LL, 588745LL, 524367LL, 356169LL, -6094LL, -132485LL, 810914LL, 1046132LL, -56016LL, 333514LL };
static const __s64 nn_w1_q10[] = { 585LL, 1023LL, 1581LL, 800LL, -384LL, -898LL, 792LL, 1338LL, 1440LL, 1501LL, -929LL, -1058LL };
static const __s64 nn_b1_q20 = 310048LL;

static __always_inline int eshield_nn_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT],
                                                 struct eshield_nn_scratch *sc)
{
    for (int i = 0; i < 21; i++) {
        __s64 diff = f[i] - nn_mean_x1000[i];
        __u64 adiff = diff < 0 ? (__u64)(-diff) : (__u64)diff;
        __u64 q = (adiff << 10) / (__u64)nn_std_x1000[i];
        sc->x[i] = diff < 0 ? -(__s64)q : (__s64)q;
    }

    __s64 out = nn_b1_q20;
    for (int j = 0; j < 12; j++) {
        __s64 acc = nn_b0_q20[j];
        for (int i = 0; i < 21; i++)
            acc += sc->x[i] * nn_w0_q10[i * 12 + j];
        __s64 h = acc > 0 ? (acc >> 10) : 0;
        out += h * nn_w1_q10[j];
    }
    return out > 0 ? 1 : 0;
}

#endif /* ESHIELD_ML_MODELS_H */

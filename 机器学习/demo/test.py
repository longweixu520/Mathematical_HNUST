import numpy as np
from sklearn.cluster import DBSCAN
from sklearn.preprocessing import StandardScaler
from sklearn.datasets import load_wine
from sklearn.decomposition import PCA
from sklearn.metrics import adjusted_rand_score, normalized_mutual_info_score, confusion_matrix
from scipy.optimize import linear_sum_assignment
import matplotlib.pyplot as plt

# 加载数据
wine = load_wine()
X = wine.data
y_true = wine.target
feature_names = wine.feature_names
target_names = wine.target_names

# 标准化
scaler = StandardScaler()
X_scaled = scaler.fit_transform(X)

from sklearn.neighbors import NearestNeighbors

# 计算 k-distance
k = 5
neigh = NearestNeighbors(n_neighbors=k)
neigh.fit(X_scaled)
distances, _ = neigh.kneighbors(X_scaled)
distances = np.sort(distances[:, k-1], axis=0)

plt.figure(figsize=(8, 5))
plt.plot(distances)
plt.xlabel("Sample index")
plt.ylabel(f"{k}-th nearest neighbor distance")
plt.title("K-distance Graph (for selecting eps)")
plt.grid(True)
plt.show()
from sklearn.cluster import DBSCAN

# DBSCAN 聚类
dbscan = DBSCAN(eps=2.2, min_samples=5)
y_pred_db = dbscan.fit_predict(X_scaled)

# 查看 DBSCAN 结果（可能包含噪声点 -1）
n_clusters = len(set(y_pred_db)) - (1 if -1 in y_pred_db else 0)
n_noise = list(y_pred_db).count(-1)

print("=" * 60)
print("DBSCAN 聚类信息")
print("=" * 60)
print(f"发现簇数: {n_clusters}")
print(f"噪声点: {n_noise} ({n_noise/len(y_pred_db)*100:.1f}%)")
print(f"原始标签分布: {np.bincount(y_pred_db[y_pred_db != -1] + 1)}")  # +1 避免 -1 索引问题
print()

# 处理噪声点：噪声点不参与对齐，单独标记
has_noise = -1 in y_pred_db

# 只对非噪声点进行匈牙利算法对齐
if has_noise:
    mask = y_pred_db != -1
    y_pred_valid = y_pred_db[mask]
    y_true_valid = y_true[mask]
else:
    y_pred_valid = y_pred_db
    y_true_valid = y_true

# 匈牙利算法对齐标签（仅对有效簇）
cm = confusion_matrix(y_true_valid, y_pred_valid)
row_ind, col_ind = linear_sum_assignment(-cm)
mapping = dict(zip(col_ind, row_ind))

print(f"最优映射 (聚类标签 → 真实标签): {mapping}")

# 创建对齐后的标签
y_pred_aligned = np.copy(y_pred_db)
for old_label, new_label in mapping.items():
    y_pred_aligned[y_pred_db == old_label] = new_label

# 噪声点保持 -1（如果存在）
if has_noise:
    y_pred_aligned[y_pred_db == -1] = -1

# 性能评估（排除噪声点）
if has_noise:
    mask_eval = y_pred_aligned != -1
    ari_db = adjusted_rand_score(y_true[mask_eval], y_pred_aligned[mask_eval])
    nmi_db = normalized_mutual_info_score(y_true[mask_eval], y_pred_aligned[mask_eval])
else:
    ari_db = adjusted_rand_score(y_true, y_pred_aligned)
    nmi_db = normalized_mutual_info_score(y_true, y_pred_aligned)

print("=" * 60)
print("DBSCAN 聚类效果评估")
print("=" * 60)
print(f"调整兰德指数 (ARI): {ari_db:.4f}")
print(f"标准化互信息 (NMI): {nmi_db:.4f}")
print()

# 混淆矩阵（对齐后）
cm_aligned = confusion_matrix(y_true, y_pred_aligned)

print("=" * 60)
print("混淆矩阵 (行=真实类别, 列=聚类标签)")
print("=" * 60)
print("          Cluster0  Cluster1  Cluster2  Noise(-1)")
for i in range(3):
    row = f"Class_{i}      "
    for j in range(3):
        row += f"{cm_aligned[i, j]:3d}      "
    if has_noise:
        noise_count = np.sum((y_true == i) & (y_pred_aligned == -1))
        row += f"{noise_count:3d}"
    print(row)
print()

# 类别对应分析
print("=" * 60)
print("类别对应分析")
print("=" * 60)
for i in range(3):
    if i < cm_aligned.shape[1]:
        max_j = np.argmax(cm_aligned[i, :3])  # 只看前3列
        print(f"真实类别 Class_{i} 主要对应 聚类标签 Cluster_{max_j} ({cm_aligned[i, max_j]}个样本)")
    else:
        print(f"真实类别 Class_{i} 主要被分为噪声")
print()

# PCA降维可视化
pca = PCA(n_components=2)
X_pca = pca.fit_transform(X_scaled)

fig, axes = plt.subplots(1, 2, figsize=(14, 6))

# 左图：真实标签
scatter1 = axes[0].scatter(X_pca[:, 0], X_pca[:, 1], 
                           c=y_true, cmap='coolwarm', s=60, alpha=0.7)
axes[0].set_title('True Labels (0,1,2)', fontsize=14)
axes[0].set_xlabel('First Principal Component')
axes[0].set_ylabel('Second Principal Component')
cbar1 = plt.colorbar(scatter1, ax=axes[0], ticks=[0, 1, 2])
cbar1.set_label('True Class (0,1,2)')

# 右图：DBSCAN聚类结果（对齐后）
# 噪声点用灰色显示
colors = y_pred_aligned.astype(float)
if has_noise:
    colors[colors == -1] = np.nan  # 噪声点设为nan，用特殊颜色

scatter2 = axes[1].scatter(X_pca[:, 0], X_pca[:, 1], 
                           c=colors, cmap='coolwarm', s=60, alpha=0.7, vmin=0, vmax=2)

# 单独画噪声点
if has_noise:
    noise_mask = y_pred_aligned == -1
    axes[1].scatter(X_pca[noise_mask, 0], X_pca[noise_mask, 1],
                    c='gray', marker='x', s=50, label='Noise', alpha=0.5)

axes[1].set_title(f'DBSCAN Clustering (ARI={ari_db:.3f})', fontsize=14)
axes[1].set_xlabel('First Principal Component')
axes[1].set_ylabel('Second Principal Component')
cbar2 = plt.colorbar(scatter2, ax=axes[1], ticks=[0, 1, 2])
cbar2.set_label('Cluster Label (0,1,2)')
if has_noise:
    axes[1].legend()

plt.tight_layout()
plt.show()
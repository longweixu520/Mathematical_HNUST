import numpy as np
from sklearn.cluster import AgglomerativeClustering
from sklearn.preprocessing import StandardScaler
from sklearn.datasets import load_wine
from sklearn.decomposition import PCA
from sklearn.metrics import adjusted_rand_score, normalized_mutual_info_score, confusion_matrix
from scipy.cluster.hierarchy import dendrogram, linkage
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

# 层次聚类（Ward法，最优簇数3）
hierarchical = AgglomerativeClustering(n_clusters=3, linkage='ward')
y_pred_hier = hierarchical.fit_predict(X_scaled)

# 性能评估
ari_hier = adjusted_rand_score(y_true, y_pred_hier)
nmi_hier = normalized_mutual_info_score(y_true, y_pred_hier)

print("=" * 60)
print("层次聚类效果评估")
print("=" * 60)
print(f"调整兰德指数 (ARI): {ari_hier:.4f}")
print(f"标准化互信息 (NMI): {nmi_hier:.4f}")
print(f"簇分布: {np.bincount(y_pred_hier)}")
print()

# 混淆矩阵（真实类别 0,1,2 对应 聚类标签 0,1,2）
cm = confusion_matrix(y_true, y_pred_hier)

print("=" * 60)
print("混淆矩阵 (行=真实类别, 列=聚类标签)")
print("=" * 60)
print("          Cluster0  Cluster1  Cluster2")
for i in range(3):
    print(f"Class_{i}      {cm[i, 0]:3d}      {cm[i, 1]:3d}      {cm[i, 2]:3d}")
print()

# 对应关系分析
print("=" * 60)
print("类别对应分析")
print("=" * 60)
for i in range(3):
    max_j = np.argmax(cm[i])
    print(f"真实类别 Class_{i} 主要对应 聚类标签 Cluster_{max_j} ({cm[i, max_j]}个样本)")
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

# 右图：层次聚类结果
scatter2 = axes[1].scatter(X_pca[:, 0], X_pca[:, 1], 
                           c=y_pred_hier, cmap='coolwarm', s=60, alpha=0.7)
axes[1].set_title(f'Hierarchical Clustering (ARI={ari_hier:.3f})', fontsize=14)
axes[1].set_xlabel('First Principal Component')
axes[1].set_ylabel('Second Principal Component')
cbar2 = plt.colorbar(scatter2, ax=axes[1], ticks=[0, 1, 2])
cbar2.set_label('Cluster Label (0,1,2)')

plt.tight_layout()
plt.show()

# 树状图
plt.figure(figsize=(16, 6))
linked = linkage(X_scaled, method='ward')
dendrogram(
    linked,
    truncate_mode='lastp',
    p=12,
    leaf_font_size=12,
    show_contracted=True
)
plt.title('Dendrogram (Ward Linkage)', fontsize=14)
plt.xlabel('Sample Index or (Cluster Size)')
plt.ylabel('Distance')
plt.axhline(y=linked[-3, 2], color='red', linestyle='--', label='Cut for K=3')
plt.legend()
plt.show()
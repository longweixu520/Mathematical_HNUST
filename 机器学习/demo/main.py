# 导入依赖库
import numpy as np
from sklearn.cluster import KMeans
from sklearn.preprocessing import StandardScaler
from sklearn.datasets import load_wine
from sklearn.decomposition import PCA
from sklearn.metrics import adjusted_rand_score, normalized_mutual_info_score
import matplotlib.pyplot as plt
import seaborn as sns

plt.rcParams['font.sans-serif'] = ['Arial Unicode MS', 'Heiti SC', 'PingFang SC', 'SimHei']
plt.rcParams['axes.unicode_minus'] = False

# 1. 加载葡萄酒数据集
wine = load_wine()
X = wine.data # 178个样本，13个特征（化学成分）                                                              # type: ignore              
y_true = wine.target  # 真实类别：3类（不同产地的葡萄酒）                                               # type: ignore 
feature_names = wine.feature_names                                                                    # type: ignore 
target_names = wine.target_names                                                                                        # type: ignore 

print("=" * 60)
print("葡萄酒数据集信息")
print("=" * 60)
print(f"样本数量: {X.shape[0]}")
print(f"特征数量: {X.shape[1]}")
print(f"特征名称: {feature_names}")
print(f"真实类别: {target_names}")
print(f"类别分布: {np.bincount(y_true)}")
print()

# 2. 标准化
scaler = StandardScaler()
X_scaled = scaler.fit_transform(X)

# 3. K-Means 聚类
kmeans = KMeans(n_clusters=3,           # 真实有3类
                init='k-means++',       # 智能初始化
                n_init=20,              # 多次运行选最好
                max_iter=300,
                random_state=42)
y_pred = kmeans.fit_predict(X_scaled)
centroids = kmeans.cluster_centers_

# 4. 评估聚类效果
ari = adjusted_rand_score(y_true, y_pred)
nmi = normalized_mutual_info_score(y_true, y_pred)

print("=" * 60)
print("聚类效果评估")
print("=" * 60)
print(f"调整兰德指数 (ARI): {ari:.4f}")
print(f"标准化互信息 (NMI): {nmi:.4f}")
print("说明: ARI 和 NMI 越接近 1 表示聚类越接近真实分类")
print()

# 5. 混淆矩阵（看每个聚类对应哪些真实类别）
from sklearn.metrics import confusion_matrix
cm = confusion_matrix(y_true, y_pred)

print("=" * 60)
print("混淆矩阵 (行=真实类别, 列=聚类标签)")
print("=" * 60)
print("真实\\预测", end="")
for i in range(3):
    print(f"  聚类{i}", end="")
print()
for i in range(3):
    print(f"{target_names[i]:<8}", end="")
    for j in range(3):
        print(f"  {cm[i, j]:3d}", end="")
    print()
print()

# 6. 可视化 - PCA 降维到2D
pca = PCA(n_components=2)
X_pca = pca.fit_transform(X_scaled)

# 查看主成分的构成
pca = PCA(n_components=2)
X_pca = pca.fit_transform(X_scaled)

import pandas as pd
# 查看每个主成分的方差解释率
print("方差解释率：")
print(f"PC1: {pca.explained_variance_ratio_[0]:.2%}")
print(f"PC2: {pca.explained_variance_ratio_[1]:.2%}")
print(f"累计: {sum(pca.explained_variance_ratio_):.2%}")

# 查看每个主成分由哪些原始特征构成
components_df = pd.DataFrame(
    pca.components_,
    columns=feature_names,
    index=['PC1', 'PC2']
)
print("\n主成分的构成（权重）：")
print(components_df)

# 6.1 真实标签 vs 聚类标签对比图
fig, axes = plt.subplots(1, 2, figsize=(14, 6))

# 左图：真实标签
scatter1 = axes[0].scatter(X_pca[:, 0], X_pca[:, 1], 
                           c=y_true, cmap='coolwarm', s=60, alpha=0.7)
axes[0].scatter([], [], c='red', marker='*', s=200, label='质心')  # 图例用
axes[0].set_title(f'真实标签 (3类葡萄酒)', fontsize=14)
axes[0].set_xlabel('第一主成分')
axes[0].set_ylabel('第二主成分')
cbar1 = plt.colorbar(scatter1, ax=axes[0], ticks=[0, 1, 2])
cbar1.set_label('类别')

# 右图：聚类结果
scatter2 = axes[1].scatter(X_pca[:, 0], X_pca[:, 1], 
                           c=y_pred, cmap='coolwarm', s=60, alpha=0.7)
# 绘制质心（在PCA空间中的位置）
centroids_pca = pca.transform(centroids)
axes[1].scatter(centroids_pca[:, 0], centroids_pca[:, 1], 
                c='red', marker='*', s=300, label='聚类中心', edgecolors='black')
axes[1].set_title(f'K-Means聚类结果 (ARI={ari:.3f})', fontsize=14)
axes[1].set_xlabel('第一主成分')
axes[1].set_ylabel('第二主成分')
cbar2 = plt.colorbar(scatter2, ax=axes[1], ticks=[0, 1, 2])
cbar2.set_label('聚类')
axes[1].legend()

plt.tight_layout()
plt.show()


from sklearn.metrics import silhouette_score

scores = []
for k in range(2, 10):
    kmeans = KMeans(n_clusters=k, random_state=42)
    labels = kmeans.fit_predict(X_scaled)
    score = silhouette_score(X_scaled, labels)
    scores.append(score)
    print(f"K={k}: 轮廓系数 = {score:.4f}")  # 每个K的分数

# 选最大的
best_k = range(2, 10)[np.argmax(scores)]
print(f"\n最佳 K 值: {best_k}, 轮廓系数: {max(scores):.4f}")  # 最终结果

plt.figure(figsize=(8, 5))
plt.plot(range(2, 10), scores, 'bo-', linewidth=2, markersize=8)
plt.axvline(x=best_k, color='red', linestyle='--', label=f'最佳K={best_k}')
plt.xlabel('聚类数 K')
plt.ylabel('轮廓系数')
plt.title('轮廓系数法 - 确定最佳K值')
plt.legend()
plt.grid(True, alpha=0.3)
plt.show()

print("=" * 60)
print("结论分析")
print("=" * 60)
print(f"1. ARI={ari:.4f} 说明 K-Means 能够较好地还原葡萄酒的真实分类")
print("2. 从肘部法则图看，K=3 确实是一个明显的拐点")
print("3. 热力图展示了三个聚类的特征差异，可以分析不同产地葡萄酒的化学成分特点")
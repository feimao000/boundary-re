# 边境社区版 · 中心逻辑服（纯逻辑形态，不含 DS）
# web/ 随仓库提供。需要装备数据时，构建前自行准备 game/definitions。
FROM node:24-bookworm-slim
WORKDIR /app
ENV NODE_ENV=production
COPY package.json package-lock.json ./
RUN npm ci --omit=dev
COPY index.js boundary-progress.js gate-stream.js ./
COPY game ./game
COPY web ./web
EXPOSE 8000 6969 9000/tcp 9000/udp
# 运行时注入：BOUNDARY_PUBLIC_HOST（必配）、PR_MATCHSERVER_DB 等
CMD ["node", "index.js"]

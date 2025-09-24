#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <limits>
#include <sstream>
#include <iomanip>
using namespace std;
const int INF = numeric_limits<int>::max(); // 无穷大
struct DijkstraPQNode {
    int distance;
    int node_id;
};
struct DijkstraResult {
    int total_time = INF; // 总耗时
    vector<int> path;
};
struct CampusEdge {
    int to_node_id;
    int pass_time;
};
struct CampusNode {
    int id;
    string name;
};
vector<vector<CampusEdge>> campus_adj;
vector<CampusNode> campus_nodes;
struct ItineraryPOI {
    int poi_id_in_list;
    int campus_node_id;
    string name;
    int visit_time;
    ItineraryPOI(int id_list, int c_id, string n, int vt) {
        poi_id_in_list = id_list;
        campus_node_id = c_id;
        name = n;
        visit_time = vt;
    }
};
void custom_reverse(vector<int>& vec) {
    if (vec.empty()) {
        return;
    }
    int n = vec.size();
    for (int i = 0; i < n / 2; i++) {
        int temp = vec[i];
        vec[i] = vec[n - 1 - i];
        vec[n - 1 - i] = temp;
    }
}
string getNodeNameById(int node_id) {
    if (node_id >= 0 && node_id < campus_nodes.size()) {
        return campus_nodes[node_id].name;
    }
    return "未知地点";
}
struct cmp {
    bool operator()(const DijkstraPQNode& x, const DijkstraPQNode& y) {
        return x.distance > y.distance;
    }
};
DijkstraResult Dijkstra(int start_campus_node_id, int end_campus_node_id) {
    if (start_campus_node_id < 0 || start_campus_node_id >= campus_nodes.size() ||
        end_campus_node_id < 0 || end_campus_node_id >= campus_nodes.size()) {
        return { INF, {} };
    }
    if (start_campus_node_id == end_campus_node_id) {
        return { 0, {start_campus_node_id} };
    }
    vector<int> dist(campus_nodes.size(), INF);
    vector<int> pred_node_id(campus_nodes.size(), -1);
    priority_queue<DijkstraPQNode, vector<DijkstraPQNode>, cmp> pq;
    dist[start_campus_node_id] = 0;
    pq.push({ 0, start_campus_node_id });
    while (pq.empty() == false) {
        DijkstraPQNode current = pq.top();
        pq.pop();
        int d = current.distance;
        int u_node_id = current.node_id;
        if (d > dist[u_node_id]) {
            continue;
        }
        if (u_node_id == end_campus_node_id) {
            break;
        }
        for (int i = 0; i < campus_adj[u_node_id].size(); i++) {
            const CampusEdge& edge = campus_adj[u_node_id][i];
            int v_node_id = edge.to_node_id;
            int weight = edge.pass_time;
            if (dist[u_node_id] != INF && dist[u_node_id] + weight < dist[v_node_id]) {
                dist[v_node_id] = dist[u_node_id] + weight;
                pred_node_id[v_node_id] = u_node_id;
                pq.push({ dist[v_node_id], v_node_id });
            }
        }
    }
    if (dist[end_campus_node_id] == INF) {
        return { INF, {} };
    }
    vector<int> path_ids;
    int curr_node_id = end_campus_node_id;
    while (curr_node_id != -1) {
        path_ids.push_back(curr_node_id);
        if (curr_node_id == start_campus_node_id) {
            break;
        }
        curr_node_id = pred_node_id[curr_node_id];
        if (path_ids.size() > campus_nodes.size() && curr_node_id != -1) {
            return { INF, {} };
        }
    }
    custom_reverse(path_ids);
    if (path_ids.empty() || path_ids[0] != start_campus_node_id) {
        if (start_campus_node_id == end_campus_node_id && dist[end_campus_node_id] == 0) {
            return { 0, {start_campus_node_id} };
        }
        return { INF, {} };
    }
    return { dist[end_campus_node_id], path_ids };
}
void addCampusEdge(vector<vector<CampusEdge>>& adj, int u_id, int v_id, int time) {
    if (u_id < 0 || u_id >= adj.size() || v_id < 0 || v_id >= adj.size()) {
        return;
    }
    adj[u_id].push_back({ v_id, time });
    adj[v_id].push_back({ u_id, time });
}
void loadCampusMap() {
    campus_nodes = {
        {0, "Entrance"}, {1, "Library"}, {2, "Public Teaching Building"},
        {3, "Dormitory"}, {4, "Laboratory Building"}, {5, "Canteen"}, {6, "Gym"}
    };
    campus_adj.assign(campus_nodes.size(), vector<CampusEdge>());
    addCampusEdge(campus_adj, 0, 3, 5); addCampusEdge(campus_adj, 0, 5, 4);
    addCampusEdge(campus_adj, 1, 2, 4); addCampusEdge(campus_adj, 1, 4, 3);
    addCampusEdge(campus_adj, 1, 3, 10); addCampusEdge(campus_adj, 1, 5, 13);
    addCampusEdge(campus_adj, 2, 3, 5); addCampusEdge(campus_adj, 2, 4, 2);
    addCampusEdge(campus_adj, 2, 6, 8); addCampusEdge(campus_adj, 3, 5, 5);
    addCampusEdge(campus_adj, 3, 6, 20);
}
string format_duration(int total_minutes) {
    if (total_minutes <= 0) {
        return "0分钟";
    }
    int hours = total_minutes / 60;
    int minutes = total_minutes % 60;
    stringstream ss;
    if (hours > 0) {
        ss << hours << "小时";
    }
    if (minutes > 0 || hours == 0) {
        ss << minutes << "分钟";
    }
    return ss.str();
}
void planItinerary(int user_start_campus_node_id, const vector<ItineraryPOI>& pois_to_visit, int user_final_destination_campus_node_id = -1) {
    int k = pois_to_visit.size();
    if (k == 0) {
        cout << "途中没有需要前往的地点" << endl;
        if (user_final_destination_campus_node_id != -1 && user_final_destination_campus_node_id != user_start_campus_node_id) {
            DijkstraResult result = Dijkstra(user_start_campus_node_id, user_final_destination_campus_node_id);
            if (result.total_time != INF) {
                cout << "直接前往最终目的地的路径:";
                for (int i = 0; i < result.path.size(); i++) {
                    cout << getNodeNameById(result.path[i]) << (i == result.path.size() - 1 ? "" : " -> ");
                }
                cout << "\n总耗时:" << format_duration(result.total_time) << endl;
            }
        }
        return;
    }
    vector<int> visit_order_indices; // 按顺序存储访问的POI在原始列表中的索引
    vector<bool> visited(k, false);
    int current_campus_node_id = user_start_campus_node_id;
    int unvisited_count = k;

    while (unvisited_count > 0) {
        int nearest_poi_list_idx = -1;
        int min_dist = INF;
        // 寻找离当前位置最近的、未访问过的POI
        for (int i = 0; i < k; i++) {
            if (!visited[i]) {
                int dist = Dijkstra(current_campus_node_id, pois_to_visit[i].campus_node_id).total_time;
                if (dist < min_dist) {
                    min_dist = dist;
                    nearest_poi_list_idx = i;
                }
            }
        }
        if (nearest_poi_list_idx == -1) {
            cout << "错误：无法从当前位置到达任何一个剩余的地点" << endl;
            return;
        }

        // 访问这个最近的POI
        visited[nearest_poi_list_idx] = true;
        visit_order_indices.push_back(nearest_poi_list_idx);
        current_campus_node_id = pois_to_visit[nearest_poi_list_idx].campus_node_id;
        unvisited_count--;
    }
    cout << "\n已找到推荐行程！" << endl;

    int total_travel_time = 0;
    int total_visit_time = 0;
    current_campus_node_id = user_start_campus_node_id;
    cout << "\n从" << getNodeNameById(current_campus_node_id) << "出发";

    for (int i = 0; i < visit_order_indices.size(); i++) {
        int poi_list_idx = visit_order_indices[i];
        const ItineraryPOI& poi_to_go = pois_to_visit[poi_list_idx];
        cout << "\n前往" << poi_to_go.name << endl;

        DijkstraResult segment_result = Dijkstra(current_campus_node_id, poi_to_go.campus_node_id);

        cout << "路径:";
        for (int j = 0; j < segment_result.path.size(); j++) {
            cout << getNodeNameById(segment_result.path[j]) << (j == segment_result.path.size() - 1 ? "" : " -> ");
        }
        cout << "\n通行耗时:" << format_duration(segment_result.total_time) << endl;
        cout << "停留耗时:" << format_duration(poi_to_go.visit_time) << endl;

        total_travel_time += segment_result.total_time;
        total_visit_time += poi_to_go.visit_time;
        current_campus_node_id = poi_to_go.campus_node_id;
    }

    // 处理到最终目的地的路程
    if (user_final_destination_campus_node_id != -1) {
        cout << "\n前往最终目的地" << getNodeNameById(user_final_destination_campus_node_id) << endl;
        DijkstraResult final_segment_result = Dijkstra(current_campus_node_id, user_final_destination_campus_node_id);
        if (final_segment_result.total_time != INF) {
            cout << "路径:";
            for (size_t j = 0; j < final_segment_result.path.size(); j++) {
                cout << getNodeNameById(final_segment_result.path[j]) << (j == final_segment_result.path.size() - 1 ? "" : " -> ");
            }
            cout << "\n通行耗时:" << format_duration(final_segment_result.total_time) << endl;
            total_travel_time += final_segment_result.total_time;
        }
    }

    cout << "\n--- 行程总结 ---" << endl;
    cout << "总通行时间:" << format_duration(total_travel_time) << endl;
    cout << "总停留时间:" << format_duration(total_visit_time) << endl;
    cout << "预估总耗时:" << format_duration(total_travel_time + total_visit_time) << endl;
}

int main() {
    loadCampusMap();
    cout << "欢迎使用校园行程规划器！" << endl;
    cout << "-------------------------" << endl;
    cout << "校园内所有地点及其ID：" << endl;
    for (int i = 0; i < campus_nodes.size(); i++) {
        const CampusNode& node = campus_nodes[i];
        cout << "ID:" << node.id << "\t名称:" << node.name << endl;
    }
    cout << "-------------------------" << endl;
    int start_node_id, k, final_dest_id;
    cout << "请输入您的起始地点ID:";
    cin >> start_node_id;
    cout << "请输入您希望访问的地点数量:";
    cin >> k;
    vector<ItineraryPOI> pois_to_visit;
    for (int i = 0; i < k; i++) {
        int poi_node_id, visit_time;
        cout << "\n--- 输入第" << i + 1 << "个地点的信息 ---" << endl;
        cout << "请输入地点的ID: ";
        cin >> poi_node_id;
        cout << "请输入在该地点的停留时长(分钟):";
        cin >> visit_time;

        if (poi_node_id < 0 || poi_node_id >= campus_nodes.size()) {
            cout << "错误：无效的地点ID，请重新输入" << endl;
            i--;
            continue;
        }
        pois_to_visit.emplace_back(i, poi_node_id, getNodeNameById(poi_node_id), visit_time);
    }
    cout << "\n请输入您的最终目的地ID(-1表示没有特定最终目的地):";
    cin >> final_dest_id;
    if (start_node_id < 0 || start_node_id >= campus_nodes.size()) {
        cout << "错误：起始地点ID无效！" << endl;
    }
    planItinerary(start_node_id, pois_to_visit, final_dest_id);
    return 0;
}
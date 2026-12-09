#include "rclcpp/rclcpp.hpp"

class MyNode : public rclcpp::Node
{
public:

    MyNode() : Node("cpp_test")
 {

 }
Private:
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
auto node = std::make_shared<rclcpp::Node>("cpp_test");
RCLCPP_INFO(node->get_logger(), "Hello world");
rclcpp::spin(node);
rclcpp::shutdown();
return 0;
}